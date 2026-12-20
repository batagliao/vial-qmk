// Copyright 2026 Lucas Batagliao
// SPDX-License-Identifier: GPL-2.0-or-later


#include QMK_KEYBOARD_H

// Definição das 4 Layers
enum layers {
    _BASE = 0,
    _LAYER1,
    _LAYER2,
    _LAYER3
};

// Mapa de teclas inicial (você vai mudar isso visualmente no VIAL depois)
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_A, KC_B, KC_C,
        KC_D, KC_E, KC_F,
        TO(_LAYER1) // Botão do encoder muda de layer
    ),
    [_LAYER1] = LAYOUT(
        KC_1, KC_2, KC_3,
        KC_4, KC_5, KC_6,
        TO(_LAYER2)
    ),
    [_LAYER2] = LAYOUT(
        KC_F1, KC_F2, KC_F3,
        KC_F4, KC_F5, KC_F6,
        TO(_LAYER3)
    ),
    [_LAYER3] = LAYOUT(
        KC_Z, KC_X, KC_C,
        KC_V, KC_B, KC_N,
        TO(_BASE)
    )
};

// Comportamento do Rotary Encoder
#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_LAYER1] = { ENCODER_CCW_CW(KC_DOWN, KC_UP) },
    [_LAYER2] = { ENCODER_CCW_CW(KC_LEFT, KC_RGHT) },
    [_LAYER3] = { ENCODER_CCW_CW(KC_PGDN, KC_PGUP) }
};
#endif

// Código da Tela OLED
#ifdef OLED_ENABLE
bool oled_task_user(void) {
    // Desenha o Título Fixo
    oled_write_P(PSTR("MEU MACROPAD\n\n"), false);

    // Identifica a Layer ativa e escreve na tela
    uint8_t layer = get_highest_layer(layer_state);
    switch (layer) {
        case _BASE:
            oled_write_P(PSTR("Layer: PADRAO\n"), false);
            break;
        case _LAYER1:
            oled_write_P(PSTR("Layer: NAVEGACAO\n"), false);
            break;
        case _LAYER2:
            oled_write_P(PSTR("Layer: MIDIA\n"), false);
            break;
        case _LAYER3:
            oled_write_P(PSTR("Layer: JOGOS\n"), false);
            break;
        default:
            oled_write_P(PSTR("Layer: ???\n"), false);
            break;
    }
    return false;
}
#endif
