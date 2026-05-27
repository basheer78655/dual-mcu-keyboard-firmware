#include "i2c_comms.h"

static uint8_t* tx_data_ptr = nullptr;

/**
 * @brief Event callback triggered when I2C master requests data.
 */
static void onRequestEvent() {
    if (tx_data_ptr != nullptr) {
        Wire.write(tx_data_ptr, BUFFER_SIZE);
    } else {
        // Fallback: transmit zeros if buffer pointer is not initialized
        uint8_t zero_buffer[BUFFER_SIZE] = {0};
        Wire.write(zero_buffer, BUFFER_SIZE);
    }
}

void i2c_comms_init(uint8_t* buffer) {
    tx_data_ptr = buffer;
    
    // Join I2C bus as slave with address 0x5F
    Wire.begin(I2C_SLAVE_ADDR);
    
    // Register the request handler callback
    Wire.onRequest(onRequestEvent);
}
