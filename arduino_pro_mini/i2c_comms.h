#ifndef I2C_COMMS_H
#define I2C_COMMS_H

#include <Arduino.h>
#include <Wire.h>

#define I2C_SLAVE_ADDR 0x5F  // I2C Address of the matrix scanner Pro Mini
#define BUFFER_SIZE 6

/**
 * @brief Initializes the I2C interface as an I2C Slave.
 * @param buffer Pointer to the data buffer to transmit when requested by I2C Master.
 */
void i2c_comms_init(uint8_t* buffer);

#endif // I2C_COMMS_H
