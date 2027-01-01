/*
 * SPDX-License-Identifier: MIT
 *
 * Heatmap effect: every press heats its key, which goes through the
 * palette like a real flame, from ember to blue. Past a point the flame catches on the
 * keys next to it, and everything cools down when the typing stops.
 * Only reacts to keys on its own half.
 */

#define DT_DRV_COMPAT zmk_rgb_fx_heatmap

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <drivers/rgb_fx.h>

#include <zmk/rgb_fx.h>
#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

/* Heat goes from 0 (cold) to 1 (blue hot). Above CATCH a key sets its
 * neighbours alight, up to SPREAD: below CATCH, so a flame never travels
 * further than the keys next to the one being hammered. */
#define HEAT_CATCH 0.86f
#define HEAT_SPREAD 0.50f
#define HEAT_SPREAD_RATE 0.12f
/* Colder than this the key goes out. */
#define HEAT_OUT 0.02f
/* How much a flame trembles, and how quickly. */
#define FLICKER 0.10f
#define FLICKER_RATE 0.35f

struct fx_heatmap_config {
    struct zmk_color_hsl *colors;
    uint8_t num_colors;
    size_t *pixel_map;
    size_t pixel_map_size;
    float *heat;
    float *flicker;
    uint8_t blending_mode;
    uint8_t reach;
    float heat_per_press;
    float keep_per_frame;
};

struct fx_heatmap_data {
    bool is_active;
    uint32_t rng;
};

static int fx_heatmap_on_key_press(const struct device *dev, const zmk_event_t *event) {
    const struct fx_heatmap_config *config = dev->config;
    struct fx_heatmap_data *data = dev->data;

    const struct zmk_position_state_changed *pos_event = as_zmk_position_state_changed(event);

    if (!data->is_active || pos_event == NULL || !pos_event->state ||
        pos_event->source != ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL) {
        return 0;
    }

    size_t pixel_id = zmk_rgb_fx_get_pixel_by_key_position(pos_event->position);

    for (size_t j = 0; j < config->pixel_map_size; j++) {
        if (config->pixel_map[j] == pixel_id) {
            config->heat[j] = MIN(config->heat[j] + config->heat_per_press, 1.0f);
            break;
        }
    }

    zmk_rgb_fx_request_frames(1);

    return 0;
}

/* -1 to 1, xorshift32. */
static float fx_heatmap_rand(struct fx_heatmap_data *data) {
    data->rng ^= data->rng << 13;
    data->rng ^= data->rng >> 17;
    data->rng ^= data->rng << 5;
    return (float)(data->rng % 2001) / 1000.0f - 1.0f;
}

static void fx_heatmap_spread(const struct fx_heatmap_config *config, size_t from) {
    for (size_t j = 0; j < config->pixel_map_size; j++) {
        if (config->heat[j] < HEAT_SPREAD &&
            zmk_rgb_fx_get_pixel_distance(config->pixel_map[from], config->pixel_map[j]) <=
                config->reach) {
            config->heat[j] += (HEAT_SPREAD - config->heat[j]) * HEAT_SPREAD_RATE;
        }
    }
}

static void fx_heatmap_render_frame(const struct device *dev, struct rgb_fx_pixel *pixels,
                                    size_t num_pixels) {
    const struct fx_heatmap_config *config = dev->config;
    struct fx_heatmap_data *data = dev->data;

    bool any_hot = false;

    for (size_t j = 0; j < config->pixel_map_size; j++) {
        if (config->heat[j] > HEAT_CATCH) {
            fx_heatmap_spread(config, j);
        }
    }

    for (size_t j = 0; j < config->pixel_map_size; j++) {
        if (config->heat[j] <= 0.0f) {
            continue;
        }

        config->flicker[j] += (fx_heatmap_rand(data) - config->flicker[j]) * FLICKER_RATE;

        struct zmk_color_rgb color;
        zmk_rgb_fx_palette(config->colors, config->num_colors,
                           config->heat[j] * (1.0f + FLICKER * config->flicker[j]), &color);

        struct zmk_color_rgb *value = &pixels[config->pixel_map[j]].value;
        *value = zmk_apply_blending_mode(*value, color, config->blending_mode);

        config->heat[j] *= config->keep_per_frame;

        if (config->heat[j] < HEAT_OUT) {
            /* One more frame, to draw it black. */
            config->heat[j] = 0.0f;
        }

        any_hot = true;
    }

    if (any_hot) {
        zmk_rgb_fx_request_frames(1);
    }
}

static void fx_heatmap_start(const struct device *dev) {
    struct fx_heatmap_data *data = dev->data;

    data->is_active = true;
    data->rng = k_cycle_get_32() | 1; /* never zero */
}

static void fx_heatmap_stop(const struct device *dev) {
    const struct fx_heatmap_config *config = dev->config;
    struct fx_heatmap_data *data = dev->data;

    data->is_active = false;

    for (size_t j = 0; j < config->pixel_map_size; j++) {
        config->heat[j] = 0.0f;
    }
}

static int fx_heatmap_init(const struct device *dev) { return 0; }

static const struct rgb_fx_api fx_heatmap_api = {
    .on_start = fx_heatmap_start,
    .on_stop = fx_heatmap_stop,
    .render_frame = fx_heatmap_render_frame,
};

/* `cooling` is the time to lose half the heat. 1 - ln(2) / frames is the
 * first term of 2^(-1 / frames), well within 1% at these lengths. */
#define FX_HEATMAP_DEVICE(idx)                                                                     \
                                                                                                   \
    static size_t fx_heatmap_##idx##_pixel_map[] = DT_INST_PROP(idx, pixels);                      \
                                                                                                   \
    static float fx_heatmap_##idx##_heat[DT_INST_PROP_LEN(idx, pixels)];                           \
    static float fx_heatmap_##idx##_flicker[DT_INST_PROP_LEN(idx, pixels)];                        \
                                                                                                   \
    static uint32_t fx_heatmap_##idx##_colors[] = DT_INST_PROP(idx, colors);                       \
                                                                                                   \
    static struct fx_heatmap_config fx_heatmap_##idx##_config = {                                  \
        .colors = (struct zmk_color_hsl *)fx_heatmap_##idx##_colors,                               \
        .num_colors = DT_INST_PROP_LEN(idx, colors),                                               \
        .pixel_map = &fx_heatmap_##idx##_pixel_map[0],                                             \
        .pixel_map_size = DT_INST_PROP_LEN(idx, pixels),                                           \
        .heat = &fx_heatmap_##idx##_heat[0],                                                       \
        .flicker = &fx_heatmap_##idx##_flicker[0],                                                 \
        .blending_mode = DT_INST_ENUM_IDX(idx, blending_mode),                                     \
        .reach = DT_INST_PROP(idx, reach) * 255 / 360,                                             \
        .heat_per_press = (float)DT_INST_PROP(idx, heat_per_press) / 100.0f,                       \
        .keep_per_frame = 1.0f - 0.6931f * 1000.0f / CONFIG_ZMK_RGB_FX_FPS /                       \
                                     (float)DT_INST_PROP(idx, cooling),                            \
    };                                                                                             \
                                                                                                   \
    static struct fx_heatmap_data fx_heatmap_##idx##_data = {.rng = 1};                            \
                                                                                                   \
    DEVICE_DT_INST_DEFINE(idx, &fx_heatmap_init, NULL, &fx_heatmap_##idx##_data,                   \
                          &fx_heatmap_##idx##_config, POST_KERNEL,                                 \
                          CONFIG_APPLICATION_INIT_PRIORITY, &fx_heatmap_api);                      \
                                                                                                   \
    static int fx_heatmap_##idx##_event_handler(const zmk_event_t *event) {                        \
        const struct device *dev = DEVICE_DT_GET(DT_DRV_INST(idx));                                \
                                                                                                   \
        return fx_heatmap_on_key_press(dev, event);                                                \
    }                                                                                              \
                                                                                                   \
    ZMK_LISTENER(fx_heatmap_##idx, fx_heatmap_##idx##_event_handler);                              \
    ZMK_SUBSCRIPTION(fx_heatmap_##idx, zmk_position_state_changed);

DT_INST_FOREACH_STATUS_OKAY(FX_HEATMAP_DEVICE);
