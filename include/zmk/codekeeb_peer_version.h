/*
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <stddef.h>

/* Firmware version of the right half; "" until it has answered, or when
 * its firmware is too old to say. */
void codekeeb_peer_version(char *out, size_t size);
