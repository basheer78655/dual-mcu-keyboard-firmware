# Multi-MCU Split Keyboard Firmware & Interactive Web Simulator

An advanced dual-microcontroller keyboard firmware system built on bare-metal C/C++ for a custom split physical keyboard. The project demonstrates low-latency matrix scanning, hardware debouncing, momentary layer switching, and inter-MCU I2C communications, culminating in a USB HID keyboard device.

To make the codebase accessible to technical recruiters, developers, and hardware designers, this repository includes a **live interactive web simulator dashboard** that simulates the firmware polling and debouncing algorithms directly in the web browser.

---

## 🚀 Key Features

*   **Dual-MCU Architecture:** Utilizes an **Arduino Pro Mini (ATmega328P)** for remote split half scanning (5V logic) and a **Raspberry Pi Pico (RP2040)** as the primary controller (3.3V logic) and USB-HID host interface.
*   **Low-Latency 1kHz Polling:** The row-polling loops run on both controllers at a stable 1ms cycle interval, matching high-performance gaming keyboard standards.
*   **Software Integrator Debouncing:** Employs an integrator-based digital filter for each of the 96 switches to filter out mechanical contact bouncing (chatter), preventing double-presses while preserving speed.
*   **Momentary Layer Switching:** Supports active layout layers (Base, Lower, Raise) with transparent keycode inheritance fallbacks.
*   **Robust I2C Wire Protocol:** Configures the RP2040 as I2C master and Pro Mini as I2C slave (address `0x5F`) communicating packed matrix bitfields with full transmission loss error recovery.
*   **TinyUSB HID Stack:** Custom USB configuration descriptors mapping keyboard reports to standard PC hosts.
*   **Recruiter Web Simulator:** A glassmorphic web simulator demonstrating live column/row scanning, keypress bouncing physics vs. debounced outputs on an oscilloscope, and active layer maps.

---

## 📁 Repository Structure

```
├── README.md                      # Project landing page and architectural guide
├── .gitignore                     # Git filter for build outputs
├── push_to_github.sh              # Deployment assistant script
├── arduino_pro_mini/              # Left split-half scanner firmware (C/C++)
│   ├── arduino_pro_mini.ino       # Coordination loop
│   ├── matrix_scan.h/.cpp         # Active-low row scanning on A0-A3 / D2-D13
│   ├── debounce.h/.cpp            # Integrator-based noise filtering
│   └── i2c_comms.h/.cpp           # Wire protocol transmitter (Slave @ 0x5F)
├── rp2040_pico/                   # Right split-half + Master USB HID firmware (Pure C)
│   ├── CMakeLists.txt             # Pico SDK CMake configurations
│   ├── main.c                     # System initialization and polling loop
│   ├── debounce.h/.c              # Local key debouncing filter
│   ├── layer_manager.h/.c         # Map translation and momentary layer engine
│   └── usb_hid.h/.c               # TinyUSB descriptors and HID reporting
├── docs/                          # Hardware integration sheets & web simulator
│   ├── index.html                 # Glassmorphic simulator dashboard layout
│   ├── style.css                  # UI visual styling (glows, matrix keycaps)
│   ├── app.js                     # Simulation engine (physics, polling loop)
│   ├── schematic.md               # Pinout maps and level translation schematics
│   └── workflow.md                # Compilation toolchains and flashing steps
```

---

## 🛠️ Hardware Interconnect Summary

To connect the two halves safely, a **bidirectional logic level shifter** must translate signals between the 5V Arduino Pro Mini bus and 3.3V RP2040 Pico bus:

*   **SDA Line:** Pro Mini `A4` (5V) ◄► Level Shifter ◄► Pico `GP16` (3.3V)
*   **SCL Line:** Pro Mini `A5` (5V) ◄► Level Shifter ◄► Pico `GP17` (3.3V)
*   **Power:** Pico `VBUS` (5V Out) supplies the Pro Mini `VCC`. Pico `3V3 OUT` supplies the level shifter low-side reference.
*   **Ground:** Common GND shared across both MCUs and the level shifter.

*For detailed pinout wiring tables, see [docs/schematic.md](docs/schematic.md).*

---

## 💻 Compilation & Flashing

Detailed instructions for building and uploading the binary files onto both MCUs are documented in [docs/workflow.md](docs/workflow.md). A quick reference is shown below:

### Arduino Pro Mini
```bash
cd arduino_pro_mini
arduino-cli compile --fqbn arduino:avr:pro:cpu=16MHzatmega328 .
arduino-cli upload -p /dev/ttyUSB0 --fqbn arduino:avr:pro:cpu=16MHzatmega328 .
```

### Raspberry Pi Pico
```bash
cd rp2040_pico
mkdir build && cd build
cmake ..
make -j4
# Drag and drop keyboard_firmware.uf2 to the RPI-RP2 boot drive
```

---

## 📊 Live Simulator Dashboard

We have included a browser-based simulator so you can test the keyboard matrix polling loop, debouncer, and layer switching without physical hardware:

1.  Open the `docs/index.html` file locally in your browser, or visit the live deployment hosted directly on **GitHub Pages**:
    👉 **[Live Simulation Link](https://basheer78655.github.io/dual-mcu-keyboard-firmware/)**
2.  Press and **hold** any keycap to watch the logic analyzer plot raw noisy bouncing (orange trace) vs. the integrator state (cyan trace) and clean debounced output (green trace).
3.  Hold down the **LWR** or **RSE** keys to visually witness the layout map shift between characters, numbers, and navigation layouts in real time.
