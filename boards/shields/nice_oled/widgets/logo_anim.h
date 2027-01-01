/* SPDX-License-Identifier: MIT */
#pragma once

#include <lvgl.h>

#define CODEKEEB_LOGO_STEPS 200
#define CODEKEEB_LOGO_STEP_MS 40

/* One entry per step; steps that look the same share their picture. */
extern const lv_img_dsc_t *const codekeeb_logo_imgs[CODEKEEB_LOGO_STEPS];

/* The CODE/KEEB logo (hyperspace), already running. Deleting the object
 * stops it. */
lv_obj_t *codekeeb_logo_create(lv_obj_t *parent);
