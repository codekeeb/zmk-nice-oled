/* SPDX-License-Identifier: MIT
 * Plays the logo on a 128x32 mono display, on a PC, and checks what is sent. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "logo_anim.h"

#define X0 18
static uint8_t panel[32][128];
static uint32_t now, flushes, flush_ms;

static void wait_ms(uint32_t ms) {
    now += ms;
    lv_tick_inc(ms);
}

static void flush(lv_disp_drv_t *drv, const lv_area_t *a, lv_color_t *c) {
    for (int y = a->y1; y <= a->y2; y++) {
        for (int x = a->x1; x <= a->x2; x++) {
            panel[y][x] = !c++->full; /* black = lit: the panel is inverted */
        }
    }
    flushes++;
    wait_ms(flush_ms);
    lv_disp_flush_ready(drv);
}

static int shows(const lv_img_dsc_t *img) {
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 128; x++) {
            int i = x - X0;
            int want = i >= 0 && i < 69 && (img->data[8 + y * 9 + i / 8] >> (7 - i % 8)) & 1;
            if (panel[y][x] != want) {
                return 0;
            }
        }
    }
    return 1;
}

int main(int argc, char **argv) {
    static lv_color_t buf[128 * 32];
    static lv_disp_draw_buf_t db;
    static lv_disp_drv_t drv;

    flush_ms = argc > 1 ? atoi(argv[1]) : 0;
    lv_init();
    lv_disp_draw_buf_init(&db, buf, NULL, 128 * 32);
    lv_disp_drv_init(&drv);
    drv.draw_buf = &db;
    drv.hor_res = 128;
    drv.ver_res = 32;
    drv.flush_cb = flush;
    lv_disp_drv_register(&drv);
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_white(), 0);

    lv_obj_t *logo = codekeeb_logo_create(lv_scr_act());
    lv_obj_align(logo, LV_ALIGN_TOP_LEFT, X0, 0);
    lv_timer_handler();

    /* Follow three loops: pictures in order, none wrong, and when. */
    int step = 0, skipped = 0, seen = 1;
    uint32_t since = now, shortest = 1000, longest = 0, base = flushes;
    if (!shows(codekeeb_logo_imgs[0])) { printf("FAIL first picture\n"); return 1; }
    while (now < 3 * 8000) {
        uint32_t f = flushes;
        uint32_t t = now;
        wait_ms(10);
        lv_timer_handler();
        if (flushes == f) continue;
        int k, jumped = 0;
        for (k = 1; k <= 60; k++) {
            const lv_img_dsc_t *a = codekeeb_logo_imgs[(step + k) % 200];
            if (a == codekeeb_logo_imgs[(step + k - 1) % 200]) continue;
            if (shows(a)) break;
            jumped++;
        }
        if (k > 60) { printf("FAIL unexpected picture after step %d\n", step); return 1; }
        skipped += jumped;
        if (k == 1) {
            uint32_t d = t - since;
            if (d < shortest) shortest = d;
            if (d > longest) longest = d;
        }
        since = t;
        step = (step + k) % 200;
        seen++;
    }
    printf("transfer %u ms: %d pictures in order, %d skipped, %.1f redraws/s, 40 ms steps last %u to %u ms\n",
           flush_ms, seen, skipped, (flushes - base) / 24.0, shortest, longest);
    if (skipped) { return 1; }

    lv_obj_del(logo);
    if (lv_anim_count_running()) { printf("FAIL still running\n"); return 1; }
    return 0;
}
