#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <errno.h>
#include <math.h>
#include "cfg.h"
struct device { const char *name; const void *config; const void *api; void *data; };
extern const struct device fxdev;
#define DT_NODE_HAS_PROP(a, b) 1
#define DT_INST(a, b) 0
#define DT_DRV_INST(i) 0
#define DEVICE_DT_GET(x) (&fxdev)
#define DT_INST_PROP(i, p) P_##p
#define DT_INST_PROP_LEN(i, p) L_##p
#define DT_INST_ENUM_IDX(i, p) 0
#define DT_INST_FOREACH_STATUS_OKAY(F) F(0)
#define DEVICE_DT_INST_DEFINE(i, initfn, pm, d, c, lvl, prio, a) \
    const struct device fxdev = {"fx", c, a, d}; \
    int fx_init(void) { return (initfn)(&fxdev); }
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(v, l, h) MIN(MAX(v, l), h)
#define CONFIG_ZMK_RGB_FX_FPS 30
#define CONFIG_ZMK_RGB_FX_PIXEL_DISTANCE 1
uint32_t k_cycle_get_32(void);
uint32_t k_uptime_get_32(void);
