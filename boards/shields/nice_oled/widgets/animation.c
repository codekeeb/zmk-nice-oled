#include "animation.h"
#if !IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SMART_BATTERY)
#include <stdlib.h>
#include <zephyr/kernel.h>

LV_IMG_DECLARE(crystal_01);
LV_IMG_DECLARE(crystal_02);
LV_IMG_DECLARE(crystal_03);
LV_IMG_DECLARE(crystal_04);
LV_IMG_DECLARE(crystal_05);
LV_IMG_DECLARE(crystal_06);
LV_IMG_DECLARE(crystal_07);
LV_IMG_DECLARE(crystal_08);
LV_IMG_DECLARE(crystal_09);
LV_IMG_DECLARE(crystal_10);
LV_IMG_DECLARE(crystal_11);
LV_IMG_DECLARE(crystal_12);
LV_IMG_DECLARE(crystal_13);
LV_IMG_DECLARE(crystal_14);
LV_IMG_DECLARE(crystal_15);
LV_IMG_DECLARE(crystal_16);

const lv_img_dsc_t *crystal_imgs[] = {
    &crystal_01, &crystal_02, &crystal_03, &crystal_04, &crystal_05, &crystal_06,
    &crystal_07, &crystal_08, &crystal_09, &crystal_10, &crystal_11, &crystal_12,
    &crystal_13, &crystal_14, &crystal_15, &crystal_16,
};

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SELECTABLE)
/* Modo seleccionable: todas las animaciones compiladas, cambiables en
 * caliente con el behavior &oledanim (ver oled_anim.c). */

#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <nice_oled/events/oled_anim_changed.h>
#include <nice_oled/oled_anim.h>
#include <nice_oled/oled_image.h>
#if IS_ENABLED(CONFIG_NICE_OLED_TOAST)
#include <nice_oled/toast.h>
#endif

LV_IMG_DECLARE(cat_0);
LV_IMG_DECLARE(cat_1);
LV_IMG_DECLARE(cat_2);
LV_IMG_DECLARE(cat_3);
LV_IMG_DECLARE(cat_4);
LV_IMG_DECLARE(cat_5);
LV_IMG_DECLARE(cat_6);
LV_IMG_DECLARE(cat_7);
static const lv_img_dsc_t *sel_cat_imgs[] = {&cat_0, &cat_1, &cat_2, &cat_3,
                                             &cat_4, &cat_5, &cat_6, &cat_7};

LV_IMG_DECLARE(head_00);
LV_IMG_DECLARE(head_01);
LV_IMG_DECLARE(head_02);
LV_IMG_DECLARE(head_03);
LV_IMG_DECLARE(head_04);
LV_IMG_DECLARE(head_05);
LV_IMG_DECLARE(head_06);
LV_IMG_DECLARE(head_07);
LV_IMG_DECLARE(head_08);
LV_IMG_DECLARE(head_09);
LV_IMG_DECLARE(head_10);
LV_IMG_DECLARE(head_11);
LV_IMG_DECLARE(head_12);
LV_IMG_DECLARE(head_13);
LV_IMG_DECLARE(head_14);
LV_IMG_DECLARE(head_15);
static const lv_img_dsc_t *sel_head_imgs[] = {
    &head_00, &head_01, &head_02, &head_03, &head_04, &head_05, &head_06, &head_07,
    &head_08, &head_09, &head_10, &head_11, &head_12, &head_13, &head_14, &head_15};

LV_IMG_DECLARE(spaceman_00);
LV_IMG_DECLARE(spaceman_01);
LV_IMG_DECLARE(spaceman_02);
LV_IMG_DECLARE(spaceman_03);
LV_IMG_DECLARE(spaceman_04);
LV_IMG_DECLARE(spaceman_05);
LV_IMG_DECLARE(spaceman_06);
LV_IMG_DECLARE(spaceman_07);
LV_IMG_DECLARE(spaceman_08);
LV_IMG_DECLARE(spaceman_09);
LV_IMG_DECLARE(spaceman_10);
LV_IMG_DECLARE(spaceman_11);
LV_IMG_DECLARE(spaceman_12);
LV_IMG_DECLARE(spaceman_13);
LV_IMG_DECLARE(spaceman_14);
LV_IMG_DECLARE(spaceman_15);
LV_IMG_DECLARE(spaceman_16);
LV_IMG_DECLARE(spaceman_17);
LV_IMG_DECLARE(spaceman_18);
LV_IMG_DECLARE(spaceman_19);
static const lv_img_dsc_t *sel_spaceman_imgs[] = {
    &spaceman_00, &spaceman_01, &spaceman_02, &spaceman_03, &spaceman_04,
    &spaceman_05, &spaceman_06, &spaceman_07, &spaceman_08, &spaceman_09,
    &spaceman_10, &spaceman_11, &spaceman_12, &spaceman_13, &spaceman_14,
    &spaceman_15, &spaceman_16, &spaceman_17, &spaceman_18, &spaceman_19};

LV_IMG_DECLARE(pokemon_00);
LV_IMG_DECLARE(pokemon_01);
LV_IMG_DECLARE(pokemon_02);
LV_IMG_DECLARE(pokemon_03);
LV_IMG_DECLARE(pokemon_04);
LV_IMG_DECLARE(pokemon_05);
LV_IMG_DECLARE(pokemon_06);
LV_IMG_DECLARE(pokemon_07);
LV_IMG_DECLARE(pokemon_08);
LV_IMG_DECLARE(pokemon_09);
LV_IMG_DECLARE(pokemon_10);
LV_IMG_DECLARE(pokemon_11);
LV_IMG_DECLARE(pokemon_12);
LV_IMG_DECLARE(pokemon_13);
LV_IMG_DECLARE(pokemon_14);
LV_IMG_DECLARE(pokemon_15);
LV_IMG_DECLARE(pokemon_16);
LV_IMG_DECLARE(pokemon_17);
LV_IMG_DECLARE(pokemon_18);
LV_IMG_DECLARE(pokemon_19);
LV_IMG_DECLARE(pokemon_20);
LV_IMG_DECLARE(pokemon_21);
LV_IMG_DECLARE(pokemon_22);
LV_IMG_DECLARE(pokemon_23);
LV_IMG_DECLARE(pokemon_24);
LV_IMG_DECLARE(pokemon_25);
LV_IMG_DECLARE(pokemon_26);
LV_IMG_DECLARE(pokemon_27);
LV_IMG_DECLARE(pokemon_28);
LV_IMG_DECLARE(pokemon_29);
LV_IMG_DECLARE(pokemon_30);
LV_IMG_DECLARE(pokemon_31);
LV_IMG_DECLARE(pokemon_32);
LV_IMG_DECLARE(pokemon_33);
LV_IMG_DECLARE(pokemon_34);
LV_IMG_DECLARE(pokemon_35);
LV_IMG_DECLARE(pokemon_36);
LV_IMG_DECLARE(pokemon_37);
LV_IMG_DECLARE(pokemon_38);
LV_IMG_DECLARE(pokemon_39);
LV_IMG_DECLARE(pokemon_40);
LV_IMG_DECLARE(pokemon_41);
LV_IMG_DECLARE(pokemon_42);
LV_IMG_DECLARE(pokemon_43);
LV_IMG_DECLARE(pokemon_44);
LV_IMG_DECLARE(pokemon_45);
LV_IMG_DECLARE(pokemon_46);
LV_IMG_DECLARE(pokemon_47);
static const lv_img_dsc_t *sel_pokemon_imgs[] = {
    &pokemon_00, &pokemon_01, &pokemon_02, &pokemon_03, &pokemon_04, &pokemon_05, &pokemon_06,
    &pokemon_07, &pokemon_08, &pokemon_09, &pokemon_10, &pokemon_11, &pokemon_12, &pokemon_13,
    &pokemon_14, &pokemon_15, &pokemon_16, &pokemon_17, &pokemon_18, &pokemon_19, &pokemon_20,
    &pokemon_21, &pokemon_22, &pokemon_23, &pokemon_24, &pokemon_25, &pokemon_26, &pokemon_27,
    &pokemon_28, &pokemon_29, &pokemon_30, &pokemon_31, &pokemon_32, &pokemon_33, &pokemon_34,
    &pokemon_35, &pokemon_36, &pokemon_37, &pokemon_38, &pokemon_39, &pokemon_40, &pokemon_41,
    &pokemon_42, &pokemon_43, &pokemon_44, &pokemon_45, &pokemon_46, &pokemon_47};

/* Logo CODE/KEEB animado: la pildora es un cristal que gira y un destello
   cruza las letras. Lo genera tools/codekeeb_logo/gen.py. */
LV_IMG_DECLARE(codekeeb_logo_00);
LV_IMG_DECLARE(codekeeb_logo_01);
LV_IMG_DECLARE(codekeeb_logo_02);
LV_IMG_DECLARE(codekeeb_logo_03);
LV_IMG_DECLARE(codekeeb_logo_04);
LV_IMG_DECLARE(codekeeb_logo_05);
LV_IMG_DECLARE(codekeeb_logo_06);
LV_IMG_DECLARE(codekeeb_logo_07);
LV_IMG_DECLARE(codekeeb_logo_08);
LV_IMG_DECLARE(codekeeb_logo_09);
LV_IMG_DECLARE(codekeeb_logo_10);
LV_IMG_DECLARE(codekeeb_logo_11);
LV_IMG_DECLARE(codekeeb_logo_12);
LV_IMG_DECLARE(codekeeb_logo_13);
LV_IMG_DECLARE(codekeeb_logo_14);
LV_IMG_DECLARE(codekeeb_logo_15);
LV_IMG_DECLARE(codekeeb_logo_16);
LV_IMG_DECLARE(codekeeb_logo_17);
LV_IMG_DECLARE(codekeeb_logo_18);
LV_IMG_DECLARE(codekeeb_logo_19);
LV_IMG_DECLARE(codekeeb_logo_20);
LV_IMG_DECLARE(codekeeb_logo_21);
LV_IMG_DECLARE(codekeeb_logo_22);
LV_IMG_DECLARE(codekeeb_logo_23);
LV_IMG_DECLARE(codekeeb_logo_24);
LV_IMG_DECLARE(codekeeb_logo_25);
LV_IMG_DECLARE(codekeeb_logo_26);
LV_IMG_DECLARE(codekeeb_logo_27);
LV_IMG_DECLARE(codekeeb_logo_28);
LV_IMG_DECLARE(codekeeb_logo_29);
LV_IMG_DECLARE(codekeeb_logo_30);
LV_IMG_DECLARE(codekeeb_logo_31);
LV_IMG_DECLARE(codekeeb_logo_32);
LV_IMG_DECLARE(codekeeb_logo_33);
LV_IMG_DECLARE(codekeeb_logo_34);
LV_IMG_DECLARE(codekeeb_logo_35);
LV_IMG_DECLARE(codekeeb_logo_36);
LV_IMG_DECLARE(codekeeb_logo_37);
LV_IMG_DECLARE(codekeeb_logo_38);
LV_IMG_DECLARE(codekeeb_logo_39);
LV_IMG_DECLARE(codekeeb_logo_40);
LV_IMG_DECLARE(codekeeb_logo_41);
LV_IMG_DECLARE(codekeeb_logo_42);
LV_IMG_DECLARE(codekeeb_logo_43);
LV_IMG_DECLARE(codekeeb_logo_44);
LV_IMG_DECLARE(codekeeb_logo_45);
LV_IMG_DECLARE(codekeeb_logo_46);
LV_IMG_DECLARE(codekeeb_logo_47);
static const lv_img_dsc_t *sel_logo_imgs[] = {
    &codekeeb_logo_00, &codekeeb_logo_01, &codekeeb_logo_02, &codekeeb_logo_03, &codekeeb_logo_04, &codekeeb_logo_05,
    &codekeeb_logo_06, &codekeeb_logo_07, &codekeeb_logo_08, &codekeeb_logo_09, &codekeeb_logo_10, &codekeeb_logo_11,
    &codekeeb_logo_12, &codekeeb_logo_13, &codekeeb_logo_14, &codekeeb_logo_15, &codekeeb_logo_16, &codekeeb_logo_17,
    &codekeeb_logo_18, &codekeeb_logo_19, &codekeeb_logo_20, &codekeeb_logo_21, &codekeeb_logo_22, &codekeeb_logo_23,
    &codekeeb_logo_24, &codekeeb_logo_25, &codekeeb_logo_26, &codekeeb_logo_27, &codekeeb_logo_28, &codekeeb_logo_29,
    &codekeeb_logo_30, &codekeeb_logo_31, &codekeeb_logo_32, &codekeeb_logo_33, &codekeeb_logo_34, &codekeeb_logo_35,
    &codekeeb_logo_36, &codekeeb_logo_37, &codekeeb_logo_38, &codekeeb_logo_39, &codekeeb_logo_40, &codekeeb_logo_41,
    &codekeeb_logo_42, &codekeeb_logo_43, &codekeeb_logo_44, &codekeeb_logo_45, &codekeeb_logo_46, &codekeeb_logo_47};

struct sel_anim {
    const lv_img_dsc_t **imgs;
    uint8_t count;
    uint16_t duration_ms;
};

static const struct sel_anim sel_anims[] = {
    {crystal_imgs, 16, 960},        /* 0: gema/cristal */
    {sel_cat_imgs, 8, 960},         /* 1: gato */
    {sel_head_imgs, 16, 1600},      /* 2: cabeza (10 fps) */
    {sel_spaceman_imgs, 20, 2000},  /* 3: astronauta (10 fps) */
    {sel_pokemon_imgs, 48, 4800},   /* 4: pokemon (10 fps) */
    {sel_logo_imgs, 48, 3600},      /* 5: logo CODE/KEEB (48 x 75 ms) */
};

static lv_obj_t *sel_art = NULL;
static lv_obj_t *sel_canvas = NULL;

/* CODEKEEB: the customer's own picture. Placed where the animations are:
 * below the icons, and above the strip where the notices appear. */
static lv_img_dsc_t custom_dsc[NICE_OLED_IMAGE_MAX_FRAMES];
static const lv_img_dsc_t *custom_imgs[NICE_OLED_IMAGE_MAX_FRAMES];

static bool custom_apply(void) {
    struct nice_oled_image_info image = nice_oled_image_info_get();

    if (image.count == 0) {
        return false;
    }

    for (uint8_t f = 0; f < image.count; f++) {
        const uint8_t *data = nice_oled_image_frame(f);

        if (data == NULL) {
            return false;
        }

        custom_dsc[f] = (lv_img_dsc_t){
            .header.cf = LV_IMG_CF_INDEXED_1BIT,
            .header.w = NICE_OLED_IMAGE_W,
            .header.h = NICE_OLED_IMAGE_H,
            .data_size = 8 + NICE_OLED_IMAGE_FRAME_BYTES,
            .data = data,
        };
        custom_imgs[f] = &custom_dsc[f];
        lv_img_cache_invalidate_src(&custom_dsc[f]);
    }

    if (image.count == 1) {
        /* Still picture: nothing to animate, nothing to redraw. */
        sel_art = lv_img_create(sel_canvas);
        lv_img_set_src(sel_art, &custom_dsc[0]);
    } else {
        sel_art = lv_animimg_create(sel_canvas);
        lv_animimg_set_src(sel_art, (const void **)custom_imgs, image.count);
        lv_animimg_set_duration(sel_art, (uint32_t)image.count * image.frame_ms);
        lv_animimg_set_repeat_count(sel_art, LV_ANIM_REPEAT_INFINITE);
        lv_animimg_start(sel_art);
    }
    lv_obj_align(sel_art, LV_ALIGN_TOP_LEFT, CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CUSTOM_X,
                 0);

    return true;
}

static void sel_apply(uint8_t idx) {
    if (sel_canvas == NULL) {
        return;
    }

    if (sel_art) {
        lv_obj_del(sel_art);
        sel_art = NULL;
    }

    if (idx == NICE_OLED_ANIM_CUSTOM && custom_apply()) {
        return;
    }

    if (idx >= ARRAY_SIZE(sel_anims)) {
        idx = 0;
    }

    sel_art = lv_animimg_create(sel_canvas);
    lv_obj_center(sel_art);
    lv_animimg_set_src(sel_art, (const void **)sel_anims[idx].imgs, sel_anims[idx].count);
    lv_animimg_set_duration(sel_art, sel_anims[idx].duration_ms);
    lv_animimg_set_repeat_count(sel_art, LV_ANIM_REPEAT_INFINITE);
    lv_animimg_start(sel_art);
    lv_obj_align(sel_art, LV_ALIGN_TOP_LEFT, CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CUSTOM_X,
                 CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CUSTOM_Y);
}

struct oled_anim_vm {
    uint8_t index;
};

static void oled_anim_update_cb(struct oled_anim_vm state) { sel_apply(state.index); }

static struct oled_anim_vm oled_anim_get_state(const zmk_event_t *eh) {
    const struct zmk_oled_anim_changed *ev = as_zmk_oled_anim_changed(eh);

    return (struct oled_anim_vm){.index = (ev != NULL) ? ev->index : nice_oled_anim_get()};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_oled_anim, struct oled_anim_vm, oled_anim_update_cb,
                            oled_anim_get_state)
ZMK_SUBSCRIPTION(widget_oled_anim, zmk_oled_anim_changed);

BUILD_ASSERT(ARRAY_SIZE(sel_anims) == NICE_OLED_ANIM_COUNT,
             "NICE_OLED_ANIM_COUNT desincronizado con sel_anims[]");

#endif /* SELECTABLE */

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL)
#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_HEAD)

LV_IMG_DECLARE(head_00);
LV_IMG_DECLARE(head_01);
LV_IMG_DECLARE(head_02);
LV_IMG_DECLARE(head_03);
LV_IMG_DECLARE(head_04);
LV_IMG_DECLARE(head_05);
LV_IMG_DECLARE(head_06);
LV_IMG_DECLARE(head_07);
LV_IMG_DECLARE(head_08);
LV_IMG_DECLARE(head_09);
LV_IMG_DECLARE(head_10);
LV_IMG_DECLARE(head_11);
LV_IMG_DECLARE(head_12);
LV_IMG_DECLARE(head_13);
LV_IMG_DECLARE(head_14);
LV_IMG_DECLARE(head_15);

const lv_img_dsc_t *head_imgs[] = {&head_00, &head_01, &head_02, &head_03, &head_04, &head_05,
                                   &head_06, &head_07, &head_08, &head_09, &head_10, &head_11,
                                   &head_12, &head_13, &head_14, &head_15};

#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CAT)
LV_IMG_DECLARE(cat_0);
LV_IMG_DECLARE(cat_1);
LV_IMG_DECLARE(cat_2);
LV_IMG_DECLARE(cat_3);
LV_IMG_DECLARE(cat_4);
LV_IMG_DECLARE(cat_5);
LV_IMG_DECLARE(cat_6);
LV_IMG_DECLARE(cat_7);

const lv_img_dsc_t *cat_imgs[] = {&cat_0, &cat_1, &cat_2, &cat_3, &cat_4, &cat_5, &cat_6, &cat_7};

#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SPACEMAN)

LV_IMG_DECLARE(spaceman_00);
LV_IMG_DECLARE(spaceman_01);
LV_IMG_DECLARE(spaceman_02);
LV_IMG_DECLARE(spaceman_03);
LV_IMG_DECLARE(spaceman_04);
LV_IMG_DECLARE(spaceman_05);
LV_IMG_DECLARE(spaceman_06);
LV_IMG_DECLARE(spaceman_07);
LV_IMG_DECLARE(spaceman_08);
LV_IMG_DECLARE(spaceman_09);
LV_IMG_DECLARE(spaceman_10);
LV_IMG_DECLARE(spaceman_11);
LV_IMG_DECLARE(spaceman_12);
LV_IMG_DECLARE(spaceman_13);
LV_IMG_DECLARE(spaceman_14);
LV_IMG_DECLARE(spaceman_15);
LV_IMG_DECLARE(spaceman_16);
LV_IMG_DECLARE(spaceman_17);
LV_IMG_DECLARE(spaceman_18);
LV_IMG_DECLARE(spaceman_19);

const lv_img_dsc_t *spaceman_imgs[] = {&spaceman_00, &spaceman_01, &spaceman_02, &spaceman_03,
                                       &spaceman_04, &spaceman_05, &spaceman_06, &spaceman_07,
                                       &spaceman_08, &spaceman_09, &spaceman_10, &spaceman_11,
                                       &spaceman_12, &spaceman_13, &spaceman_14, &spaceman_15,
                                       &spaceman_16, &spaceman_17, &spaceman_18, &spaceman_19};

#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_POKEMON)
LV_IMG_DECLARE(pokemon_00);
LV_IMG_DECLARE(pokemon_01);
LV_IMG_DECLARE(pokemon_02);
LV_IMG_DECLARE(pokemon_03);
LV_IMG_DECLARE(pokemon_04);
LV_IMG_DECLARE(pokemon_05);
LV_IMG_DECLARE(pokemon_06);
LV_IMG_DECLARE(pokemon_07);
LV_IMG_DECLARE(pokemon_08);
LV_IMG_DECLARE(pokemon_09);
LV_IMG_DECLARE(pokemon_10);
LV_IMG_DECLARE(pokemon_11);
LV_IMG_DECLARE(pokemon_12);
LV_IMG_DECLARE(pokemon_13);
LV_IMG_DECLARE(pokemon_14);
LV_IMG_DECLARE(pokemon_15);
LV_IMG_DECLARE(pokemon_16);
LV_IMG_DECLARE(pokemon_17);
LV_IMG_DECLARE(pokemon_18);
LV_IMG_DECLARE(pokemon_19);
LV_IMG_DECLARE(pokemon_20);
LV_IMG_DECLARE(pokemon_21);
LV_IMG_DECLARE(pokemon_22);
LV_IMG_DECLARE(pokemon_23);
LV_IMG_DECLARE(pokemon_24);
LV_IMG_DECLARE(pokemon_25);
LV_IMG_DECLARE(pokemon_26);
LV_IMG_DECLARE(pokemon_27);
LV_IMG_DECLARE(pokemon_28);
LV_IMG_DECLARE(pokemon_29);
LV_IMG_DECLARE(pokemon_30);
LV_IMG_DECLARE(pokemon_31);
LV_IMG_DECLARE(pokemon_32);
LV_IMG_DECLARE(pokemon_33);
LV_IMG_DECLARE(pokemon_34);
LV_IMG_DECLARE(pokemon_35);
LV_IMG_DECLARE(pokemon_36);
LV_IMG_DECLARE(pokemon_37);
LV_IMG_DECLARE(pokemon_38);
LV_IMG_DECLARE(pokemon_39);
LV_IMG_DECLARE(pokemon_40);
LV_IMG_DECLARE(pokemon_41);
LV_IMG_DECLARE(pokemon_42);
LV_IMG_DECLARE(pokemon_43);
LV_IMG_DECLARE(pokemon_44);
LV_IMG_DECLARE(pokemon_45);
LV_IMG_DECLARE(pokemon_46);
LV_IMG_DECLARE(pokemon_47);

const lv_img_dsc_t *pokemon_imgs[] = {
    &pokemon_00, &pokemon_01, &pokemon_02, &pokemon_03, &pokemon_04, &pokemon_05, &pokemon_06,
    &pokemon_07, &pokemon_08, &pokemon_09, &pokemon_10, &pokemon_11, &pokemon_12, &pokemon_13,
    &pokemon_14, &pokemon_15, &pokemon_16, &pokemon_17, &pokemon_18, &pokemon_19, &pokemon_20,
    &pokemon_21, &pokemon_22, &pokemon_23, &pokemon_24, &pokemon_25, &pokemon_26, &pokemon_27,
    &pokemon_28, &pokemon_29, &pokemon_30, &pokemon_31, &pokemon_32, &pokemon_33, &pokemon_34,
    &pokemon_35, &pokemon_36, &pokemon_37, &pokemon_38, &pokemon_39, &pokemon_40, &pokemon_41,
    &pokemon_42, &pokemon_43, &pokemon_44, &pokemon_45, &pokemon_46, &pokemon_47};
#else
#endif
#else // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL)
      // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL)

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL_VIM)
LV_IMG_DECLARE(vim);
#define FIXED_IMAGE_VIM &vim

#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL_VIP_MARCOS)
LV_IMG_DECLARE(vip_marcos);
#define FIXED_IMAGE_VIP_MARCOS &vip_marcos

#else

LV_IMG_DECLARE(vim);
#define FIXED_IMAGE_1 &vim

#endif

#endif // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL)
       // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL)

void draw_animation(lv_obj_t *canvas, struct zmk_widget_screen *widget) {
#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SELECTABLE)
    sel_canvas = canvas;
    sel_apply(nice_oled_anim_get());
    widget_oled_anim_init();
#if IS_ENABLED(CONFIG_NICE_OLED_TOAST)
    nice_oled_toast_init(canvas);
#endif
    return;
#endif

    lv_obj_t *art = lv_animimg_create(canvas);

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL)
    lv_obj_center(art);

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_HEAD)
    lv_animimg_set_src(art, (const void **)head_imgs, 16);
#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CAT)
    lv_animimg_set_src(art, (const void **)cat_imgs, 8);
#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SPACEMAN)
    lv_animimg_set_src(art, (const void **)spaceman_imgs, 20);
#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_POKEMON)
    lv_animimg_set_src(art, (const void **)pokemon_imgs, 48);
#else
    lv_animimg_set_src(art, (const void **)crystal_imgs, 16);
#endif
    lv_animimg_set_duration(art, CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_MS);
    lv_animimg_set_repeat_count(art, LV_ANIM_REPEAT_INFINITE);
    lv_animimg_start(art);

#else // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL)
      // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL)

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL_VIM)
    lv_img_set_src(art, FIXED_IMAGE_VIM);
#elif IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL_VIP_MARCOS)
    lv_img_set_src(art, FIXED_IMAGE_VIP_MARCOS);
#else
    int length = sizeof(crystal_imgs) / sizeof(crystal_imgs[0]);
    srand(k_uptime_get_32());
    int random_index = rand() % length;

    lv_img_set_src(art, crystal_imgs[random_index]);
#endif

#endif // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL)
       // IS_ENABLED(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL)

    if (art) {
        lv_obj_align(art, LV_ALIGN_TOP_LEFT, CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CUSTOM_X, CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CUSTOM_Y);
    }
}
#endif
