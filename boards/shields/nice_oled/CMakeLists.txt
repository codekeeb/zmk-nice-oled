if(CONFIG_ZMK_DISPLAY AND CONFIG_NICE_OLED_WIDGET_STATUS)

    zephyr_library()
    file(GLOB font_sources src/fonts/*.c)
    zephyr_library_sources(${ZEPHYR_BASE}/misc/empty_file.c)
    zephyr_library_include_directories(${ZEPHYR_LVGL_MODULE_DIR})
    zephyr_library_include_directories(${ZEPHYR_BASE}/lib/gui/lvgl/)
    zephyr_library_include_directories(${ZEPHYR_BASE}/drivers)
    zephyr_library_include_directories(${CMAKE_SOURCE_DIR}/include)
    zephyr_library_include_directories(${ZEPHYR_CURRENT_MODULE_DIR}/include)
    zephyr_library_include_directories(${ZEPHYR_CURRENT_CMAKE_DIR}/include)
    zephyr_library_include_directories(include)
    zephyr_library_sources(${font_sources})

    if (CONFIG_NICE_OLED_WIDGET_RAW_HID_DRIVER)
      zephyr_library_sources(src/raw_hid/events.c)
      zephyr_library_sources(src/raw_hid/usb_hid.c)
      zephyr_library_sources(src/raw_hid/hid.c)

      if (CONFIG_ZMK_BLE)
        zephyr_library_sources(src/raw_hid/hog.c)
      endif()

    endif()

    if(CONFIG_NICE_OLED_WIDGET_RAW_HID_DRIVER)
      zephyr_include_directories(include)
      zephyr_include_directories(${APPLICATION_SOURCE_DIR}/include)
    endif()

    # CODEKEEB: expone include/ a TODO el build, no solo a esta libreria.
    # zephyr_library_include_directories() es local, asi que el codigo del
    # zmk-config (p.ej. el handler RPC que selecciona la animacion desde
    # ZMK Studio) no encontraba <nice_oled/oled_anim.h> y se compilaba
    # vacio en silencio.
    zephyr_include_directories(include)

    zephyr_library_sources(custom_status_screen.c)
    zephyr_library_sources(assets/images.c)

    if(CONFIG_NICE_OLED_WIDGET_CENTRAL_SHOW_BATTERY_PERIPHERAL_ALL OR CONFIG_NICE_OLED_WIDGET_CENTRAL_SHOW_BATTERY_PERIPHERAL_ONLY OR CONFIG_NICE_OLED_WIDGET_CENTRAL_SHOW_BATTERY_PERIPHERAL_AND_CENTRAL)
      # TODO
      # target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_CENTRAL_SHOW_BATTERY_PERIPHERAL_ALL app PRIVATE widgets/bolt.c)
      # target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_CENTRAL_SHOW_BATTERY_PERIPHERAL_ALL app PRIVATE widgets/gear_icon.c)
      # target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_CENTRAL_SHOW_BATTERY_PERIPHERAL_ALL app PRIVATE widgets/disconnected_icon.c)
      # target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_CENTRAL_SHOW_BATTERY_PERIPHERAL_ALL app PRIVATE widgets/warning_animation.c)
    else()
      zephyr_library_sources(widgets/battery.c)
    endif()
    zephyr_library_sources(widgets/output.c)
    zephyr_library_sources(widgets/util.c)

    if(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SELECTABLE)
      # Nucleo + behavior del selector de animacion: en AMBAS mitades
      # (el behavior es de locality global).
      zephyr_library_sources(src/oled_anim.c)
      zephyr_library_sources(src/behavior_oled_anim.c)
      # Relay para fijar la animacion por indice desde el central
      # (ZMK Studio). Ver src/behavior_oled_set.c.
      zephyr_library_sources(src/behavior_oled_set.c)
      # The customer's own picture, sent from the web configurator.
      zephyr_library_sources(src/oled_image.c)
      zephyr_library_sources(src/behavior_oled_image.c)
    endif()

    # Ciclo de la vista de WPM de la pantalla central.
    if(CONFIG_NICE_OLED_WPM_VIEW_SELECTABLE)
      zephyr_library_sources(src/wpm_view.c)
      zephyr_library_sources(src/behavior_wpm_view.c)
    endif()

    zephyr_library_sources(assets/vim.c)
    if(CONFIG_NICE_OLED_SHOW_SLEEP_ART_ON_IDLE OR CONFIG_NICE_OLED_SHOW_SLEEP_ART_ON_IDLE)
      zephyr_library_sources(assets/sleep_status_art.c)
      zephyr_library_sources(widgets/sleep_status.c)
    endif()

    zephyr_library_sources(assets/luna_images.c)
    if(NOT CONFIG_ZMK_SPLIT OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
      zephyr_library_sources(assets/pikachu_images.c)
    endif()
    zephyr_library_sources(assets/bongo_cat_images.c)


    if(NOT CONFIG_ZMK_SPLIT OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL)

      if(CONFIG_NICE_OLED_WIDGET_WPM)
        zephyr_library_sources(widgets/wpm.c)
        # CODEKEEB: con el ciclo hacen falta LOS TRES widgets, no solo el
        # que estuviera elegido: screen.c los inicializa todos y oculta
        # los que no tocan. Sin esto el enlazado falla con undefined
        # reference a zmk_widget_luna_* / responsive_bongo_cat_*.
        if(CONFIG_NICE_OLED_WPM_VIEW_SELECTABLE)
          target_sources(app PRIVATE widgets/luna.c)
          target_sources(app PRIVATE widgets/bongo_cat.c)
        else()
          target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_WPM_LUNA app PRIVATE widgets/luna.c)
          target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_WPM_BONGO_CAT app PRIVATE widgets/bongo_cat.c)
        endif()
      endif()

      if(CONFIG_NICE_OLED_WIDGET_CONNECTION_STATUS)
        # TODO
      endif()

      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_HID_INDICATORS app PRIVATE widgets/hid_indicators.c)
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_MODIFIERS_INDICATORS_LUNA app PRIVATE widgets/modifiers.c)
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_MODIFIERS_INDICATORS_FIXED_SYMBOL app PRIVATE assets/modifiers_sym.c)

      if(CONFIG_NICE_OLED_WIDGET_RESPONSIVE)
        # target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_RESPONSIVE_BONGO_CAT app PRIVATE assets/responsive_bongo_cat_images.c)
        target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_RESPONSIVE_BONGO_CAT app PRIVATE widgets/responsive_bongo_cat.c)
      endif()

      if(CONFIG_NICE_OLED_WIDGET_LAYER)
        zephyr_library_sources(widgets/layer.c)
      endif()

      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_PROFILE_BIG app PRIVATE assets/profile_active.c)
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_PROFILE_BIG app PRIVATE assets/profile.c)
      zephyr_library_sources(widgets/profile.c)
      zephyr_library_sources(widgets/screen.c)
    else()

      if(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_WPM)
        target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_WPM app PRIVATE widgets/luna.c)
      endif()

      zephyr_library_sources(assets/crystal.c)
      if(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SELECTABLE)
        # Todas las animaciones compiladas para poder ciclarlas en caliente.
        zephyr_library_sources(assets/cat.c)
        zephyr_library_sources(assets/head.c)
        zephyr_library_sources(assets/spaceman.c)
        zephyr_library_sources(assets/pokemon.c)
        zephyr_library_sources(assets/codekeeb_logo.c)
        zephyr_library_sources(widgets/logo_anim.c)
      endif()
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_CAT app PRIVATE assets/cat.c)
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_SPACEMAN app PRIVATE assets/spaceman.c)
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_HEAD app PRIVATE assets/head.c)
      # target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL_VIM app PRIVATE assets/vim.c)
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_STATIC_IMAGE_PERIPHERAL_VIP_MARCOS app PRIVATE assets/vip_marcos.c)
      target_sources_ifdef(CONFIG_NICE_OLED_WIDGET_ANIMATION_PERIPHERAL_POKEMON app PRIVATE assets/pokemon.c)
      zephyr_library_sources(widgets/animation.c)
      zephyr_library_sources(widgets/screen_peripheral.c)
      if(CONFIG_NICE_OLED_TOAST)
        zephyr_library_sources(widgets/toast.c)
      endif()
    endif()
endif()
