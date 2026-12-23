/*
 * SPDX-License-Identifier: MIT
 *
 * CODEKEEB: storage of the customer's own picture. See oled_image.h.
 */

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/settings/settings.h>

#include <nice_oled/oled_anim.h>
#include <nice_oled/oled_image.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

/* The central has no use for the pixels once they are sent. */
#define KEEP_PIXELS (!IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL))

#define PALETTE_BYTES 8
#define FRAME_STRIDE (PALETTE_BYTES + NICE_OLED_IMAGE_FRAME_BYTES)

/* Same palette as the built-in animations. */
static const uint8_t palette[PALETTE_BYTES] = {
#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_INVERTED)
    0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff,
#else
    0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0xff,
#endif
};

/* Two copies on the peripheral: the one on screen is never the one being
 * received, so a transfer that fails half way changes nothing. */
static uint8_t frames[KEEP_PIXELS ? 2 : 1][NICE_OLED_IMAGE_MAX_FRAMES][FRAME_STRIDE] __aligned(4);
static uint8_t shown;
static struct nice_oled_image_info info;

#define RX_COPY (KEEP_PIXELS ? 1 - shown : 0)

static uint32_t crc_frames(uint8_t copy, uint8_t count) {
    uint32_t crc = 0xffffffff;

    for (uint8_t f = 0; f < count; f++) {
        const uint8_t *p = &frames[copy][f][PALETTE_BYTES];

        for (size_t i = 0; i < NICE_OLED_IMAGE_FRAME_BYTES; i++) {
            crc ^= p[i];
            for (int b = 0; b < 8; b++) {
                crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320 : 0);
            }
        }
    }

    return ~crc;
}

struct nice_oled_image_info nice_oled_image_info_get(void) { return info; }

static int image_copy(size_t offset, uint8_t *out, const uint8_t *in, size_t len) {
    uint8_t copy = RX_COPY;

    if (offset > NICE_OLED_IMAGE_MAX_BYTES || len > NICE_OLED_IMAGE_MAX_BYTES - offset) {
        return -EINVAL;
    }

    for (size_t i = 0; i < len; i++) {
        size_t at = offset + i;
        uint8_t *px = &frames[copy][at / NICE_OLED_IMAGE_FRAME_BYTES]
                             [PALETTE_BYTES + at % NICE_OLED_IMAGE_FRAME_BYTES];

        if (in) {
            *px = in[i];
        } else {
            out[i] = *px;
        }
    }

    return 0;
}

int nice_oled_image_write(size_t offset, const uint8_t *data, size_t len) {
    return image_copy(offset, NULL, data, len);
}

int nice_oled_image_read(size_t offset, uint8_t *data, size_t len) {
    return image_copy(offset, data, NULL, len);
}

bool nice_oled_image_check(uint8_t count, uint32_t crc) {
    return count > 0 && count <= NICE_OLED_IMAGE_MAX_FRAMES && crc_frames(RX_COPY, count) == crc;
}

const uint8_t *nice_oled_image_frame(uint8_t frame) {
    if (!KEEP_PIXELS || frame >= info.count) {
        return NULL;
    }

    return frames[shown][frame];
}

int nice_oled_image_commit(const struct nice_oled_image_info *next) {
    if (next->count == 0) {
        memset(&info, 0, sizeof(info));
#if IS_ENABLED(CONFIG_SETTINGS)
        settings_save_one("oledimg/info", &info, sizeof(info));
#endif
        if (nice_oled_anim_get() == NICE_OLED_ANIM_CUSTOM) {
            nice_oled_anim_show(0);
        }
        return 0;
    }

    if (KEEP_PIXELS) {
        /* The central asks twice, in case one gets lost. */
        bool have_it = info.count == next->count && info.crc == next->crc;

        if (!have_it) {
            uint8_t rx = RX_COPY;

            if (!nice_oled_image_check(next->count, next->crc)) {
                LOG_WRN("oled image: bad CRC");
                return -EBADMSG;
            }

            for (uint8_t f = 0; f < next->count; f++) {
                memcpy(frames[rx][f], palette, PALETTE_BYTES);
            }
            shown = rx;
        } else if (info.frame_ms == next->frame_ms &&
                   nice_oled_anim_get() == NICE_OLED_ANIM_CUSTOM) {
            return 0;
        }

        info = *next;
        /* First on screen, then to flash, which is slow. */
        nice_oled_anim_show(NICE_OLED_ANIM_CUSTOM);

#if IS_ENABLED(CONFIG_SETTINGS)
        for (uint8_t f = 0; !have_it && f < info.count; f++) {
            char key[] = "oledimg/f0";

            key[sizeof(key) - 2] = '0' + f;
            settings_save_one(key, &frames[shown][f][PALETTE_BYTES], NICE_OLED_IMAGE_FRAME_BYTES);
        }
#endif
    } else {
        info = *next;
        nice_oled_anim_show(NICE_OLED_ANIM_CUSTOM);
    }

#if IS_ENABLED(CONFIG_SETTINGS)
    /* Last: until it is written, the CRC exposes a half-saved picture. */
    settings_save_one("oledimg/info", &info, sizeof(info));
#endif

    return 0;
}

#if IS_ENABLED(CONFIG_SETTINGS)
static int image_settings_set(const char *name, size_t len, settings_read_cb read_cb,
                              void *cb_arg) {
    if (!strcmp(name, "info")) {
        if (len != sizeof(info)) {
            return -EINVAL;
        }

        int rc = read_cb(cb_arg, &info, sizeof(info));

        return rc < 0 ? rc : 0;
    }

    if (KEEP_PIXELS && name[0] == 'f' && name[1] >= '0' &&
        name[1] < '0' + NICE_OLED_IMAGE_MAX_FRAMES && name[2] == '\0') {
        uint8_t *frame = frames[shown][name[1] - '0'];

        if (len != NICE_OLED_IMAGE_FRAME_BYTES) {
            return -EINVAL;
        }

        memcpy(frame, palette, PALETTE_BYTES);

        int rc = read_cb(cb_arg, frame + PALETTE_BYTES, NICE_OLED_IMAGE_FRAME_BYTES);

        return rc < 0 ? rc : 0;
    }

    return -ENOENT;
}

/* Everything is loaded: is the picture whole? */
static int image_settings_commit(void) {
    if (info.count > NICE_OLED_IMAGE_MAX_FRAMES ||
        (KEEP_PIXELS && info.count > 0 && crc_frames(shown, info.count) != info.crc)) {
        LOG_WRN("oled image: stored picture is damaged");
        memset(&info, 0, sizeof(info));
    }

    if (nice_oled_anim_get() == NICE_OLED_ANIM_CUSTOM) {
        nice_oled_anim_refresh();
    }

    return 0;
}

SETTINGS_STATIC_HANDLER_DEFINE(oledimg, "oledimg", NULL, image_settings_set, image_settings_commit,
                               NULL);
#endif /* IS_ENABLED(CONFIG_SETTINGS) */
