// Miryoku layout for KillerWhale DUO
// Based on https://github.com/manna-harbour/miryoku
// The 3x5 alpha block on each half is identical to the keyball39 Miryoku
// keymap. The extra KillerWhale keys (number row, outer column, dpad, scroll
// button, side/ADD/TOG switches) carry board-specific extras.

#include QMK_KEYBOARD_H
#include "lib/add_keycodes.h"
#include "lib/common_killerwhale.h"
#include "lib/add_oled.h"
#include "bongo_frames.h"
#include "transactions.h"

enum custom_keycodes {
    SCRL_BTN = SAFE_RANGE, // tap = middle click, hold = scroll mode
    OLED_VW_L,             // cycle the left panel's view  (KW layer, W key)
    OLED_VW_R,             // cycle the right panel's view (KW layer, O key)
    RGB_L_UP,              // left half LED brightness up    (KW layer, 2 key)
    RGB_L_DN,              // left half LED brightness down  (KW layer, 1 key)
    RGB_R_UP,              // right half LED brightness up   (KW layer, 9 key)
    RGB_R_DN,              // right half LED brightness down (KW layer, 0 key)
};

// Layer definitions. Thumb hold layers first, in thumb order left to right
// (ESC SPC TAB | ENT BSPC DEL = 1..6), so the layer digit on the
// non-USB half's OLED reads sensibly. Then the toggled alpha variants (7..9), then the board layers.
enum layers { U_BASE, U_MEDIA, U_NAV, U_MOUSE, U_SYM, U_NUM, U_FUN, U_EXTRA, U_TAP, U_BUTTON, U_KW, U_GAME };

// Home row mod shortcuts
#define HRM_A LGUI_T(KC_A)
#define HRM_S LALT_T(KC_S)
#define HRM_D LCTL_T(KC_D)
#define HRM_F LSFT_T(KC_F)
#define HRM_J RSFT_T(KC_J)
#define HRM_K RCTL_T(KC_K)
#define HRM_L LALT_T(KC_L)
#define HRM_QUOT RGUI_T(KC_QUOT)

// Thumb keys
#define TH_ESC LT(U_MEDIA, KC_ESC)
#define TH_SPC LT(U_NAV, KC_SPC)
#define TH_TAB LT(U_MOUSE, KC_TAB)
#define TH_ENT LT(U_SYM, KC_ENT)
#define TH_BSPC LT(U_NUM, KC_BSPC)
#define TH_DEL LT(U_FUN, KC_DEL)

// Button layer keys
#define BTN_Z LT(U_BUTTON, KC_Z)
#define BTN_SLSH LT(U_BUTTON, KC_SLSH)

// Encoder map helpers (8 encoders: 4 per half)
#define ENC_SCROLL ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD)

#define ENC_VOLUME ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)

#define ENC_PAGETURN ENCODER_CCW_CW(KC_PGDN, KC_PGUP), ENCODER_CCW_CW(KC_PGDN, KC_PGUP), ENCODER_CCW_CW(KC_PGDN, KC_PGUP), ENCODER_CCW_CW(KC_PGDN, KC_PGUP), ENCODER_CCW_CW(KC_PGDN, KC_PGUP), ENCODER_CCW_CW(KC_PGDN, KC_PGUP), ENCODER_CCW_CW(KC_PGDN, KC_PGUP), ENCODER_CCW_CW(KC_PGDN, KC_PGUP)

// clang-format off
/*
 * LAYOUT() argument order per half:
 *   row 1: outer + 5 (ESC 1 2 3 4 5   |  6 7 8 9 0 BSPC)
 *   row 2: outer + 5 (TAB Q W E R T   |  Y U I O P ENT)
 *   row 3: outer + 5 (CMD A S D F G   |  H J K L ' SHIFT)
 *   row 4:         5 (    Z X C V B   |  N M , . /     )
 *   SCROLL
 *   SIDE1 SIDE2                (left: ESC SPC  | right: BSPC DEL; SIDE1 is the lower key on the right)
 *   DPAD up down left right, JOYSW
 *   ADD1 ADD2 TOG              (left: TAB btn1 | right: btn1 ENT)
 *
 * Miryoku thumbs: left SIDE1/SIDE2/ADD1 = ESC SPC TAB, right ADD2/SIDE1/SIDE2 = ENT BSPC DEL.
 * The two ADD keys between them (left ADD2, right ADD1) are left click, and
 * left click + ENT together is right click. The right outer-bottom pinky key keeps a plain DEL.
 */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * Base Layer (QWERTY with home row mods)
     */
    [U_BASE] = LAYOUT(
        KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5,
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T,
        OSM(MOD_LCTL), HRM_A, HRM_S, HRM_D, HRM_F, KC_G,
        BTN_Z, RALT_T(KC_X), KC_C, KC_V, KC_B,
        SCRL_BTN,
        TH_ESC, TH_SPC,
        KC_UP, KC_DOWN, KC_LEFT, KC_RIGHT, L_CHMOD,
        TH_TAB, MS_BTN1, MO(U_EXTRA),

        KC_6, KC_7, KC_8, KC_9, KC_0, KC_BSPC,
        KC_Y, KC_U, KC_I, KC_O, KC_P, KC_ENT,
        KC_H, HRM_J, HRM_K, HRM_L, HRM_QUOT, KC_DEL,
        KC_N, KC_M, KC_COMM, RALT_T(KC_DOT), BTN_SLSH,
        SCRL_BTN,
        TH_BSPC, TH_DEL,
        _______, _______, _______, _______, R_CHMOD,
        MS_BTN1, TH_ENT, MO(U_GAME)
    ),

    /*
     * Media Layer
     */
    [U_MEDIA] = LAYOUT(
        _______, _______, _______, _______, _______, _______,
        _______, QK_BOOT, _______, TO(U_EXTRA), TO(U_BASE), _______,
        _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,
        _______, KC_RALT, TO(U_FUN), TO(U_MEDIA), _______,
        _______,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______,

        QK_USER_15, UG_PREV, UG_HUED, UG_SATD, _______, _______,
        UG_TOGG, UG_NEXT, UG_HUEU, UG_SATU, _______, _______,
        _______, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, KC_MUTE,
        _______, _______, _______, _______, _______,
        _______,
        KC_MPLY, KC_MUTE,
        _______, _______, _______, _______, _______,
        _______, KC_MSTP, _______
    ),

    /*
     * Navigation Layer
     */
    [U_NAV] = LAYOUT(
        _______, _______, _______, _______, _______, _______,
        _______, QK_BOOT, _______, TO(U_EXTRA), TO(U_BASE), _______,
        _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,
        _______, KC_RALT, TO(U_NUM), TO(U_NAV), _______,
        _______,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______,

        _______, _______, _______, _______, _______, _______,
        REDO, PASTE, COPY, CUT, UNDO, _______,
        CW_TOGG, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_DEL,
        KC_INS, KC_HOME, KC_PGDN, KC_PGUP, KC_END,
        _______,
        KC_BSPC, KC_DEL,
        _______, _______, _______, _______, _______,
        _______, KC_ENT, _______
    ),

    /*
     * Mouse Layer (trackball scrolls while held; buttons on J K L and the right thumbs)
     */
    [U_MOUSE] = LAYOUT(
        _______, _______, _______, _______, _______, _______,
        _______, QK_BOOT, _______, TO(U_EXTRA), TO(U_BASE), _______,
        _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,
        _______, KC_RALT, TO(U_SYM), TO(U_MOUSE), _______,
        _______,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______,

        _______, _______, _______, _______, _______, _______,
        REDO, PASTE, COPY, CUT, UNDO, _______,
        _______, MS_BTN1, MS_BTN2, MS_BTN3, _______, MS_BTN3,
        _______, _______, _______, _______, _______,
        _______,
        MS_BTN1, MS_BTN3,
        _______, _______, _______, _______, _______,
        _______, MS_BTN2, _______
    ),

    /*
     * Function Layer
     */
    [U_FUN] = LAYOUT(
        _______, _______, _______, _______, _______, _______,
        _______, KC_F12, KC_F7, KC_F8, KC_F9, KC_PSCR,
        _______, KC_F11, KC_F4, KC_F5, KC_F6, KC_SCRL,
        KC_F10, KC_F1, KC_F2, KC_F3, KC_PAUS,
        _______,
        KC_APP, KC_SPC,
        _______, _______, _______, _______, _______,
        KC_TAB, _______, _______,

        _______, _______, _______, _______, _______, _______,
        _______, TO(U_BASE), TO(U_EXTRA), _______, QK_BOOT, _______,
        _______, KC_RSFT, KC_RCTL, KC_LALT, KC_RGUI, _______,
        _______, TO(U_FUN), TO(U_MEDIA), KC_RALT, _______,
        _______,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______
    ),

    /*
     * Number Layer
     */
    [U_NUM] = LAYOUT(
        _______, _______, _______, _______, _______, _______,
        _______, KC_LBRC, KC_7, KC_8, KC_9, KC_RBRC,
        _______, KC_SCLN, KC_4, KC_5, KC_6, KC_EQL,
        KC_GRV, KC_1, KC_2, KC_3, KC_BSLS,
        _______,
        KC_DOT, KC_0,
        C(KC_PGUP), C(KC_PGDN), _______, _______, _______,
        KC_MINS, _______, _______,

        _______, _______, _______, _______, _______, _______,
        _______, TO(U_BASE), TO(U_EXTRA), _______, QK_BOOT, _______,
        _______, KC_RSFT, KC_RCTL, KC_LALT, KC_RGUI, _______,
        _______, TO(U_NUM), TO(U_NAV), KC_RALT, _______,
        _______,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______
    ),

    /*
     * Symbol Layer
     */
    [U_SYM] = LAYOUT(
        _______, _______, _______, _______, _______, _______,
        _______, KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,
        _______, KC_COLN, KC_DLR, KC_PERC, KC_CIRC, KC_PLUS,
        KC_TILD, KC_EXLM, KC_AT, KC_HASH, KC_PIPE,
        _______,
        KC_LPRN, KC_RPRN,
        _______, _______, _______, _______, _______,
        KC_UNDS, _______, _______,

        _______, _______, _______, _______, _______, _______,
        _______, TO(U_BASE), TO(U_EXTRA), _______, QK_BOOT, _______,
        _______, KC_RSFT, KC_RCTL, KC_LALT, KC_RGUI, _______,
        _______, TO(U_SYM), TO(U_MOUSE), KC_RALT, _______,
        _______,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______
    ),

    /*
     * Extra Layer (clean QWERTY, no home row mods; left toggle switch)
     */
    [U_EXTRA] = LAYOUT(
        TO(U_BASE), KC_1, KC_2, KC_3, KC_4, KC_5,
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T,
        KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G,
        KC_Z, KC_X, KC_C, KC_V, KC_B,
        _______,
        KC_DEL, KC_SPC,
        _______, _______, _______, _______, _______,
        _______, _______, _______,

        KC_6, KC_7, KC_8, KC_9, KC_0, KC_BSPC,
        KC_Y, KC_U, KC_I, KC_O, KC_P, KC_ENT,
        KC_H, KC_J, KC_K, KC_L, KC_QUOT, KC_RSFT,
        KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH,
        _______,
        KC_SPC, KC_DEL,
        _______, _______, _______, _______, _______,
        _______, _______, _______
    ),

    /*
     * Tap Layer (no home row mods; plain thumbs, mods on the outer column)
     * Enter with TAB+ENT combo, exit with LGUI+RGUI (the two top outer keys).
     */
    [U_TAP] = LAYOUT(
        KC_LGUI, KC_1, KC_2, KC_3, KC_4, KC_5,
        KC_LALT, KC_Q, KC_W, KC_E, KC_R, KC_T,
        KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G,
        KC_Z, KC_X, KC_C, KC_V, KC_B,
        _______,
        KC_ESC, KC_SPC,
        _______, _______, _______, _______, _______,
        KC_TAB, _______, _______,

        KC_6, KC_7, KC_8, KC_9, KC_0, KC_RGUI,
        KC_Y, KC_U, KC_I, KC_O, KC_P, KC_RSFT,
        KC_H, KC_J, KC_K, KC_L, KC_QUOT, KC_DEL,
        KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH,
        _______,
        KC_BSPC, KC_DEL,
        _______, _______, _______, _______, _______,
        _______, KC_ENT, _______
    ),

    /*
     * Button Layer (clipboard + mouse buttons)
     */
    [U_BUTTON] = LAYOUT(
        _______, _______, _______, _______, _______, _______,
        _______, UNDO, CUT, COPY, PASTE, REDO,
        _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,
        UNDO, CUT, COPY, PASTE, REDO,
        _______,
        MS_BTN3, MS_BTN1,
        _______, _______, _______, _______, _______,
        MS_BTN2, _______, _______,

        _______, _______, _______, _______, _______, _______,
        REDO, PASTE, COPY, CUT, UNDO, _______,
        _______, KC_RSFT, KC_RCTL, KC_LALT, KC_RGUI, MS_BTN3,
        REDO, PASTE, COPY, CUT, UNDO,
        _______,
        MS_BTN1, MS_BTN3,
        _______, _______, _______, _______, _______,
        _______, MS_BTN2, _______
    ),

    /*
     * KillerWhale Layer (trackball / dpad / encoder settings)
     * ESC returns to BASE. 5 / 6 cycle the left / right ball mode,
     * W / O cycle the left / right panel's view, 1 / 2 and 0 / 9 set the
     * left / right half's LED brightness.
     */
    [U_KW] = LAYOUT(
        TO(U_BASE), RGB_L_DN, RGB_L_UP, QK_USER_14, _______, L_CHMOD,
        _______, _______, OLED_VW_L, _______, L_SPD_I, _______,
        AUTO_MOUSE, _______, _______, L_ANG_D, L_INV, L_ANG_I,
        _______, _______, _______, L_SPD_D, _______,
        INV_SCRL,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, INV_SCRL, _______,

        R_CHMOD, _______, QK_USER_14, RGB_R_UP, RGB_R_DN, _______,
        _______, R_SPD_I, _______, OLED_VW_R, _______, _______,
        R_ANG_D, R_INV, R_ANG_I, _______, _______, AUTO_MOUSE,
        _______, R_SPD_D, _______, _______, _______,
        INV_SCRL,
        _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______
    ),

    /*
     * Game Layer (left-hand WASD; right hand on a separate mouse)
     * Held on by the right toggle switch (MO on the BASE layer).
     * Row1: 1-5 weapons | Row2: W move | Row3: A S D move | Shift under X
     * Ctrl on the outer bottom key | left thumbs = Alt / Space | right thumbs as on Base
     */
    [U_GAME] = LAYOUT(
        KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5,
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T,
        KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G,
        KC_Z, KC_X, KC_C, KC_V, KC_B,
        KC_LSFT,
        KC_LALT, KC_SPC,
        KC_UP, KC_DOWN, KC_LEFT, KC_RIGHT, _______,
        MS_BTN2, MS_BTN1, _______,

        KC_6, KC_7, KC_8, KC_9, KC_0, KC_BSPC,
        KC_Y, KC_U, KC_I, KC_O, KC_P, KC_ENT,
        KC_H, KC_J, KC_K, KC_L, KC_QUOT, KC_RSFT,
        KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH,
        _______,
        _______, _______,
        _______, _______, _______, _______, _______,
        MS_BTN1, MS_BTN2, _______
    ),
};
// clang-format on

// Encoder map: scroll by default; volume on MEDIA; page-turn on NAV.
// All 8 encoders mapped so the two installed ADD-unit wheels work
// regardless of which rotary index they sit on.
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [U_BASE] = {ENC_SCROLL}, [U_EXTRA] = {ENC_SCROLL}, [U_TAP] = {ENC_SCROLL}, [U_BUTTON] = {ENC_SCROLL}, [U_NAV] = {ENC_PAGETURN}, [U_MOUSE] = {ENC_SCROLL}, [U_MEDIA] = {ENC_VOLUME}, [U_NUM] = {ENC_SCROLL}, [U_SYM] = {ENC_SCROLL}, [U_FUN] = {ENC_SCROLL}, [U_KW] = {ENC_SCROLL}, [U_GAME] = {ENC_SCROLL},
};

// Combos for layer toggles, layer escape and right click
const uint16_t PROGMEM kw_combo[]   = {TH_ESC, TH_SPC, COMBO_END};
const uint16_t PROGMEM tap_combo[]  = {TH_TAB, TH_ENT, COMBO_END};
const uint16_t PROGMEM esc_combo[]  = {KC_C, KC_COMM, COMBO_END};
const uint16_t PROGMEM rclk_combo[] = {MS_BTN1, TH_ENT, COMBO_END};
combo_t                key_combos[] = {
    COMBO(kw_combo, TO(U_KW)),     // ESC + SPC = toggle to KillerWhale layer
    COMBO(tap_combo, TO(U_TAP)),   // TAB + ENT = toggle to Tap layer
    COMBO(esc_combo, TO(U_BASE)),  // C + , = escape to BASE from any sticky layer
    COMBO(rclk_combo, MS_BTN2),    // left click + ENT = right click
};

// Key overrides: Shift+Backspace = Delete
const key_override_t  shift_backspace_delete = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
const key_override_t *key_overrides[]        = {&shift_backspace_delete, NULL};

// Board-level joystick detection global. The GP27/GP28 pins can false-positive
// when no joystick is installed, which makes the non-USB half's OLED show "Please attach
// USB cable this side." Force it off for this trackball-only keymap.
extern uint8_t joystick_attached;

// Each panel's view, cycled with the W and O keys on the KW layer and kept in
// user EEPROM. Keyed by handedness, not by which half has USB.
enum oled_view { VIEW_DIGIT, VIEW_NAME, VIEW_BONGO, VIEW_WPM, VIEW_STATS, VIEW_COUNT };
#define VIEW_DEFAULT_LEFT VIEW_STATS
#define VIEW_DEFAULT_RIGHT VIEW_DIGIT

#define USER_CONFIG_MAGIC 0x7
typedef union {
    uint32_t raw;
    struct {
        uint8_t magic : 4;
        uint8_t view_left : 3;
        uint8_t view_right : 3;
        uint8_t val_left : 8;  // LED brightness, per half
        uint8_t val_right : 8;
    };
} user_config_t;
static user_config_t user_config;

// [0] is the left panel, [1] the right one. Held in RAM on both halves: set
// from EEPROM on the USB half, set by the sync handler on the other.
static uint8_t oled_views[2];

// LED brightness per half. The half without the USB cable is fed through the
// link cable and runs visibly dimmer from the voltage drop, so the two want
// different values. Brightness is one global setting in QMK, but with
// retain-value lighting each half renders the layer colours at its own stored
// value, so each can simply hold its own. [0] is the left half, [1] the right.
#define RGB_VAL_STEP 10
static uint8_t rgb_val[2];

// Keep the trackball from yanking the keymap into the mouse layer while typing,
// and let the board lib drive the OLEDs: USB half = stats, other half = layer digit.
void pointing_device_init_user(void) {
    set_auto_mouse_enable(false);
    kw_config.oled_mode = false;
    joystick_attached = NO_JOYSTICK;
}

bool is_mouse_record_user(uint16_t keycode, keyrecord_t *record) {
    return keycode == SCRL_BTN;
}

static bool scrl_btn_held = false;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t scrl_btn_timer;
    if (keycode >= RGB_L_UP && keycode <= RGB_R_DN) {
        if (record->event.pressed) {
            uint8_t i  = (keycode == RGB_L_UP || keycode == RGB_L_DN) ? 0 : 1;
            bool    up = (keycode == RGB_L_UP || keycode == RGB_R_UP);
            int16_t v  = rgb_val[i] + (up ? RGB_VAL_STEP : -RGB_VAL_STEP);
            if (v > RGBLIGHT_LIMIT_VAL) {
                v = RGBLIGHT_LIMIT_VAL;
            }
            if (v < RGB_VAL_STEP) {
                v = RGB_VAL_STEP; // keep it non-zero, which means "unset"
            }
            rgb_val[i]             = v;
            user_config.val_left   = rgb_val[0];
            user_config.val_right  = rgb_val[1];
            eeconfig_update_user(user_config.raw);
        }
        return false;
    }
    if (keycode == OLED_VW_L || keycode == OLED_VW_R) {
        if (record->event.pressed) {
            uint8_t i              = (keycode == OLED_VW_L) ? 0 : 1;
            oled_views[i]          = (oled_views[i] + 1) % VIEW_COUNT;
            user_config.view_left  = oled_views[0];
            user_config.view_right = oled_views[1];
            eeconfig_update_user(user_config.raw);
        }
        return false;
    }
    if (keycode == SCRL_BTN) {
        if (record->event.pressed) {
            scrl_btn_timer = timer_read();
            scrl_btn_held = true;
            is_scroll_mode(true);
            oled_tempch(true, MOD_SCRL);
        } else {
            scrl_btn_held = false;
            is_scroll_mode(get_highest_layer(layer_state) == U_MOUSE);
            if (timer_elapsed(scrl_btn_timer) < TAPPING_TERM) {
                tap_code(MS_BTN3);
            }
            oled_tempch(false, MOD_SCRL);
        }
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// OLED. Each panel has its own view and they are chosen independently, so any
// combination is possible. The choice survives moving the USB cable, because
// it is keyed by handedness. Keys are only processed on the USB half, so both
// values are pushed to the other half over the split transport.
//
// Upright portrait artwork is rotated for the right half inside the board lib;
// sideways content needs no transform on either half.
// ---------------------------------------------------------------------------
static const char *const layer_names[] = {
    [U_BASE] = "Base", [U_MEDIA] = "Media", [U_NAV] = "Navigation", [U_MOUSE] = "Mouse", [U_FUN] = "Function", [U_NUM] = "Number", [U_SYM] = "Symbol", [U_EXTRA] = "Extra", [U_TAP] = "Tap", [U_BUTTON] = "Button", [U_KW] = "Settings", [U_GAME] = "Game",
};

typedef struct {
    uint8_t view[2];
    uint8_t val[2];
} oled_view_sync_t;

void oled_view_sync_handler(uint8_t in_len, const void *in_data, uint8_t out_len, void *out_data) {
    const oled_view_sync_t *in = (const oled_view_sync_t *)in_data;
    oled_views[0]              = in->view[0] < VIEW_COUNT ? in->view[0] : VIEW_DEFAULT_LEFT;
    oled_views[1]              = in->view[1] < VIEW_COUNT ? in->view[1] : VIEW_DEFAULT_RIGHT;
    rgb_val[0]                 = in->val[0];
    rgb_val[1]                 = in->val[1];
}

// Hold this half to its own brightness. The USB half keeps pushing its value
// over the split link, so the other half just puts its own back; comparing
// first means this settles after one repaint instead of running every tick.
static void apply_rgb_val(void) {
    uint8_t want = rgb_val[is_keyboard_left() ? 0 : 1];
    if (want == 0 || rgblight_get_val() == want) {
        return;
    }
    rgblight_sethsv_noeeprom(rgblight_get_hue(), rgblight_get_sat(), want);
}

void eeconfig_init_user(void) {
    user_config.raw        = 0;
    user_config.magic      = USER_CONFIG_MAGIC;
    user_config.view_left  = VIEW_DEFAULT_LEFT;
    user_config.view_right = VIEW_DEFAULT_RIGHT;
    eeconfig_update_user(user_config.raw);
}

void keyboard_post_init_user(void) {
    user_config.raw = eeconfig_read_user();
    if (user_config.magic != USER_CONFIG_MAGIC || user_config.view_left >= VIEW_COUNT || user_config.view_right >= VIEW_COUNT) {
        eeconfig_init_user(); // stale layout from an older build, or never set
    }
    oled_views[0] = user_config.view_left;
    oled_views[1] = user_config.view_right;
    rgb_val[0]    = user_config.val_left;
    rgb_val[1]    = user_config.val_right;
    if (rgb_val[0] == 0 && rgb_val[1] == 0) {
        rgb_val[0] = rgb_val[1] = rgblight_get_val(); // seed from whatever is set now
    }
    transaction_register_rpc(USER_SYNC_OLED_VIEWS, oled_view_sync_handler);
}

// Key presses from both halves (seen through SPLIT_TRANSPORT_MIRROR) drive the
// bongo cat, so it animates on whichever panel is showing it.
static uint8_t bongo_taps;

static void count_taps(void) {
    static matrix_row_t prev[MATRIX_ROWS];
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        matrix_row_t row = matrix_get_row(r);
        if (row & ~prev[r]) {
            bongo_taps++;
        }
        prev[r] = row;
    }
}

static void render_bongo(void) {
    static uint8_t  seen      = 0;
    static uint16_t tap_timer = 0;
    static bool     paw_down  = false;
    static bool     left_paw  = false;
    if (bongo_taps != seen) {
        seen      = bongo_taps;
        paw_down  = true;
        left_paw  = !left_paw;
        tap_timer = timer_read();
    }
    if (paw_down && timer_elapsed(tap_timer) > 150) {
        paw_down = false;
    }
    oled_write_frame(paw_down ? (left_paw ? bongo_left : bongo_right) : bongo_idle);
}

// WPM history, one sample per 250 ms, newest last. SPLIT_WPM_ENABLE keeps the
// value current on both halves.
#define WPM_SAMPLES 64
#define WPM_MAX 120
static uint8_t wpm_hist[WPM_SAMPLES];

static void sample_wpm(void) {
    static uint16_t wpm_timer = 0;
    if (timer_elapsed(wpm_timer) < 250) {
        return;
    }
    wpm_timer   = timer_read();
    uint8_t wpm = get_current_wpm();
    memmove(wpm_hist, wpm_hist + 1, WPM_SAMPLES - 1);
    wpm_hist[WPM_SAMPLES - 1] = wpm > WPM_MAX ? WPM_MAX : wpm;
}

// Text line 0: layer name and current WPM. Pages 1..3: bar graph, 2px per
// sample, newest at the end.
static void render_wpm_view(uint8_t layer) {
    char buf[22];
    snprintf(buf, sizeof(buf), "%-10s WPM %3u", layer_names[layer], (unsigned)get_current_wpm());
    oled_set_cursor(0, 0);
    oled_write(buf, false);
    oled_advance_page(true);

    char graph[3 * OLED_DISPLAY_WIDTH] = {0};
    for (uint8_t i = 0; i < WPM_SAMPLES; i++) {
        uint8_t h = wpm_hist[i] * 24 / WPM_MAX;
        for (uint8_t y = 24 - h; y < 24; y++) {
            graph[(y / 8) * OLED_DISPLAY_WIDTH + i * 2] |= 1 << (y % 8);
            graph[(y / 8) * OLED_DISPLAY_WIDTH + i * 2 + 1] |= 1 << (y % 8);
        }
    }
    oled_set_cursor(0, 1);
    oled_write_raw(graph, sizeof(graph));
}

// Big digit for layers 0-9, the stacked label for Settings, and the cat on
// Game, which is where it used to turn up on its own.
static void render_layer_view(uint8_t layer) {
    if (layer == U_GAME) {
        render_bongo();
    } else if (layer == U_KW) {
        oled_write_layer_label("KW");
    } else {
        oled_write_layer_digit(layer);
    }
}

bool oled_task_user(void) {
    // Frames are written by changed bytes only, so a write corrupted on the
    // wire leaves the panel wrong forever: the firmware thinks it already
    // matches. Blank the buffer occasionally to force every byte to be re-sent,
    // which makes that corruption clear itself.
    static uint16_t refresh_timer = 0;
    if (timer_elapsed(refresh_timer) > 10000) {
        refresh_timer = timer_read();
        oled_clear();
    }

    uint8_t layer = get_highest_layer(layer_state);
    switch (oled_views[is_keyboard_left() ? 0 : 1]) {
        case VIEW_NAME:
            oled_write_scaled_line(layer_names[layer], 2);
            return false;
        case VIEW_BONGO:
            render_bongo();
            return false;
        case VIEW_WPM:
            render_wpm_view(layer);
            return false;
        case VIEW_STATS:
            if (is_keyboard_master()) {
                return true; // the board lib draws the vendor stats screen
            }
            break; // those values are only live on the USB half, so fall back
        default:
            break;
    }
    render_layer_view(layer);
    return false;
}

// Flush RGB immediately when the layer state changes so layer colors do not
// wait for the next animation tick.
// The sensor's CPI is written at start-up and when a speed key is pressed, and
// never again, so anything that re-initialises the sensor leaves the pointer
// fast until the next key press. Put it back when it drifts. Only this half
// needs watching: the other one is held to the synced value by QMK on every
// pointing cycle.
static void hold_cpi(void) {
    static uint16_t last = 0;
    if (!is_keyboard_master() || timer_elapsed(last) < 1000) {
        return;
    }
    last          = timer_read();
    uint8_t  spd  = is_keyboard_left() ? kw_config.spd_l : kw_config.spd_r;
    uint16_t want = KW_CPI(spd);
    if (pointing_device_get_cpi() != want) {
        pointing_device_set_cpi_on_side(is_keyboard_left(), want);
    }
}

void housekeeping_task_user(void) {
    hold_cpi();
    count_taps();
    sample_wpm();
    apply_rgb_val();
    if (is_keyboard_master()) {
        // Push both panels' settings to the other half. Only on change, plus
        // a slow heartbeat so a half that rebooted picks them up again: the
        // split link is a single wire already carrying the matrix, both
        // trackballs and the lighting, and a message every half second was
        // needless load on it.
        static oled_view_sync_t last       = {{0xFF, 0xFF}, {0xFF, 0xFF}};
        static uint16_t         sync_timer = 0;
        oled_view_sync_t        out        = {{oled_views[0], oled_views[1]}, {rgb_val[0], rgb_val[1]}};
        if (memcmp(&out, &last, sizeof(out)) != 0 || timer_elapsed(sync_timer) > 5000) {
            sync_timer = timer_read();
            if (transaction_rpc_send(USER_SYNC_OLED_VIEWS, sizeof(out), &out)) {
                last = out;
            }
        }
    }
    static layer_state_t last_layer_state = 0;
    if (layer_state != last_layer_state) {
        last_layer_state = layer_state;
        // Keyball-style: holding the mouse layer switches the trackball to scroll mode.
        is_scroll_mode(scrl_btn_held || get_highest_layer(layer_state) == U_MOUSE);
        uint8_t mode     = rgblight_get_mode();
        if (mode == 0) {
            return;
        }
        if (kw_config.rgb_layers && (layer_state & 0x03FE)) {
            rgblight_set();
        } else if (mode == RGBLIGHT_MODE_STATIC_LIGHT) {
            rgblight_sethsv_noeeprom(rgblight_get_hue(), rgblight_get_sat(), rgblight_get_val());
        } else {
#ifdef RGBLIGHT_USE_TIMER
            animation_status.last_timer = sync_timer_read();
#endif
        }
    }
}
