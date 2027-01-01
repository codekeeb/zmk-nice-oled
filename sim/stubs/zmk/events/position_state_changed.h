#pragma once
#include <zmk/event_manager.h>
#define ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL 255
struct zmk_position_state_changed { zmk_event_t h; uint8_t source; uint32_t position; bool state; };
#define as_zmk_position_state_changed(e) ((const struct zmk_position_state_changed *)(e))
