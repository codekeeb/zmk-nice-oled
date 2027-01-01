/* SPDX-License-Identifier: MIT
 *
 * Player of the CODE/KEEB logo. Not an lv_animimg like the other
 * animations, for two reasons:
 *  - LVGL 8 keeps its picture count in an int8_t, so more than 127 steps
 *    overflow it and only the first ones would ever show.
 *  - it redraws on every step, and here most steps repeat the previous
 *    picture (the logo at rest): those cost nothing with this one.
 */
#include "logo_anim.h"

static void logo_step(void *obj, int32_t step) {
    const lv_img_dsc_t *img = codekeeb_logo_imgs[step % CODEKEEB_LOGO_STEPS];

    if (lv_img_get_src(obj) != img) {
        lv_img_set_src(obj, img);
    }
}

lv_obj_t *codekeeb_logo_create(lv_obj_t *parent) {
    lv_obj_t *obj = lv_img_create(parent);
    lv_anim_t a;

    lv_img_set_src(obj, codekeeb_logo_imgs[0]);

    lv_anim_init(&a);
    lv_anim_set_var(&a, obj);
    lv_anim_set_exec_cb(&a, logo_step);
    lv_anim_set_values(&a, 0, CODEKEEB_LOGO_STEPS);
    lv_anim_set_time(&a, CODEKEEB_LOGO_STEPS * CODEKEEB_LOGO_STEP_MS);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);

    return obj;
}
