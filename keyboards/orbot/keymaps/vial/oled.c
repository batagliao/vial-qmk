// Controle visual da direção e tempo do giro do encoder
static uint32_t enc_anim_timer = 0;
static int8_t   enc_last_dir   = 0; // -1 = anti-horário (<), 1 = horário (>), 0 = parado

bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) {
        enc_last_dir   = clockwise ? 1 : -1;
        enc_anim_timer = timer_read32();
    }
    return true; // Retorna true para o Vial continuar executando a ação configurada no encoder
}


#ifdef OLED_ENABLE

// Ícones 16x16 pixels (32 bytes cada, formato vertical page-addressed do SSD1306)
static const char PROGMEM icon_meet[] = {
    0xf0, 0xfc, 0x1e, 0xee, 0xe7, 0x23, 0x23, 0x23, 0x23, 0xe3, 0xe3, 0xe7, 0xe6, 0x1e, 0xfc, 0xf0,
    0xff, 0xff, 0xc8, 0xc7, 0xe7, 0xc4, 0xc4, 0xc4, 0xc4, 0xc7, 0xc7, 0xe7, 0x77, 0x78, 0x3f, 0x0f
}; // Câmera de reunião

// static const char PROGMEM icon_meet[] = {
//     0x00, 0xf8, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0xf8, 0x00, 0x70, 0x88, 0x04, 0xfe, 0x00,
//     0x00, 0x1f, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1f, 0x00, 0x0e, 0x11, 0x20, 0x7f, 0x00
// }; // Câmera de reunião

// static const char PROGMEM icon_mouse[] = {
//     0x00, 0x00, 0xfc, 0x08, 0x10, 0x20, 0x40, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
//     0x00, 0x00, 0x3f, 0x08, 0x04, 0x12, 0x61, 0x81, 0x61, 0x1e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
// }; // Ponteiro de mouse

static const char PROGMEM icon_mouse[] = {
    0x00, 0x00, 0x00, 0xfc, 0x8e, 0x87, 0x83, 0xff, 0xff, 0x83, 0x87, 0x8e, 0xfc, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x3f, 0x70, 0xe0, 0xc0, 0xc0, 0xc0, 0xc0, 0xe0, 0x70, 0x3f, 0x00, 0x00, 0x00
}; // Ponteiro de mouse

// static const char PROGMEM icon_media[] = {
//     0x00, 0x00, 0x00, 0xf0, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00,
//     0x00, 0x38, 0x7c, 0x7f, 0x38, 0x00, 0x00, 0x00, 0x1c, 0x3e, 0x3f, 0x1c, 0x00, 0x00, 0x00, 0x00
// }; // Nota musical

static const char PROGMEM icon_media[] = {
    0xf8, 0x1c, 0x0c, 0x04, 0x04, 0xe4, 0xe4, 0x64, 0xc4, 0xc4, 0x84, 0x04, 0x04, 0x0c, 0x1c, 0xf8,
    0x1f, 0x38, 0x30, 0x20, 0x20, 0x27, 0x2f, 0x26, 0x27, 0x23, 0x21, 0x21, 0x20, 0x30, 0x38, 0x1f
}; // Nota musical

// static const char PROGMEM icon_code[] = {
//     0x00, 0x80, 0x40, 0x20, 0x10, 0x00, 0x00, 0x80, 0x60, 0x18, 0x00, 0x10, 0x20, 0x40, 0x80, 0x00,
//     0x00, 0x01, 0x02, 0x04, 0x08, 0x00, 0x18, 0x06, 0x01, 0x00, 0x00, 0x08, 0x04, 0x02, 0x01, 0x00
// }; // Símbolo </>

static const char PROGMEM icon_code[] = {
    0x80, 0xc0, 0xe0, 0xf0, 0x70, 0x00, 0x00, 0xe0, 0xfc, 0x7c, 0x00, 0x70, 0xf0, 0xe0, 0xc0, 0x80,
    0x01, 0x03, 0x07, 0x0f, 0x0e, 0x00, 0x3e, 0x3f, 0x07, 0x00, 0x00, 0x0e, 0x0f, 0x07, 0x03, 0x01
}; // Símbolo </>

// Rótulos de 3 caracteres para os 6 botões em cada uma das 4 layers
// Ordem: {SupEsq, SupMeio, SupDir, InfEsq, InfMeio, InfDir}
static const char layer_labels[4][6][4] = {
    {"MIC", "CAM", "HND", "PST", "PIC", "CHT"}, // Layer 0: Reuniões
    {"CLK", "UP", "RCK", "LFT", "DWN", "RGT"}, // Layer 1: Mouse / Nav
    {"PRV", "PLY", "NXT", "MUT", "VDN", "VUP"}, // Layer 2: Mídia
    {"CPY", "PST", "F12", "MOD", "NEW", "USG"}  // Layer 3: Código / Atalhos
};

static const char layer_names[4][5] = {"MEET", "MOUS", "MEDI", "CODE"};
static const char enc_labels[4][4]  = {"VOL", "SCR", "VOL", "SCR"};

static void draw_icon_16x16(uint8_t col, const char *icon) {
    oled_set_cursor(col, 0);
    oled_write_raw_P(icon, 16);
    oled_set_cursor(col, 1);
    oled_write_raw_P(icon + 16, 16);
}

static void draw_dividers(void) {
    // Linhas divisórias verticais (em x=25 e x=100) e horizontal (em y=15)
    for (uint8_t y = 0; y < 32; y++) {
        oled_write_pixel(25, y, true);
        oled_write_pixel(102, y, true);
    }
    for (uint8_t x = 27; x < 99; x++) {
        oled_write_pixel(x, 14, true);
    }
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    oled_clear();
    return OLED_ROTATION_0; // Mude para OLED_ROTATION_180 se estiver de ponta-cabeça
}


// ... [Mantenha aqui os arrays icon_meet, icon_mouse, icon_media, icon_code, layer_labels, etc.] ...
bool oled_task_user(void) {
    uint8_t layer = get_highest_layer(layer_state);
    if (layer > 3) layer = 0;

    // 1. ESQUERDA: Ícone da Layer + Nome invertido abaixo
    const char *icons[4] = {icon_meet, icon_mouse, icon_media, icon_code};
    draw_icon_16x16(1, icons[layer]);
    oled_set_cursor(0, 3);
    oled_write(layer_names[layer], true); // 'true' = fundo branco preenchido

    // 2. CENTRO: Grade 3x2 dos 6 switches (inverte cor quando pressionado)
    // Linha superior (matriz [0,0], [0,1], [0,2]) -> cursor Y = 0
    oled_set_cursor(5, 0);
    oled_write(layer_labels[layer][0], matrix_is_on(0, 0));
    oled_write_P(PSTR(" "), false);
    oled_write(layer_labels[layer][1], matrix_is_on(0, 1));
    oled_write_P(PSTR(" "), false);
    oled_write(layer_labels[layer][2], matrix_is_on(0, 2));

    // Linha inferior (matriz [1,0], [1,1], [1,2]) -> cursor Y = 2
    oled_set_cursor(5, 3);
    oled_write(layer_labels[layer][3], matrix_is_on(1, 0));
    oled_write_P(PSTR(" "), false);
    oled_write(layer_labels[layer][4], matrix_is_on(1, 1));
    oled_write_P(PSTR(" "), false);
    oled_write(layer_labels[layer][5], matrix_is_on(1, 2));

    // 3. DIREITA: Encoder com destaque animado na direção do giro
    if (enc_last_dir != 0 && timer_elapsed32(enc_anim_timer) > 350) {
        enc_last_dir = 0; // Apaga o destaque após 350ms sem girar
    }

    oled_set_cursor(18, 0);
    oled_write_P(PSTR("<"), enc_last_dir == -1);
    oled_write_P(PSTR(" "), false);
    oled_write_P(PSTR(">"), enc_last_dir == 1);

    oled_set_cursor(18, 1);
    oled_write(enc_labels[layer], false);

    oled_set_cursor(18, 3);
    oled_write_P(PSTR("^LY"), matrix_is_on(2, 0)); // '^' representa seta para cima sem estourar largura

    // Desenha as divisórias entre os blocos
    draw_dividers();

    return false;
}
#endif
