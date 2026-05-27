#include "debounce.h"
#include <string.h>

static uint8_t debounce_counters[PICO_NUM_ROWS * PICO_NUM_COLS];
static bool current_debounced_state[PICO_NUM_ROWS * PICO_NUM_COLS];

// Helper to check a specific bit from the packed state buffer
static bool get_bit(const uint8_t* buffer, uint8_t row, uint8_t col) {
    if (row == 0) {
        if (col < 8) return (buffer[0] >> col) & 1;
        else return (buffer[1] >> (col - 8)) & 1;
    } else if (row == 1) {
        if (col < 4) return (buffer[1] >> (col + 4)) & 1;
        else return (buffer[2] >> (col - 4)) & 1;
    } else if (row == 2) {
        if (col < 8) return (buffer[3] >> col) & 1;
        else return (buffer[4] >> (col - 8)) & 1;
    } else if (row == 3) {
        if (col < 4) return (buffer[4] >> (col + 4)) & 1;
        else return (buffer[5] >> (col - 4)) & 1;
    }
    return false;
}

// Helper to set a specific bit in the packed state buffer
static void set_bit(uint8_t* buffer, uint8_t row, uint8_t col, bool value) {
    uint8_t byte_idx = 0;
    uint8_t bit_idx = 0;
    if (row == 0) {
        if (col < 8) { byte_idx = 0; bit_idx = col; }
        else { byte_idx = 1; bit_idx = col - 8; }
    } else if (row == 1) {
        if (col < 4) { byte_idx = 1; bit_idx = col + 4; }
        else { byte_idx = 2; bit_idx = col - 4; }
    } else if (row == 2) {
        if (col < 8) { byte_idx = 3; bit_idx = col; }
        else { byte_idx = 4; bit_idx = col - 8; }
    } else if (row == 3) {
        if (col < 4) { byte_idx = 4; bit_idx = col + 4; }
        else { byte_idx = 5; bit_idx = col - 4; }
    }
    
    if (value) {
        buffer[byte_idx] |= (1 << bit_idx);
    } else {
        buffer[byte_idx] &= ~(1 << bit_idx);
    }
}

void debounce_init(void) {
    memset(debounce_counters, 0, sizeof(debounce_counters));
    memset(current_debounced_state, 0, sizeof(current_debounced_state));
}

void debounce_filter(const uint8_t* raw_buffer, uint8_t* debounced_buffer) {
    memset(debounced_buffer, 0, PICO_BUFFER_SIZE);
    
    for (uint8_t row = 0; row < PICO_NUM_ROWS; row++) {
        for (uint8_t col = 0; col < PICO_NUM_COLS; col++) {
            uint8_t idx = row * PICO_NUM_COLS + col;
            bool raw_val = get_bit(raw_buffer, row, col);
            
            if (raw_val) {
                if (debounce_counters[idx] < DEBOUNCE_LIMIT) {
                    debounce_counters[idx]++;
                }
            } else {
                if (debounce_counters[idx] > 0) {
                    debounce_counters[idx]--;
                }
            }
            
            if (debounce_counters[idx] == DEBOUNCE_LIMIT) {
                current_debounced_state[idx] = true;
            } else if (debounce_counters[idx] == 0) {
                current_debounced_state[idx] = false;
            }
            
            set_bit(debounced_buffer, row, col, current_debounced_state[idx]);
        }
    }
}
