/*
Copyright 2025 Codekeeb

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

enum layers {
    _BASE,
    _LOWER,
    _RAISE,
    _ADJUST
};

#define LOWER MO(_LOWER)
#define RAISE MO(_RAISE)

/* Home row mods (optional) */
// #define HM_A LGUI_T(KC_A)
// #define HM_S LALT_T(KC_S)
// #define HM_D LSFT_T(KC_D)
// #define HM_F LCTL_T(KC_F)
// #define HM_J RCTL_T(KC_J)
// #define HM_K RSFT_T(KC_K)
// #define HM_L LALT_T(KC_L)
// #define HM_SCLN RGUI_T(KC_SCLN)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* Base Layer: QWERTY
     * ,-----------------------------------------------------.                    ,-----------------------------------------------------.
     * |  TAB   |   Q   |   W   |   E   |   R   |   T   |                          |   Y   |   U   |   I   |   O   |   P   |  BSPC  |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * |  LCTL  |   A   |   S   |   D   |   F   |   G   |                          |   H   |   J   |   K   |   L   |   ;   |   '    |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * |  LSFT  |   Z   |   X   |   C   |   V   |   B   |                          |   N   |   M   |   ,   |   .   |   /   |  ESC   |
     * |--------+-------+-------+-------+-------+-------+--------|        |--------+-------+-------+-------+-------+-------+--------|
     *                                    | LGUI  | LOWER | SPC  |        | ENT  | RAISE | LALT  |
     *                                    `-----------------------'        `-----------------------'
     */
    [_BASE] = LAYOUT_split_3x6_3(
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
        KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                         KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_ESC,
                                            KC_LGUI, LOWER,   KC_SPC,       KC_ENT,  RAISE,   KC_LALT
    ),

    /* Lower Layer: Numbers & Navigation
     * ,-----------------------------------------------------.                    ,-----------------------------------------------------.
     * |   `    |   1   |   2   |   3   |   4   |   5   |                          |   6   |   7   |   8   |   9   |   0   |  DEL   |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * |  LCTL  |       |       |       |       |       |                          | LEFT  | DOWN  |  UP   | RIGHT |       |        |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * |  LSFT  |       |       |       |       |       |                          | HOME  | PGDN  | PGUP  |  END  |       |        |
     * |--------+-------+-------+-------+-------+-------+--------|        |--------+-------+-------+-------+-------+-------+--------|
     *                                    | LGUI  |       | SPC  |        | ENT  | ADJUST| LALT  |
     *                                    `-----------------------'        `-----------------------'
     */
    [_LOWER] = LAYOUT_split_3x6_3(
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_DEL,
        KC_LCTL, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, XXXXXXX,
        KC_LSFT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      KC_HOME, KC_PGDN, KC_PGUP, KC_END,  XXXXXXX, XXXXXXX,
                                            KC_LGUI, _______, KC_SPC,       KC_ENT,  MO(_ADJUST), KC_LALT
    ),

    /* Raise Layer: Symbols
     * ,-----------------------------------------------------.                    ,-----------------------------------------------------.
     * |   ~    |   !   |   @   |   #   |   $   |   %   |                          |   ^   |   &   |   *   |   (   |   )   |  DEL   |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * |  LCTL  |       |       |       |       |       |                          |   -   |   =   |   [   |   ]   |   \   |   `    |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * |  LSFT  |       |       |       |       |       |                          |   _   |   +   |   {   |   }   |   |   |   ~    |
     * |--------+-------+-------+-------+-------+-------+--------|        |--------+-------+-------+-------+-------+-------+--------|
     *                                    | LGUI  | ADJUST| SPC  |        | ENT  |       | LALT  |
     *                                    `-----------------------'        `-----------------------'
     */
    [_RAISE] = LAYOUT_split_3x6_3(
        KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                      KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_DEL,
        KC_LCTL, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS, KC_GRV,
        KC_LSFT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      KC_UNDS, KC_PLUS, KC_LCBR, KC_RCBR, KC_PIPE, KC_TILD,
                                            KC_LGUI, MO(_ADJUST), KC_SPC,   KC_ENT,  _______, KC_LALT
    ),

    /* Adjust Layer: RGB & System
     * ,-----------------------------------------------------.                    ,-----------------------------------------------------.
     * | QK_BOOT|       |       |       |       |       |                          |       |       |       |       |       |        |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * | RGB_TOG| RGB_HU| RGB_SA| RGB_VA|       |       |                          |       |       |       |       |       |        |
     * |--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
     * | RGB_MOD| RGB_HD| RGB_SD| RGB_VD|       |       |                          |       |       |       |       |       |        |
     * |--------+-------+-------+-------+-------+-------+--------|        |--------+-------+-------+-------+-------+-------+--------|
     *                                    | LGUI  |       | SPC  |        | ENT  |       | LALT  |
     *                                    `-----------------------'        `-----------------------'
     */
    [_ADJUST] = LAYOUT_split_3x6_3(
        QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        RM_TOGG, RM_HUEU, RM_SATU, RM_VALU, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        RM_NEXT, RM_HUED, RM_SATD, RM_VALD, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                            KC_LGUI, _______, KC_SPC,       KC_ENT,  _______, KC_LALT
    )
};

#ifdef OLED_ENABLE
bool oled_task_user(void) {
    if (!is_keyboard_master()) {
        oled_write_P(PSTR("Corne\n"), false);
        oled_write_P(PSTR("v3 Choc\n"), false);
        oled_write_P(PSTR("-----\n"), false);
        oled_write_P(PSTR("R:"), false);
        oled_write(get_u8_str(get_highest_layer(layer_state), ' '), false);
    } else {
        oled_write_P(PSTR("Corne\n"), false);
        oled_write_P(PSTR("v3 Choc\n"), false);
        oled_write_P(PSTR("-----\n"), false);
        oled_write_P(PSTR("L:"), false);
        oled_write(get_u8_str(get_highest_layer(layer_state), ' '), false);
    }
    return false;
}
#endif
