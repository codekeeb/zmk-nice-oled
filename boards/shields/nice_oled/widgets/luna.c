/*
 * Copyright (c) 2024 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 *
 * Personal build: Pikachu in the place of the dog. Sits when the keyboard
 * rests, crouches while Control is held, walks while typing and runs from
 * PIKA_RUN_WPM up. Same interface as the original luna.c.
 */

#include <zephyr/kernel.h>

#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/events/wpm_state_changed.h>
#include <zmk/hid.h>
#include <zmk/wpm.h>

#include "luna.h"
#include "../assets/pikachu_images.h"

#define PIKA_WALK_WPM 5
#define PIKA_RUN_WPM 70
#define PIKA_RUN_EXIT_WPM 62 /* so it does not flicker around the limit */

#define PIKA_CTRL_MODS (MOD_LCTL | MOD_RCTL)

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

enum pika_pose { PIKA_NONE, PIKA_SIT, PIKA_CROUCH, PIKA_WALK, PIKA_RUN };

struct luna_status_state {
    uint8_t wpm;
};

static enum pika_pose current_pose = PIKA_NONE;

static enum pika_pose pick_pose(struct luna_status_state state) {
    /* Read here, on the display queue, and not in luna_get_state: that one
     * can run before ZMK's own listener has updated the modifiers. */
    if (zmk_hid_get_explicit_mods() & PIKA_CTRL_MODS) {
        return PIKA_CROUCH;
    }
    if (state.wpm >= PIKA_RUN_WPM ||
        (current_pose == PIKA_RUN && state.wpm >= PIKA_RUN_EXIT_WPM)) {
        return PIKA_RUN;
    }
    return state.wpm >= PIKA_WALK_WPM ? PIKA_WALK : PIKA_SIT;
}

static void play(lv_obj_t *obj, const lv_img_dsc_t *const *imgs, uint8_t count, uint32_t ms) {
    lv_animimg_set_src(obj, (const void **)imgs, count);
    lv_animimg_set_duration(obj, ms);
    lv_animimg_set_repeat_count(obj, LV_ANIM_REPEAT_INFINITE);
    lv_animimg_start(obj);
}

static void set_pose(lv_obj_t *obj, enum pika_pose pose) {
    switch (pose) {
    case PIKA_CROUCH:
        play(obj, pika_crouch, PIKA_CROUCH_COUNT, PIKA_CROUCH_MS);
        break;
    case PIKA_WALK:
        play(obj, pika_walk, PIKA_WALK_COUNT, PIKA_WALK_MS);
        break;
    case PIKA_RUN:
        play(obj, pika_run, PIKA_RUN_COUNT, PIKA_RUN_MS);
        break;
    default:
        play(obj, pika_sit, PIKA_SIT_COUNT, PIKA_SIT_MS);
        break;
    }
}

static struct luna_status_state luna_get_state(const zmk_event_t *eh) {
    return (struct luna_status_state){
        .wpm = zmk_wpm_get_state(),
    };
}

static void luna_update_cb(struct luna_status_state state) {
    enum pika_pose pose = pick_pose(state);

    if (pose == current_pose) {
        return;
    }
    current_pose = pose;

    struct zmk_widget_luna *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_pose(widget->obj, pose); }
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_luna, struct luna_status_state, luna_update_cb, luna_get_state)
ZMK_SUBSCRIPTION(widget_luna, zmk_wpm_state_changed);
ZMK_SUBSCRIPTION(widget_luna, zmk_keycode_state_changed);

int zmk_widget_luna_init(struct zmk_widget_luna *widget, lv_obj_t *parent) {
    widget->obj = lv_animimg_create(parent);
    lv_obj_center(widget->obj);

    sys_slist_append(&widgets, &widget->node);

    widget_luna_init();

    return 0;
}

lv_obj_t *zmk_widget_luna_obj(struct zmk_widget_luna *widget) { return widget->obj; }
