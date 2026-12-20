// Copyright 2026 Lucas Batagliao
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#define VIAL_KEYBOARD_UID {0xCB, 0x2D, 0xEE, 0x2D, 0x4A, 0x3F, 0x82, 0xE5}
// #define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
// #define VIAL_UNLOCK_COMBO_COLS { 0, 1 }
#define VIAL_INSECURE

#ifndef ENCODER_A_PINS
#define ENCODER_A_PINS { GP7 }
#endif
#ifndef ENCODER_B_PINS
#define ENCODER_B_PINS { GP6 }
#endif
#define ENCODER_RESOLUTION 4


#define MOUSEKEY_DELAY 0             // Delay before cursor starts moving (ms)
#define MOUSEKEY_INTERVAL 16         // Time between cursor movements (16ms = ~60fps)
#define MOUSEKEY_MOVE_DELTA 8        // Step size per movement
#define MOUSEKEY_MAX_SPEED 6         // Top cursor speed multiplier
#define MOUSEKEY_TIME_TO_MAX 60      // Frames until max speed is reached
