# CODE/KEEB common firmware module

What the wireless CODE/KEEB keyboards share: RGB engine, layer and key
colours, text macros, live encoder bindings, battery reading, automatic
sleep, notices on the right screen, power off key and the ZMK Studio
requests used by the web configurator.

Each keyboard repository only keeps what is its own (keymap, wiring,
`.conf`) and imports this module from its `config/west.yml` at a **fixed
commit**. To ship a change: commit it here, then move `revision` in the
keyboards that should get it.

The only per-board data the code needs is the `codekeeb,layer-pixels`
node of the overlays (which LED is under which key).

MIT. The RGB engine comes from
[zmk-rgb-fx](https://github.com/crystalplanet/zmk-rgb-fx), (c) Kuba Birecki.
