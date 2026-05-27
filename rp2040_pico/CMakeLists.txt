cmake_minimum_required(VERSION 3.13)

# Import the Pico SDK
include(pico_sdk_import.cmake)

project(keyboard_firmware C CXX ASM)

# Initialize the Pico SDK
pico_sdk_init()

add_executable(keyboard_firmware
    main.c
    debounce.c
    layer_manager.c
    usb_hid.c
)

# Pull in common SDK dependencies and TinyUSB Device support
target_link_libraries(keyboard_firmware
    pico_stdlib
    hardware_i2c
    tinyusb_device
    tinyusb_board
)

# Enable USB CDC serial for printing diagnostics, disable default hardware UART stdio
pico_enable_stdio_usb(keyboard_firmware 1)
pico_enable_stdio_uart(keyboard_firmware 0)

# Define TinyUSB configure settings
target_compile_definitions(keyboard_firmware PRIVATE
    CFG_TUSB_MCU=OPT_MCU_RP2040
    BOARD_DEVICE_RHPORT_NUM=0
    BOARD_DEVICE_RHPORT_SPEED=OPT_MODE_FULL_SPEED
)

# Add extra outputs (bin, hex, uf2, etc.)
pico_add_extra_outputs(keyboard_firmware)
