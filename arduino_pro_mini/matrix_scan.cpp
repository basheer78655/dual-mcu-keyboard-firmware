#include "matrix_scan.h"

// Rows: A0-A3 (corresponds to digital pins 14-17 on Pro Mini)
const uint8_t ROW_PINS[NUM_ROWS] = {A0, A1, A2, A3};

// Columns: D2-D13
const uint8_t COL_PINS[NUM_COLS] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};

void matrix_init(void) {
    // Initialize columns as INPUT_PULLUP
    for (uint8_t col = 0; col < NUM_COLS; col++) {
        pinMode(COL_PINS[col], INPUT_PULLUP);
    }
    
    // Initialize rows as INPUT (high impedance / disabled)
    // We will set them to OUTPUT and LOW only when active scanning.
    for (uint8_t row = 0; row < NUM_ROWS; row++) {
        pinMode(ROW_PINS[row], INPUT);
    }
}

void matrix_scan(uint8_t* state_buffer) {
    for (uint8_t row = 0; row < NUM_ROWS; row++) {
        // Set active row as output and drive it LOW
        pinMode(ROW_PINS[row], OUTPUT);
        digitalWrite(ROW_PINS[row], LOW);
        
        // Brief settling delay (diode and parasitic capacitance charging)
        delayMicroseconds(30);
        
        uint16_t row_state = 0;
        for (uint8_t col = 0; col < NUM_COLS; col++) {
            // Active-low logic: switch closed (key pressed) pulls col LOW (reads 0)
            // We invert it so 1 = pressed, 0 = idle.
            if (digitalRead(COL_PINS[col]) == LOW) {
                row_state |= (1 << col);
            }
        }
        
        // Write the lower 8 bits and upper bits of row_state.
        // Wait, NUM_COLS = 12, which requires 12 bits. That means a single byte is not enough!
        // Ah, the state buffer should have enough bytes. 
        // If state_buffer represents rows, and each row has 12 columns, we can either use:
        // - 2 bytes per row (so 8 bytes total for 4 rows)
        // - Or pack it tightly (12 bits * 4 rows = 48 bits = 6 bytes)
        // Packing it tightly is excellent because it matches the 6-byte I2C buffer!
        // Let's pack 12 bits per row:
        // Row 0: 12 bits -> buffer[0] (lower 8), buffer[1] (upper 4)
        // Row 1: 12 bits -> buffer[1] (shift upper 4), buffer[2] (lower 8)
        // Wait, a simpler mapping is:
        // Byte 0: Row 0 (cols 0-7)
        // Byte 1: Row 0 (cols 8-11) + Row 1 (cols 0-3)
        // Byte 2: Row 1 (cols 4-11)
        // Byte 3: Row 2 (cols 0-7)
        // Byte 4: Row 2 (cols 8-11) + Row 3 (cols 0-3)
        // Byte 5: Row 3 (cols 4-11)
        // This packs 4 rows x 12 cols = 48 bits into exactly 6 bytes.
        // Let's implement this packing in the scanning or in a helper function.
        // Let's use a 6-byte buffer and pack it row-by-row:
        // Let's write the row_state to a helper.
        // Let's define the packing logic directly.
        // Let's declare state_buffer as a 6-byte array.
        
        // Disable row (set back to INPUT/high-impedance)
        digitalWrite(ROW_PINS[row], HIGH);
        pinMode(ROW_PINS[row], INPUT);
        
        // Let's write row_state to the buffer:
        if (row == 0) {
            // Row 0: bits 0-11
            state_buffer[0] = row_state & 0xFF;        // cols 0-7
            state_buffer[1] = (row_state >> 8) & 0x0F;  // cols 8-11 in lower nibble of byte 1
        } else if (row == 1) {
            // Row 1: bits 0-11
            state_buffer[1] |= (row_state & 0x0F) << 4; // cols 0-3 in upper nibble of byte 1
            state_buffer[2] = (row_state >> 4) & 0xFF;  // cols 4-11 in byte 2
        } else if (row == 2) {
            // Row 2: bits 0-11
            state_buffer[3] = row_state & 0xFF;        // cols 0-7
            state_buffer[4] = (row_state >> 8) & 0x0F;  // cols 8-11 in lower nibble of byte 4
        } else if (row == 3) {
            // Row 3: bits 0-11
            state_buffer[4] |= (row_state & 0x0F) << 4; // cols 0-3 in upper nibble of byte 4
            state_buffer[5] = (row_state >> 4) & 0xFF;  // cols 4-11 in byte 5
        }
    }
}
