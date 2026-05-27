#ifndef MATRIX_SCAN_H
#define MATRIX_SCAN_H

#include <Arduino.h>

#define NUM_ROWS 4
#define NUM_COLS 12

// Row pins (Analog inputs used as digital outputs)
extern const uint8_t ROW_PINS[NUM_ROWS];

// Column pins (Digital inputs with pull-ups)
extern const uint8_t COL_PINS[NUM_COLS];

/**
 * @brief Initializes row and column pins for the matrix scan.
 */
void matrix_init(void);

/**
 * @brief Scans the keyboard matrix and updates the raw state buffer.
 * @param state_buffer Array of size NUM_ROWS where each byte represents a row's column states (bitfield, 1 = pressed, 0 = idle)
 */
void matrix_scan(uint8_t* state_buffer);

#endif // MATRIX_SCAN_H
