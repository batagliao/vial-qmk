// Copyright 2026 Lucas Batagliao
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "oled.c"

// Definição das 4 Layers
enum layers {
    _MEET = 0,
    _MOUSE,
    _MEDIA,
    _CODE
};

// NEW Session
enum custom_keycodes {
    MC_NEW = QK_KB_0,
    MC_USAGE
};

// Mapa de teclas inicial (você vai mudar isso visualmente no VIAL depois)
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_MEET] = LAYOUT(
        LCTL(KC_D), LCTL(KC_E), LCA(KC_H),
        LCA(KC_T), LSFT(KC_M), LCA(KC_T),
        TO(_MOUSE) // Botão do encoder muda de layer
    ),
    [_MOUSE] = LAYOUT(
        MS_BTN1, MS_UP, MS_BTN2,
        MS_LEFT, MS_DOWN, MS_RGHT,
        TO(_MEDIA)
    ),
    [_MEDIA] = LAYOUT(
        KC_MPRV, KC_MPLY, KC_MNXT,
        KC_MUTE, KC_VOLD, KC_VOLU,
        TO(_CODE)
    ),
    [_CODE] = LAYOUT(
        C(S(KC_C)), C(S(KC_V)), KC_F12,
        S(KC_TAB), MC_NEW, MC_USAGE,
        TO(_MEET)
    )
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_MEET] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }, // Layer 0: Volume - / +
    [_MOUSE] = { ENCODER_CCW_CW(MS_WHLU, MS_WHLD) }, // Layer 1: Scroll Cima / Baixo
    [_MEDIA] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }, // Layer 2: Volume - / +
    [_CODE] = { ENCODER_CCW_CW(MS_WHLU, MS_WHLD) } // Layer 3: Aba Anterior / Próxima
};
#endif


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MC_NEW:
            if (record->event.pressed) {
                SEND_STRING("/clear" SS_TAP(X_ENT));
            }
            return false;
            break;
        case MC_USAGE:
            if (record->event.pressed) {
                SEND_STRING("/usage" SS_TAP(X_ENT));
            }
            return false;
            break;
    }
    if (record->event.pressed) {
        if (record->event.type == ENCODER_CW_EVENT) {
            enc_last_dir   = 1;
            enc_anim_timer = timer_read32();
        } else if (record->event.type == ENCODER_CCW_EVENT) {
            enc_last_dir   = -1;
            enc_anim_timer = timer_read32();
        }
    }
    return true;
}
