/*
 * SPDX-License-Identifier: MIT
 *
 * CODEKEEB: the customer's own picture on the peripheral screen, sent
 * from the web configurator. 1 to 8 frames.
 *
 * Both halves keep what describes the picture (frames, time, CRC), so
 * &oledanim cycles through the same list on both. Only the peripheral
 * keeps the pixels.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* As stored: panel (landscape) coordinates, 1 bit per pixel, MSB first,
 * 1 = lit. The screen is read turned a quarter, as 32 wide x 72 high. */
#define NICE_OLED_IMAGE_W 72
#define NICE_OLED_IMAGE_H 32
#define NICE_OLED_IMAGE_FRAME_BYTES (NICE_OLED_IMAGE_W / 8 * NICE_OLED_IMAGE_H)
#define NICE_OLED_IMAGE_MAX_FRAMES 8
#define NICE_OLED_IMAGE_MAX_BYTES (NICE_OLED_IMAGE_FRAME_BYTES * NICE_OLED_IMAGE_MAX_FRAMES)

struct nice_oled_image_info {
    uint8_t count; /* 0 = no picture stored */
    uint8_t reserved;
    uint16_t frame_ms;
    uint32_t crc; /* CRC-32 (IEEE) of all the frames in a row */
};

struct nice_oled_image_info nice_oled_image_info_get(void);

/* The picture being received, one frame after another. */
int nice_oled_image_write(size_t offset, const uint8_t *data, size_t len);
int nice_oled_image_read(size_t offset, uint8_t *data, size_t len);
bool nice_oled_image_check(uint8_t count, uint32_t crc);

/* Keep what was received and show it; count 0 removes the picture.
 * Writes to flash: call it from a work queue. -EBADMSG if the CRC does
 * not match, and then the previous picture stays. */
int nice_oled_image_commit(const struct nice_oled_image_info *info);

/* LVGL data of one stored frame (palette + pixels), or NULL. Peripheral only. */
const uint8_t *nice_oled_image_frame(uint8_t frame);
