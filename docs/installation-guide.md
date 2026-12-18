# Installation Guide

This guide explains how to prepare the development environment, install the required libraries, and upload the Smart Trash Bin program to the Arduino Uno.

## 1. Requirements

### Hardware

- Arduino Uno (ATmega328P)
- USB cable compatible with Arduino Uno
- Smart Trash Bin components and wiring
- Computer with an available USB port

### Software

- Arduino IDE
- Arduino Servo library
- Arduino Wire library
- LiquidCrystal_I2C library

## 2. Install Arduino IDE

1. Download Arduino IDE from the official Arduino website.
2. Install the application by following the installation instructions.
3. Open Arduino IDE after installation.

Official download: https://www.arduino.cc/en/software

## 3. Install Required Libraries

The program uses the following libraries:

| Library | Purpose |
|---|---|
| Servo | Controls the SG90 servo motor |
| Wire | Enables I2C communication |
| LiquidCrystal_I2C | Controls the 16x2 I2C LCD |

To install the required library:

1. Open Arduino IDE.
2. Navigate to **Sketch → Include Library → Manage Libraries**.
3. Search for `LiquidCrystal_I2C`.
4. Install a compatible library that provides the `LiquidCrystal_I2C.h` header.

The Servo and Wire libraries are generally included with the Arduino AVR platform installation.

## 4. Open the Project

1. Clone or download this repository.
2. Extract the repository if it was downloaded as a ZIP file.
3. Navigate to `src/smart_trash_bin/`.
4. Open `smart_trash_bin.ino` using Arduino IDE.

## 5. Configure the Board and Port

1. Connect the Arduino Uno to the computer using a USB cable.
2. Open **Tools → Board → Arduino AVR Boards → Arduino Uno**.
3. Select the detected Arduino port through **Tools → Port**.
4. Make sure the selected board and port match the connected device.

## 6. Upload the Program

1. Open `smart_trash_bin.ino`.
2. Click **Verify** to compile the program and check for errors.
3. After successful compilation, click **Upload**.
4. Wait until Arduino IDE reports that the upload is complete.

## 7. Verify System Operation

After uploading the program:

1. Ensure the hardware connections and power distribution are correct.
2. Check that the LCD displays the system startup message.
3. Open Serial Monitor and set the baud rate to **9600**.
4. Check the sensor readings and system responses.
5. Test object detection, lid movement, and the system indicators.

For pin assignments and power connections, refer to:

- `pin-configuration.md`
- `power-distribution.md`

For system behavior and test scenarios, refer to:

- `system-workflow.md`
- `testing-results.md`

## 8. Troubleshooting

| Problem | Possible Solution |
|---|---|
| Arduino port is not detected | Check the USB cable and reconnect the board. |
| Compilation fails due to a missing header | Check whether the required library is installed. |
| LCD does not display information | Check the I2C wiring, power connection, and LCD address. |
| Servo does not move properly | Check the servo signal connection, power supply, and common ground. |
| Sensor readings are invalid | Check the TRIG and ECHO wiring and sensor power connections. |

