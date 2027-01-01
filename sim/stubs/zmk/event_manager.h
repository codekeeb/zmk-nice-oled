#pragma once
typedef struct zmk_event { int x; } zmk_event_t;
#define ZMK_LISTENER(n, cb) int (*fx_listener)(const zmk_event_t *) = cb;
#define ZMK_SUBSCRIPTION(a, b)
