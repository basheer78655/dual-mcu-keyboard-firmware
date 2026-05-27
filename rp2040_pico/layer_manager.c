#include "layer_manager.h"
#include <string.h>

// Standard USB HID Scancodes (subset)
#define KC_A          0x04
#define KC_B          0x05
#define KC_C          0x06
#define KC_D          0x07
#define KC_E          0x08
#define KC_F          0x09
#define KC_G          0x0A
#define KC_H          0x0B
#define KC_I          0x0C
#define KC_J          0x0D
#define KC_K          0x0E
#define KC_L          0x0F
#define KC_M          0x10
#define KC_N          0x11
#define KC_O          0x12
#define KC_P          0x13
#define KC_Q          0x14
#define KC_R          0x15
#define KC_S          0x16
#define KC_T          0x17
#define KC_U          0x18
#define KC_V          0x19
#define KC_W          0x1A
#define KC_X          0x1B
#define KC_Y          0x1C
#define KC_Z          0x1D
#define KC_1          0x1E
#define KC_2          0x1F
#define KC_3          0x20
#define KC_4          0x21
#define KC_5          0x22
#define KC_6          0x23
#define KC_7          0x24
#define KC_8          0x25
#define KC_9          0x26
#define KC_0          0x27
#define KC_ENTER      0x28
#define KC_ESC        0x29
#define KC_BSPACE     0x2A
#define KC_TAB        0x2B
#define KC_SPACE      0x2C
#define KC_MINUS      0x2D
#define KC_EQUAL      0x2E
#define KC_LBRACKET   0x2F
#define KC_RBRACKET   0x30
#define KC_BSLASH     0x31
#define KC_SEMICOLON  0x33
#define KC_QUOTE      0x34
#define KC_GRAVE      0x35
#define KC_COMMA      0x36
#define KC_DOT        0x37
#define KC_SLASH      0x38
#define KC_CAPSLOCK   0x39
#define KC_F1         0x3A
#define KC_F2         0x3B
#define KC_F3         0x3C
#define KC_F4         0x3D
#define KC_F5         0x3E
#define KC_F6         0x3F
#define KC_F7         0x40
#define KC_F8         0x41
#define KC_F9         0x42
#define KC_F10        0x43
#define KC_F11        0x44
#define KC_F12        0x45
#define KC_RIGHT      0x4F
#define KC_LEFT       0x50
#define KC_DOWN       0x51
#define KC_UP         0x52
#define KC_LCTRL      0xE0
#define KC_LSHIFT     0xE1
#define KC_LALT       0xE2
#define KC_LGUI       0xE3
#define KC_RCTRL      0xE4
#define KC_RSHIFT     0xE5

// 3D array representing: Layout [Layer] [Row] [Col]
static const uint8_t KEYMAPS[3][LAYOUT_ROWS][LAYOUT_COLS] = {
    // 1. BASE LAYER (QWERTY layout)
    [LAYER_BASE] = {
        // Left hand (cols 0-11)                                                     // Right hand (cols 12-23)
        {KC_ESC, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_TAB, KC_LBRACKET, KC_RBRACKET, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_MINUS, KC_EQUAL, KC_BSLASH, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_BSPACE},
        
        {KC_LCTRL, KC_A, KC_S, KC_D, KC_F, KC_G, KC_CAPSLOCK, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_SEMICOLON, KC_QUOTE, KC_H, KC_J, KC_K, KC_L, KC_ENTER, KC_RCTRL},
        
        {KC_LSHIFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_COMMA, KC_DOT, KC_N, KC_M, KC_SLASH, KC_RSHIFT, KC_UP, KC_NO},
        
        {KC_LALT, KC_LGUI, KC_NO, KC_LWR, KC_SPACE, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_SPACE, KC_RSE, KC_LEFT, KC_DOWN, KC_RIGHT}
    },
    
    // 2. LOWER LAYER (Numbers and symbols)
    [LAYER_LOWER] = {
        // Left hand                                                                 // Right hand
        {KC_GRAVE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_6, KC_7, KC_8, KC_9, KC_0, KC_TRNS},
         
        {KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_MINUS, KC_EQUAL, KC_LBRACKET, KC_RBRACKET, KC_TRNS},
         
        {KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO},
         
        {KC_TRNS, KC_TRNS, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}
    },
    
    // 3. RAISE LAYER (Function keys and movement)
    [LAYER_RAISE] = {
        // Left hand                                                                 // Right hand
        {KC_TRNS, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_TRNS},
         
        {KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, KC_F11, KC_TRNS},
         
        {KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_F12, KC_NO},
         
        {KC_TRNS, KC_TRNS, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
         KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}
    }
};

static bool is_key_pressed(const uint8_t* left_hand, const uint8_t* right_hand, uint8_t row, uint8_t col) {
    if (col < 12) {
        // Left hand matrix (mapped from Pro Mini buffer)
        uint8_t c = col;
        if (row == 0) {
            if (c < 8) return (left_hand[0] >> c) & 1;
            else return (left_hand[1] >> (c - 8)) & 1;
        } else if (row == 1) {
            if (c < 4) return (left_hand[1] >> (c + 4)) & 1;
            else return (left_hand[2] >> (c - 4)) & 1;
        } else if (row == 2) {
            if (c < 8) return (left_hand[3] >> c) & 1;
            else return (left_hand[4] >> (c - 8)) & 1;
        } else if (row == 3) {
            if (c < 4) return (left_hand[4] >> (c + 4)) & 1;
            else return (left_hand[5] >> (c - 4)) & 1;
        }
    } else {
        // Right hand matrix (mapped from Pico buffer)
        uint8_t c = col - 12;
        if (row == 0) {
            if (c < 8) return (right_hand[0] >> c) & 1;
            else return (right_hand[1] >> (c - 8)) & 1;
        } else if (row == 1) {
            if (c < 4) return (right_hand[1] >> (c + 4)) & 1;
            else return (right_hand[2] >> (c - 4)) & 1;
        } else if (row == 2) {
            if (c < 8) return (right_hand[3] >> c) & 1;
            else return (right_hand[4] >> (c - 8)) & 1;
        } else if (row == 3) {
            if (c < 4) return (right_hand[4] >> (c + 4)) & 1;
            else return (right_hand[5] >> (c - 4)) & 1;
        }
    }
    return false;
}

void layer_manager_process(const uint8_t* left_hand, const uint8_t* right_hand, uint8_t* scancodes_out, uint8_t* count_out) {
    uint8_t active_layer = LAYER_BASE;
    *count_out = 0;
    
    // 1. Identify if layer modifier keys are pressed
    // In our BASE keymap:
    // - Left-hand Row 3, Col 3 is KC_LWR (Lower layer activator)
    // - Right-hand Row 3, Col 20 is KC_RSE (Raise layer activator) (Col 20 means Col 8 on right hand, 20 = 12 + 8)
    bool lower_pressed = is_key_pressed(left_hand, right_hand, 3, 3);
    bool raise_pressed = is_key_pressed(left_hand, right_hand, 3, 20);
    
    if (lower_pressed) {
        active_layer = LAYER_LOWER;
    } else if (raise_pressed) {
        active_layer = LAYER_RAISE;
    }
    
    // 2. Map active keys to scancodes
    for (uint8_t row = 0; row < LAYOUT_ROWS; row++) {
        for (uint8_t col = 0; col < LAYOUT_COLS; col++) {
            if (is_key_pressed(left_hand, right_hand, row, col)) {
                uint8_t code = KEYMAPS[active_layer][row][col];
                
                // If code is transparent, fall back to base layer
                if (code == KC_TRNS) {
                    code = KEYMAPS[LAYER_BASE][row][col];
                }
                
                // If it's a valid keycode and not a layer activator/no-op, report it
                if (code != KC_NO && code != KC_LWR && code != KC_RSE && code != KC_TRNS) {
                    // Maximum of 6 active keys in basic USB keyboard report (6KRO)
                    if (*count_out < 6) {
                        scancodes_out[*count_out] = code;
                        (*count_out)++;
                    }
                }
            }
        }
    }
}
