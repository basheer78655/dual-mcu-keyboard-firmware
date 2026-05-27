# Hardware Schematic & Wiring Integration

This document outlines the wiring configuration, electrical pinouts, and design rationale for the split dual-MCU keyboard.

## Block Diagram

```
                 LEFT HALF (Remote Scan)                   RIGHT HALF (Master / HID)
             ┌─────────────────────────────┐           ┌─────────────────────────────┐
             │      Arduino Pro Mini       │           │     Raspberry Pi Pico       │
             │           (5V)              │           │          (3.3V)             │
             │                             │           │                             │
             │   [Row 0-3]    [Col 0-11]   │           │   [Row 0-3]    [Col 0-11]   │
             │    A0-A3        D2-D13      │           │    GP0-GP3      GP4-GP15    │
             │      │            │         │           │      │            │         │
             └──────┼────────────┼─────────┘           └──────┼────────────┼─────────┘
                    │            │                            │            │
             ┌──────▼────────────▼─────────┐           ┌──────▼────────────▼─────────┐
             │       Matrix Keyboard       │           │       Matrix Keyboard       │
             │        (48 switches)        │           │        (48 switches)        │
             └─────────────────────────────┘           └─────────────────────────────┘
                    │ (I2C Bus - 5V)                          │ (I2C Bus - 3.3V)
                    │ SDA: A4, SCL: A5                        │ SDA: GP16, SCL: GP17
                    ▼                                         ▼
             ┌───────────────────────────────────────────────────────────────────────┐
             │              Bidirectional Logic Level Shifter (BSS138)               │
             │     [VCCB (5V) / GND]                    [VCCA (3.3V) / GND]          │
             │     [SDA_H] <──────────────────────────> [SDA_L]                      │
             │     [SCL_H] <──────────────────────────> [SCL_L]                      │
             └───────────────────────────────────────────────────────────────────────┘
                                                              │
                                                              │ USB-HID Interface
                                                              ▼
                                                        ┌──────────┐
                                                        │ Host PC  │
                                                        └──────────┘
```

## Logic Level Translation Rationale

The **Raspberry Pi Pico (RP2040)** operates on a **3.3V logic level** and its GPIO pins are not 5V tolerant. The **Arduino Pro Mini (ATmega328P, 16MHz)** operates on **5V logic**. 

Connecting the I2C lines directly would expose the Pico's pins to 5V, risking permanent hardware damage. To prevent this, we integrate a **bidirectional logic level shifter** (using BSS138 N-channel MOSFETs) with pull-up resistors on both sides:
1. **Low-Voltage Side (VCCA):** Tied to the Pico's `3.3V` output pin.
2. **High-Voltage Side (VCCB):** Tied to the Pico's `VBUS` (5V USB rail) to power the Arduino Pro Mini VCC pin.
3. **Common Ground:** All ground lines (Pico GND, Arduino GND, Level Shifter GND) are tied together.

---

## Inter-MCU Wiring Mapping Table

| Source Device (Pro Mini) | Level Shifter High Side | Level Shifter Low Side | Target Device (Pico) | Connection Description |
|---|---|---|---|---|
| **VCC** (5V) | VCCB (5V High) | VCCA (3.3V Low) | **3V3 OUT** (3.3V) | Power supply lines (VBUS provides 5V to Pro Mini) |
| **GND** | GND | GND | **GND** | Unified ground reference |
| **A4** (SDA) | SDA_H | SDA_L | **GP16** (I2C0 SDA) | I2C Data bus lines |
| **A5** (SCL) | SCL_H | SCL_L | **GP17** (I2C0 SCL) | I2C Clock bus lines |

---

## Key Matrix Configurations

### Left Half: Arduino Pro Mini (4x12)

*   **Diodes Direction:** Column (Anode) to Row (Cathode)
*   **Row Output Pins (Active-Low):**
    *   Row 0: `A0` (D14)
    *   Row 1: `A1` (D15)
    *   Row 2: `A2` (D16)
    *   Row 3: `A3` (D17)
*   **Column Input Pins (Internal Pull-Up):**
    *   Columns: `D2` to `D13` respectively.

### Right Half: Raspberry Pi Pico (4x12)

*   **Diodes Direction:** Column (Anode) to Row (Cathode)
*   **Row Output Pins (Active-Low):**
    *   Row 0: `GP0`
    *   Row 1: `GP1`
    *   Row 2: `GP2`
    *   Row 3: `GP3`
*   **Column Input Pins (Internal Pull-Up):**
    *   Columns: `GP4` to `GP15` respectively.
