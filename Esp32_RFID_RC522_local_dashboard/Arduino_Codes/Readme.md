# Arduino Codes – ESP32 RFID Monitoring System

## Overview

This folder contains the Arduino firmware developed for the ESP32-based RFID Monitoring System.

The firmware controls the MFRC522 RFID reader, 16×2 I2C LCD display, LED indicator, active buzzer, and Wi-Fi communication.

The ESP32 reads RFID card information and transmits the collected data to a Python Flask application running on a local computer.

## Hardware Interfacing

The firmware integrates the following hardware components:

| Component | Function |
|---|---|
| ESP32 DevKit V1 | Main controller |
| MFRC522 | RFID card detection |
| 16×2 I2C LCD | System status display |
| LED | Visual indication |
| Active Buzzer | Audio indication |

## Firmware Features

- Initialization of RFID reader using SPI communication.
- LCD initialization using I2C communication.
- Wi-Fi connectivity and reconnection.
- RFID card detection and UID extraction.
- Card type identification.
- UID size detection.
- LED activation for approximately two seconds.
- LED control using a FreeRTOS software timer.
- Buzzer indications for different operations.
- Two-second duplicate scan cooldown.
- JSON data preparation.
- HTTP POST communication with Flask.
- Upload success and failure status handling.

## RFID Scanning Process

1. ESP32 initializes all connected components.
2. The controller connects to the configured Wi-Fi network.
3. The RC522 continuously checks for RFID cards.
4. When a card is detected, its UID is extracted.
5. Card type and UID size are identified.
6. LED and buzzer provide immediate feedback.
7. ESP32 prepares the RFID information in JSON format.
8. The information is transmitted to the Flask server.
9. LCD displays the upload result.

## Communication

The ESP32 communicates with the Python Flask application using an HTTP POST request.

**API Endpoint:**

`/api/scan`

The transmitted information includes:

- RFID UID
- Card Type
- UID Size
- Device Identification

## Duplicate Scan Prevention

A two-second cooldown is implemented to prevent repeated scans of the same RFID card within the configured interval.

## Configuration

Before uploading the firmware, configure:

- Wi-Fi SSID
- Wi-Fi Password
- Computer's local IP address
- Flask server port
- Hardware pin assignments

## Development Environment

- Arduino IDE
- ESP32 Board Package
- Arduino C++
- Required ESP32 and peripheral libraries

Refer to the firmware source code for the actual pin definitions and library dependencies.

## Author

Mahidhar Reddy

GitHub: https://github.com/Code-with-Mahidhar
