# ControllerV2 Arduino Project

An Arduino Leonardo/Micro-based USB game controller with SD card scripting support. This is to allow to headlessly automate controller inputs.

## Features

- USB HID Gamepad using the Joystick library
- 4 buttons (A, B, X, Y)
- 1 hat switch with 8 directions
- SD card support for programmable button sequences
- Two physical trigger buttons to start scripts or test controls

## Hardware Requirements

- Arduino Leonardo or Arduino Micro
- SD card shield module
- microSD card (FAT16 or FAT32 formatted)
- Pushbutton switches
- Breadboard or PCB for connections

## Pin Configuration

| Pin | Function |
|-----|----------|
| 4   | Hat Switch #0 UP |
| 5   | Hat Switch #0 RIGHT |
| 6   | Hat Switch #0 DOWN |
| 7   | Button Trigger (starts script) |
| 8   | Hat Switch #1 UP |
| 9   | Aux A Button |
| 10  | Hat Switch #1 DOWN |
| 11  | Hat Switch #1 LEFT |

**Note:** Pin 4 is also used as the SD card chip select pin.

## Wiring

Pins 7 and 9 are used for triggering actions, a is pin 9 and 7 fires off the script.txt on your sd card. For your sd card you will follow the instructions for your sdcard board. I am using the uno board wired in with the iscp port, adding in the 5v and adding a wire for pin 4 for chip select.

## Software Requirements

- Arduino IDE with the Joystick library installed
  - Install via Library Manager: Search for "ArduinoJoystick" by MHeironimus

## SD Card Script Format

Create a file named `script.txt` on the SD card with one command per line:

```
BUTTON_A
PAUSE 5000
HAT_RIGHT
BUTTON_B
HAT_DOWN
HAT_DOWN
PAUSE 1000
BUTTON_X
```

### Supported Commands

| Command | Description |
|---------|-------------|
| BUTTON_A | Press and release button A |
| BUTTON_B | Press and release button B |
| BUTTON_X | Press and release button X |
| BUTTON_Y | Press and release button Y |
| HAT_UP | Set hat switch to up (0°) |
| HAT_DOWN | Set hat switch to down (180°) |
| HAT_LEFT | Set hat switch to left (270°) |
| HAT_RIGHT | Set hat switch to right (90°) |
| PAUSE {ms} | Wait for specified milliseconds |

## Usage

1. Insert the microSD card with `script.txt` into the SD card shield
2. Connect the Arduino to your computer via USB
3. Press the button connected to pin 7 to start playing the script
4. The script will loop continuously until power is removed or reset
5. Pressing the button on pin 9 triggers a test button press (useful for Steam configuration)

## Troubleshooting

- **SD card not detected:** Ensure the SD card is properly inserted and formatted as FAT16/FAT32. Check chip select pin connection. Double check power here as well.
- **Script not loading:** Verify the file is named exactly `script.txt` (lowercase)
- **Serial monitor shows errors:** Open Serial Monitor at 9600 baud to see SD initialization status

## License

This project uses the ArduinoJoystick library by Matthew Heironimus.
