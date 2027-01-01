/*
 * SPDX-License-Identifier: MIT
 *
 * Noise effect: a smooth random field that drifts over the keys and picks
 * its colour from a palette. With `slope` it also fades along the drift,
 * which makes flames: hot at the base, loose tongues at the tip. Without
 * it, water.
 */

#define DT_DRV_COMPAT zmk_rgb_fx_noise

#include <math.h>

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <drivers/rgb_fx.h>

#include <zmk/rgb_fx.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

struct fx_noise_config {
    size_t *pixel_map;
    size_t pixel_map_size;
    struct zmk_color_hsl *colors;
    uint8_t num_colors;
    uint8_t blending_mode;
    uint16_t angle;
    float scale;
    float drift_per_frame;
    float change_per_frame;
    float slope;
    float contrast;
};

struct fx_noise_data {
    float drift;
    float time;
};

/* 0 to 1, always the same for the same corner. */
static float corner(int32_t x, int32_t y, int32_t z) {
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)z * 2147483647u;

    h = (h ^ (h >> 13)) * 1274126177u;
    return (float)((h ^ (h >> 16)) & 0xffff) / 65535.0f;
}

static float mix(float a, float b, float t) { return a + (b - a) * t; }

static float noise(float x, float y, float z) {
    float fx = floorf(x), fy = floorf(y), fz = floorf(z);
    int32_t ix = fx, iy = fy, iz = fz;
    float tx = x - fx, ty = y - fy, tz = z - fz;
    float side[2];

    tx = tx * tx * (3.0f - 2.0f * tx);
    ty = ty * ty * (3.0f - 2.0f * ty);
    tz = tz * tz * (3.0f - 2.0f * tz);

    for (int k = 0; k < 2; k++) {
        side[k] = mix(mix(corner(ix, iy, iz + k), corner(ix + 1, iy, iz + k), tx),
                      mix(corner(ix, iy + 1, iz + k), corner(ix + 1, iy + 1, iz + k), tx), ty);
    }

    return mix(side[0], side[1], tz);
}

static void fx_noise_render_frame(const struct device *dev, struct rgb_fx_pixel *pixels,
                                  size_t num_pixels) {
    const struct fx_noise_config *config = dev->config;
    struct fx_noise_data *data = dev->data;

    float radians = ((float)config->angle + 90.0f * (float)zmk_rgb_fx_rotation_get()) *
                    (3.14159265f / 180.0f);
    float cos_a = cosf(radians);
    float sin_a = sinf(radians);
    float first = INFINITY, last = -INFINITY;

    for (size_t i = 0; i < config->pixel_map_size; ++i) {
        const struct rgb_fx_pixel *px = &pixels[config->pixel_map[i]];
        float along = px->position_x * cos_a + px->position_y * sin_a;

        first = MIN(first, along);
        last = MAX(last, along);
    }

    for (size_t i = 0; i < config->pixel_map_size; ++i) {
        struct rgb_fx_pixel *px = &pixels[config->pixel_map[i]];
        float along = px->position_x * cos_a + px->position_y * sin_a;
        float across = px->position_y * cos_a - px->position_x * sin_a;

        float level = 0.5f + (noise(across / config->scale, (along - data->drift) / config->scale,
                                    data->time) -
                              0.5f) *
                                 config->contrast;
        level += config->slope * (0.5f - (along - first) / MAX(last - first, 1.0f));

        struct zmk_color_rgb color;
        zmk_rgb_fx_palette(config->colors, config->num_colors, level, &color);
        px->value = zmk_apply_blending_mode(px->value, color, config->blending_mode);
    }

    data->drift += config->drift_per_frame;
    data->time += config->change_per_frame;

    zmk_rgb_fx_request_frames(1);
}

static void fx_noise_start(const struct device *dev) {
    struct fx_noise_data *data = dev->data;

    /* Both halves start together, so the pattern runs across the gap. */
    data->drift = 0;
    data->time = 0;

    zmk_rgb_fx_request_frames(1);
}

static void fx_noise_stop(const struct device *dev) {
    // Nothing to do.
}

static int fx_noise_init(const struct device *dev) { return 0; }

static const struct rgb_fx_api fx_noise_api = {
    .on_start = fx_noise_start,
    .on_stop = fx_noise_stop,
    .render_frame = fx_noise_render_frame,
};

#define FX_NOISE_DEVICE(idx)                                                                       \
                                                                                                   \
    static size_t fx_noise_##idx##_pixel_map[] = DT_INST_PROP(idx, pixels);                        \
                                                                                                   \
    static uint32_t fx_noise_##idx##_colors[] = DT_INST_PROP(idx, colors);                         \
                                                                                                   \
    static struct fx_noise_config fx_noise_##idx##_config = {                                      \
        .pixel_map = fx_noise_##idx##_pixel_map,                                                   \
        .pixel_map_size = DT_INST_PROP_LEN(idx, pixels),                                           \
        .colors = (struct zmk_color_hsl *)fx_noise_##idx##_colors,                                 \
        .num_colors = DT_INST_PROP_LEN(idx, colors),                                               \
        .blending_mode = DT_INST_ENUM_IDX(idx, blending_mode),                                     \
        .angle = DT_INST_PROP(idx, angle),                                                         \
        .scale = (float)DT_INST_PROP(idx, scale),                                                  \
        .drift_per_frame = (float)DT_INST_PROP(idx, drift) / CONFIG_ZMK_RGB_FX_FPS,                \
        .change_per_frame =                                                                        \
            1000.0f / (float)DT_INST_PROP(idx, change) / CONFIG_ZMK_RGB_FX_FPS,                    \
        .slope = (float)DT_INST_PROP(idx, slope) / 100.0f,                                         \
        .contrast = (float)DT_INST_PROP(idx, contrast) / 100.0f,                                   \
    };                                                                                             \
                                                                                                   \
    static struct fx_noise_data fx_noise_##idx##_data;                                             \
                                                                                                   \
    DEVICE_DT_INST_DEFINE(idx, &fx_noise_init, NULL, &fx_noise_##idx##_data,                       \
                          &fx_noise_##idx##_config, POST_KERNEL,                                   \
                          CONFIG_APPLICATION_INIT_PRIORITY, &fx_noise_api);

DT_INST_FOREACH_STATUS_OKAY(FX_NOISE_DEVICE);
