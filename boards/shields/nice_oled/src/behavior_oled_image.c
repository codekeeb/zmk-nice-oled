/*
 * SPDX-License-Identifier: MIT
 *
 * CODEKEEB: internal central->peripheral relay for the customer's own
 * picture. Not for keymaps. Split behaviors only carry two 32-bit
 * parameters, so the picture travels six bytes at a time:
 *
 *   data    param1 = frame << 28 | chunk << 16 | b1 << 8 | b0
 *           param2 = b5..b2
 *   commit  param1 = 1 << 31 | frame count << 24 | milliseconds per frame
 *           param2 = CRC-32 of all the frames
 */

#define DT_DRV_COMPAT zmk_behavior_oled_image

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/byteorder.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <nice_oled/oled_image.h>
#if IS_ENABLED(CONFIG_NICE_OLED_TOAST)
#include <nice_oled/toast.h>
#endif

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define CHUNK_BYTES 6

static struct nice_oled_image_info pending;

/* Off the Bluetooth thread: it writes to flash. */
static void commit_cb(struct k_work *work) {
    struct nice_oled_image_info next = pending;

    if (nice_oled_image_commit(&next) == -EBADMSG) {
#if IS_ENABLED(CONFIG_NICE_OLED_TOAST)
        nice_oled_toast_show("", "Img err", 2500);
#endif
    }
}

static K_WORK_DEFINE(commit_work, commit_cb);

static int on_pressed(struct zmk_behavior_binding *binding,
                      struct zmk_behavior_binding_event event) {
    if (binding->param1 & BIT(31)) {
        pending = (struct nice_oled_image_info){
            .count = (binding->param1 >> 24) & 0xf,
            .frame_ms = binding->param1 & 0xffff,
            .crc = binding->param2,
        };
        k_work_submit(&commit_work);
    } else {
        uint8_t data[CHUNK_BYTES];
        size_t offset = ((binding->param1 >> 28) & 0x7) * NICE_OLED_IMAGE_FRAME_BYTES +
                        ((binding->param1 >> 16) & 0xff) * CHUNK_BYTES;

        sys_put_le16(binding->param1 & 0xffff, &data[0]);
        sys_put_le32(binding->param2, &data[2]);
        nice_oled_image_write(offset, data, sizeof(data));
    }

    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_released(struct zmk_behavior_binding *binding,
                       struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_oled_image_driver_api = {
    .binding_pressed = on_pressed,
    .binding_released = on_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_oled_image_driver_api);

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
