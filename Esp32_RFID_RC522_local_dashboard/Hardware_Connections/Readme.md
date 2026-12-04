# Hardware Connections – ESP32 RFID Monitoring System

## Overview

This folder contains the hardware connection diagrams and circuit documentation for the ESP32 RFID Monitoring System.

The project integrates an ESP32 DevKit V1 with an MFRC522 RFID reader, 16×2 I2C LCD display, LED indicator, and active buzzer.

The hardware is designed to perform RFID card identification and provide visual and audio feedback.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller |
| MFRC522 RFID Reader | Reads RFID cards and tags |
| RFID Cards / Tags | Identification |
| 16×2 I2C LCD | Displays system status |
| LED Indicator | Visual feedback |
| Active Buzzer | Audio feedback |
| Jumper Wires | Electrical connections |

## Communication Interfaces

| Interface | Connected Component | Purpose |
|---|---|---|
| SPI | MFRC522 | RFID communication |
| I2C | LCD Display | Display communication |
| GPIO | LED | Visual indication |
| GPIO | Active Buzzer | Audio indication |

## Circuit Diagram

The circuit diagrams illustrate the hardware interfacing between the ESP32 and the connected modules.

**Main hardware connections:**

- ESP32 and MFRC522 RFID reader.
- ESP32 and 16×2 I2C LCD.
- ESP32 and LED indicator.
- ESP32 and active buzzer.

## Hardware Working

1. ESP32 acts as the main controller.
2. MFRC522 communicates with ESP32 through SPI.
3. LCD communicates with ESP32 through I2C.
4. LED provides visual feedback during card detection.
5. Active buzzer generates audio feedback for system events.

## Images

Refer to the circuit diagram and hardware connection images available in this folder.

## Important Notes

- Verify the supply voltage requirements of each module.
- Ensure common GND connections.
- Check the actual GPIO pin assignments against the Arduino firmware.
- Verify all connections before powering the circuit.

## Author

Mahidhar Reddy

GitHub: https://github.com/Code-with-Mahidhar
