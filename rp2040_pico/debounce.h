#ifndef DEBOUNCE_H
#define DEBOUNCE_H

#include <stdint.h>
#include <stdbool.h>

#define DEBOUNCE_LIMIT 5
#define PICO_NUM_ROWS 4
#define PICO_NUM_COLS 12
#define PICO_BUFFER_SIZE 6

/**
 * @brief Initializes the Pico debouncer state.
 */
void debounce_init(void);

/**
 * @brief Debounces raw key states.
 * @param raw_buffer Raw key matrix bitfield buffer (6 bytes)
 * @param debounced_buffer Output filtered key matrix bitfield buffer (6 bytes)
 */
void debounce_filter(const uint8_t* raw_buffer, uint8_t* debounced_buffer);

#endif // DEBOUNCE_H
