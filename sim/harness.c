#include <zephyr/device.h>
#include <drivers/rgb_fx.h>
#include <zmk/events/position_state_changed.h>
static struct rgb_fx_pixel px[] = {PX};
static const uint8_t keys[] = KEYS;
static uint32_t countdown, seed = 12345;
__attribute__((weak)) int (*fx_listener)(const zmk_event_t *);
int fx_init(void);
uint32_t k_cycle_get_32(void) { return seed; }
uint32_t k_uptime_get_32(void) { return 1000; }
uint8_t zmk_rgb_fx_rotation_get(void) { return 0; }
size_t zmk_rgb_fx_get_pixel_by_key_position(size_t k) { return keys[k]; }
uint8_t zmk_rgb_fx_get_pixel_distance(size_t a, size_t b) {
    return sqrt(pow(px[a].position_x - px[b].position_x, 2) + pow(px[a].position_y - px[b].position_y, 2)) * 255 / 360;
}
void zmk_rgb_fx_request_frames(uint32_t f) { if (f > countdown) countdown = f; }
void sim_idle(void);
void sim_start(uint32_t s) { seed = s; sim_idle(); fx_init(); rgb_fx_start(&fxdev); }
void sim_idle(void) { rgb_fx_stop(&fxdev); countdown = 0; }
void sim_wake(void) { rgb_fx_start(&fxdev); zmk_rgb_fx_request_frames(1); }
int sim_press(int pos) {
    struct zmk_position_state_changed e = {.source = 255, .position = pos, .state = true};
    return fx_listener ? fx_listener((zmk_event_t *)&e) : 0;
}
int sim_tick(uint8_t *out) {
    if (!countdown) return 0;
    countdown--;
    rgb_fx_render_frame(&fxdev, px, sizeof(px) / sizeof(px[0]));
    for (size_t i = 0; i < sizeof(px) / sizeof(px[0]); i++) {
        struct led_rgb l;
        zmk_rgb_to_led_rgb(&px[i].value, &l);
        out[3 * i] = l.r; out[3 * i + 1] = l.g; out[3 * i + 2] = l.b;
        px[i].value = (struct zmk_color_rgb){0};
    }
    return 1;
}
