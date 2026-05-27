#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"

#include "debounce.h"
#include "layer_manager.h"
#include "usb_hid.h"

// I2C Master parameters
#define I2C_PORT       i2c0
#define I2C_SDA_PIN    16
#define I2C_SCL_PIN    17
#define SLAVE_ADDR     0x5F

// Local Matrix configuration (Right Hand)
#define NUM_ROWS 4
#define NUM_COLS 12
static const uint8_t ROW_PINS[NUM_ROWS] = {0, 1, 2, 3};
static const uint8_t COL_PINS[NUM_COLS] = {4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

// State buffers
static uint8_t raw_local_buffer[PICO_BUFFER_SIZE] = {0};
static uint8_t debounced_local_buffer[PICO_BUFFER_SIZE] = {0};
static uint8_t debounced_remote_buffer[PICO_BUFFER_SIZE] = {0};

static uint8_t active_scancodes[6] = {0};
static uint8_t active_scancodes_count = 0;

// Local matrix IO initialization
void local_matrix_init(void) {
    for (int col = 0; col < NUM_COLS; col++) {
        gpio_init(COL_PINS[col]);
        gpio_set_dir(COL_PINS[col], GPIO_IN);
        gpio_pull_up(COL_PINS[col]);
    }
    
    for (int row = 0; row < NUM_ROWS; row++) {
        gpio_init(ROW_PINS[row]);
        // Set as input (high impedance) initially
        gpio_set_dir(ROW_PINS[row], GPIO_IN);
    }
}

// Local matrix scanning
void local_matrix_scan(uint8_t* state_buffer) {
    memset(state_buffer, 0, PICO_BUFFER_SIZE);
    
    for (uint8_t row = 0; row < NUM_ROWS; row++) {
        // Set row pin as output, and drive LOW
        gpio_set_dir(ROW_PINS[row], GPIO_OUT);
        gpio_put(ROW_PINS[row], 0);
        
        sleep_us(30); // Settling delay
        
        uint16_t row_state = 0;
        for (uint8_t col = 0; col < NUM_COLS; col++) {
            // Read column (pulled high, active low)
            if (gpio_get(COL_PINS[col]) == 0) {
                row_state |= (1 << col);
            }
        }
        
        // Revert row back to input (high impedance)
        gpio_set_dir(ROW_PINS[row], GPIO_IN);
        
        // Pack tightly into 6 bytes
        if (row == 0) {
            state_buffer[0] = row_state & 0xFF;
            state_buffer[1] = (row_state >> 8) & 0x0F;
        } else if (row == 1) {
            state_buffer[1] |= (row_state & 0x0F) << 4;
            state_buffer[2] = (row_state >> 4) & 0xFF;
        } else if (row == 2) {
            state_buffer[3] = row_state & 0xFF;
            state_buffer[4] = (row_state >> 8) & 0x0F;
        } else if (row == 3) {
            state_buffer[4] |= (row_state & 0x0F) << 4;
            state_buffer[5] = (row_state >> 4) & 0xFF;
        }
    }
}

// Read from remote matrix scanner via I2C
void poll_remote_matrix(void) {
    // Attempt block read of 6 bytes from Pro Mini
    int result = i2c_read_blocking(I2C_PORT, SLAVE_ADDR, debounced_remote_buffer, PICO_BUFFER_SIZE, false);
    
    if (result < 0) {
        // I2C transfer failed (e.g. Pro Mini disconnected or level shifter error)
        // Clear remote buffer as a fail-safe
        memset(debounced_remote_buffer, 0, PICO_BUFFER_SIZE);
        #ifdef MAIN_DEBUG
        printf("[Pico I2C] Failed to read from slave address 0x%02X (Code: %d)\n", SLAVE_ADDR, result);
        #endif
    }
}

int main(void) {
    // Enable stdio for debugging (redirected to USB CDC Serial)
    stdio_init_all();
    
    // Initialize USB HID device stack
    usb_hid_init();
    
    // Initialize Local GPIO and Debouncing state
    local_matrix_init();
    debounce_init();
    
    // Initialize I2C0 Master (GP16 = SDA, GP17 = SCL) at 400kHz
    i2c_init(I2C_PORT, 400 * 1000);
    gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_PIN);
    gpio_pull_up(I2C_SCL_PIN);
    
    #ifdef MAIN_DEBUG
    printf("[Pico] Dual-MCU Keyboard firmware running...\n");
    #endif
    
    uint32_t last_scan_time = time_us_32();
    const uint32_t scan_period_us = 1000; // 1 ms scan rate (1 kHz)
    
    while (true) {
        // Run TinyUSB task to handle HID handshakes and reports
        usb_hid_task();
        
        uint32_t current_time = time_us_32();
        if (current_time - last_scan_time >= scan_period_us) {
            last_scan_time += scan_period_us;
            
            // 1. Scan local matrix pins and apply debounce filter
            local_matrix_scan(raw_local_buffer);
            debounce_filter(raw_local_buffer, debounced_local_buffer);
            
            // 2. Poll remote matrix scanner over I2C
            poll_remote_matrix();
            
            // 3. Process merged hand buffers to resolve active layers
            layer_manager_process(
                debounced_remote_buffer, // Left hand (Pro Mini)
                debounced_local_buffer,  // Right hand (Pico)
                active_scancodes,
                &active_scancodes_count
            );
            
            // 4. Send report to USB Host
            // We fill unused rollover slots with 0 (no keypressed)
            uint8_t report_scancodes[6] = {0};
            for (int i = 0; i < 6; i++) {
                if (i < active_scancodes_count) {
                    report_scancodes[i] = active_scancodes[i];
                }
            }
            
            // Send keyboard report (no modifiers like CTRL/SHIFT are packed in basic layout,
            // or they are mapped in keymaps; standard layout handles modifier scancodes directly)
            // Let's check if Shift, Ctrl, Alt, Gui are active and mask them as modifiers
            uint8_t modifiers_bitmask = 0;
            uint8_t final_scancodes[6] = {0};
            uint8_t final_count = 0;
            
            for (int i = 0; i < active_scancodes_count; i++) {
                uint8_t code = active_scancodes[i];
                if (code >= 0xE0 && code <= 0xE7) {
                    // It is a modifier scancode! Map to bitmask bit.
                    modifiers_bitmask |= (1 << (code - 0xE0));
                } else {
                    if (final_count < 6) {
                        final_scancodes[final_count++] = code;
                    }
                }
            }
            
            usb_hid_send_report(modifiers_bitmask, final_scancodes);
        }
    }
    
    return 0;
}
