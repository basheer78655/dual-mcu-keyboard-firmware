#ifndef USB_HID_H
#define USB_HID_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initialize USB stack and registers descriptors.
 */
void usb_hid_init(void);

/**
 * @brief Drives the TinyUSB device stack. Must be called periodically in the main loop.
 */
void usb_hid_task(void);

/**
 * @brief Sends a 6-key USB keyboard state report to the host.
 * @param modifier Bitfield of active keyboard modifiers (Shift, Ctrl, etc.)
 * @param keycodes Array of up to 6 active standard keyboard scancodes
 */
void usb_hid_send_report(uint8_t modifier, const uint8_t keycodes[6]);

#endif // USB_HID_H
