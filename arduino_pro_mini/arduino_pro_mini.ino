#include "matrix_scan.h"
#include "debounce.h"
#include "i2c_comms.h"

// Key state buffers: 6 bytes pack 4 rows x 12 cols = 48 buttons
uint8_t raw_buffer[BUFFER_SIZE] = {0};
uint8_t debounced_buffer[BUFFER_SIZE] = {0};

unsigned long last_scan_time = 0;
const unsigned long scan_interval_us = 1000; // 1 ms scan interval (1 kHz polling)

void setup() {
    // Optional UART Debugging
    Serial.begin(115200);
    while (!Serial) {
        ; // Wait for serial port to connect (Leonardo/Micro/Pro Micro, etc.)
    }
    Serial.println(F("[ProMini] Starting Matrix Scanner..."));

    // Initialize hardware peripherals and states
    matrix_init();
    debounce_init();
    i2c_comms_init(debounced_buffer);

    Serial.println(F("[ProMini] Initialization complete. Running loop."));
    last_scan_time = micros();
}

void loop() {
    unsigned long current_time = micros();
    
    // Execute polling cycle exactly every 1ms for stable debounce integrator behavior
    if (current_time - last_scan_time >= scan_interval_us) {
        last_scan_time += scan_interval_us;
        
        // 1. Poll the direct pin inputs
        matrix_scan(raw_buffer);
        
        // 2. Filter switch bouncing
        debounce_filter(raw_buffer, debounced_buffer);
        
        // 3. Optional Debug monitor (print states if change is detected)
        #ifdef DEBOUNCE_DEBUG
        static uint8_t prev_buffer[BUFFER_SIZE] = {0};
        bool changed = false;
        for (int i = 0; i < BUFFER_SIZE; i++) {
            if (debounced_buffer[i] != prev_buffer[i]) {
                changed = true;
                prev_buffer[i] = debounced_buffer[i];
            }
        }
        if (changed) {
            Serial.print(F("[ProMini] Key event detected: "));
            for (int i = 0; i < BUFFER_SIZE; i++) {
                if (debounced_buffer[i] < 0x10) Serial.print('0');
                Serial.print(debounced_buffer[i], HEX);
                Serial.print(' ');
            }
            Serial.println();
        }
        #endif
    }
}
