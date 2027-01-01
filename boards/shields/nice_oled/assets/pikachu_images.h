#pragma once
#include <lvgl.h>

/* 37x32 in panel coordinates, read as 32 wide x 37 high. */

#define PIKA_SIT_COUNT 28
#define PIKA_SIT_MS 7840
extern const lv_img_dsc_t *const pika_sit[PIKA_SIT_COUNT];
#define PIKA_CROUCH_COUNT 7
#define PIKA_CROUCH_MS 2240
extern const lv_img_dsc_t *const pika_crouch[PIKA_CROUCH_COUNT];
#define PIKA_WALK_COUNT 2
#define PIKA_WALK_MS 380
extern const lv_img_dsc_t *const pika_walk[PIKA_WALK_COUNT];
#define PIKA_RUN_COUNT 4
#define PIKA_RUN_MS 280
extern const lv_img_dsc_t *const pika_run[PIKA_RUN_COUNT];
