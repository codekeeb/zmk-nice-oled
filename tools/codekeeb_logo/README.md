# CODE/KEEB logo animation

`boards/shields/nice_oled/assets/codekeeb_logo.c` is generated, do not edit it.
200 steps of 40 ms, 69x32, drawn by `widgets/logo_anim.c`.

The generator needs the brand artwork, so it is kept with it and not in this
repository. The previous animation (crystal pill, 48 frames) and its generator
are in the history, up to 02849c6.

`test.c` plays the real files on the real LVGL and checks every picture that
reaches the display (see `.github/workflows/logo.yml`).
