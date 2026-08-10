# ESP32 BLE Keyboard with Dual Joysticks and Rotary Encoder

Turns two analog joysticks and a rotary encoder into Bluetooth LE keyboard and media controls. Directional thresholds, button states, and encoder events are handled directly on the ESP32 and sent to the paired host as HID input.

## Hardware

- ESP32 development board
- Two dual-axis analog joysticks with push buttons
- Quadrature rotary encoder with push button
- Bluetooth LE host computer, tablet, or phone

## Dependencies

- **Platform:** Arduino core for ESP32
- **Third-party libraries:** `ESP32Encoder`, `SimpleRotary`, `ESP32 BLE Keyboard`

## Build and Upload

1. Install the Espressif ESP32 board package in Arduino IDE.
2. Install the third-party libraries listed above, if any.
3. Open `teclado_funcionando_bem_daora.ino` and select the correct ESP32 board and serial port.
4. Compile and upload the firmware.

## Operation

- Joystick 1 uses GPIO 34/35/25 and joystick 2 uses GPIO 32/33/26.
- The rotary encoder uses GPIO 13, 27, and 14.
- Pair the ESP32 with the host from the Bluetooth settings, then use the joysticks and encoder as HID controls.
- Serial diagnostics run at 115200 baud.

## Project Files

- `teclado_funcionando_bem_daora.ino` — main firmware sketch.

## Author

Lizardino1
