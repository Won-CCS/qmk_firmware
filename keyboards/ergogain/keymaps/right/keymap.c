#include QMK_KEYBOARD_H

enum layers { _BASE, _MOUSE };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* ---------- Layer 0: 通常 ---------- */
    [_BASE] = LAYOUT(
        /* Left */
        KC_Q,   KC_W,   KC_E,   KC_R,   KC_T,
        KC_MINS,KC_A,   KC_S,   KC_D,   KC_F,   KC_G,
        KC_EQL, KC_Z,   KC_X,   KC_C,   KC_V,   KC_B,
        KC_ENT, MO(_MOUSE),KC_SPC,
        /* Right */
        KC_Y,   KC_U,   KC_I,   KC_O,   KC_P,
        KC_H,   KC_J,   KC_K,   KC_L,   KC_SCLN, S(KC_LBRC),
        KC_N,   KC_M,   KC_S,   KC_COMM,KC_DOT,  S(KC_RBRC),
        KC_SPC, KC_BSPC, KC_ENT      // ← ここをMOにして「押している間だけLayer1」
    ),

    /* ---------- Layer 1: クリック用 ---------- */
    [_MOUSE] = LAYOUT(
        /* Left （基本は透過）*/
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS,
        /* Right */
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, MS_BTN1, MS_BTN3, MS_BTN2, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS,   KC_TRNS,   KC_TRNS              // ← 右手下段3キー = 左/中/右クリック
    ),
};

void keyboard_pre_init_user(void) {
    setPinInput(GP3);   // ← これでHi-Z。プルアップ/ダウンも無効
}


// 起動時ログ + RGB初期化
void keyboard_post_init_user(void) {
    debug_enable  = true;
    debug_matrix  = true;
    dprint("keyboard_post_init_user: boot ok\n");

    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    rgblight_sethsv_noeeprom(HSV_WHITE);   // 起動時は白
}

// 500msごとにON/OFF
void matrix_scan_user(void) {
    static uint32_t last;
    static bool on = false;
    if (timer_elapsed32(last) > 500) {
        on = !on;
        if (on) {
            rgblight_sethsv_noeeprom(HSV_BLUE);
        } else {
            rgblight_sethsv_noeeprom(HSV_OFF); // (0,0,0)
        }
        last = timer_read32();
    }
}


// センサの動きが出ているかログする
report_mouse_t pointing_device_task_user(report_mouse_t m) {
    if (m.x || m.y || m.h || m.v) {
        uprintf("pmw motion: x=%d y=%d h=%d v=%d\n", m.x, m.y, m.h, m.v);
    }

    int16_t x = m.x, y = m.y;

    // 例：90°回転
    int16_t nx =  -y, ny = -x;

    m.x = nx; m.y = ny;

    return m;
}