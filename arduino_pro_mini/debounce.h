#ifndef DEBOUNCE_H
#define DEBOUNCE_H

#include <Arduino.h>
#include "matrix_scan.h"

#define DEBOUNCE_LIMIT 5 // Number of consecutive polls needed to change state

/**
 * @brief Initializes the debouncer state.
 */
void debounce_init(void);

/**
 * @brief Filters contact bounce of the key matrix.
 * @param raw_buffer 6-byte packed buffer of raw scanned states (input)
 * @param debounced_buffer 6-byte packed buffer of debounced states (output)
 */
void debounce_filter(const uint8_t* raw_buffer, uint8_t* debounced_buffer);

#endif // DEBOUNCE_H
