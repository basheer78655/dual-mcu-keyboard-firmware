#ifndef LAYER_MANAGER_H
#define LAYER_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

#define LAYOUT_ROWS 4
#define LAYOUT_COLS 24  // Split keyboard: Left = 12 cols, Right = 12 cols
#define TOTAL_KEYS (LAYOUT_ROWS * LAYOUT_COLS)

// Layer Definitions
#define LAYER_BASE  0
#define LAYER_LOWER 1
#define LAYER_RAISE 2

// Special firmware custom scancodes
#define KC_NO    0x00
#define KC_TRNS  0x01 // Transparent (fall back to lower layer)
#define KC_LWR   0x02 // Momentary Layer 1 (Lower)
#define KC_RSE   0x03 // Momentary Layer 2 (Raise)

/**
 * @brief Processes the key state buffers of both hands, resolves active layers, and outputs USB scancodes.
 * @param left_hand 6-byte buffer from Pro Mini (Left half)
 * @param right_hand 6-byte buffer from Pico (Right half)
 * @param scancodes_out Buffer to store active HID scancodes (max 6 keys)
 * @param count_out Pointer to store count of active scancodes
 */
void layer_manager_process(const uint8_t* left_hand, const uint8_t* right_hand, uint8_t* scancodes_out, uint8_t* count_out);

#endif // LAYER_MANAGER_H
