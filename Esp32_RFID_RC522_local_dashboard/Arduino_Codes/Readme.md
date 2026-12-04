# Arduino Firmware – ESP32 RFID Monitoring System

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-red?style=for-the-badge&logo=espressif&logoColor=white" />
  <img src="https://img.shields.io/badge/Language-Embedded%20C%2B%2B-blue?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white" />
  <img src="https://img.shields.io/badge/Communication-Wi--Fi-green?style=for-the-badge&logo=wifi&logoColor=white" />
  <img src="https://img.shields.io/badge/Protocol-HTTP%20%2F%20JSON-orange?style=for-the-badge" />
</p>

<p align="center">
  <b>ESP32 Firmware Development | RFID Interfacing | Wireless Communication | Hardware Control</b>
</p>

---

## 📑 Table of Contents

<details open>
<summary><b>Explore Firmware Documentation</b></summary>

- [Overview](#-overview)
- [Hardware Interfacing](#-hardware-interfacing)
- [Software and Libraries](#-software-and-libraries)
- [Firmware Architecture](#-firmware-architecture)
- [Firmware Features](#-firmware-features)
- [RFID Scanning Workflow](#-rfid-scanning-workflow)
- [Hardware Feedback System](#-hardware-feedback-system)
- [Wi-Fi and Flask Communication](#-wi-fi-and-flask-communication)
- [Duplicate Scan Prevention](#-duplicate-scan-prevention)
- [Configuration](#-configuration)
- [Installation and Upload](#-installation-and-upload)
- [Testing and Verification](#-testing-and-verification)
- [Troubleshooting](#-troubleshooting)
- [Author](#-author)

</details>

---

## 🔍 Overview

This folder contains the Arduino firmware developed for the **ESP32 RFID Monitoring System**.

The firmware is written in Embedded C++ using the Arduino framework.

The ESP32 acts as the central controller, integrating an MFRC522 RFID reader, 16×2 I2C LCD display, LED indicator, active buzzer, and Wi-Fi connectivity.

Whenever an RFID card is detected, the firmware reads its unique identification number (UID), identifies its card type and UID size, and transmits the information to a Python Flask application running on a local computer.

The firmware also manages hardware feedback, duplicate scan prevention, Wi-Fi connectivity, and upload status monitoring.

### Main Responsibilities

- RFID card detection and identification.
- SPI and I2C peripheral communication.
- GPIO-based hardware control.
- Wi-Fi connection and reconnection.
- JSON data preparation.
- HTTP POST communication.
- FreeRTOS software timer for LED control.
- Duplicate scan prevention.
- LCD and buzzer status feedback.

---

## 🔌 Hardware Interfacing

The firmware integrates five major hardware components with the ESP32 development board.

| S.No | Hardware Component | Interface | Function |
|---|---|---|---|
| 1 | ESP32 DevKit V1 | Main Controller | System control |
| 2 | MFRC522 RFID Reader | SPI | RFID card identification |
| 3 | 16×2 I2C LCD | I2C | Status and UID display |
| 4 | LED Indicator | GPIO | Visual feedback |
| 5 | Active Buzzer | GPIO | Audio feedback |

### Communication Interfaces

| Interface | Purpose |
|---|---|
| SPI | Communication between ESP32 and MFRC522 |
| I2C | Communication between ESP32 and LCD |
| GPIO | LED and buzzer control |
| Wi-Fi | Wireless communication with Flask server |
| HTTP | RFID data transmission |
| JSON | Structured data exchange |

For the exact GPIO assignments and wiring details, refer to the [Hardware Connections](../Hardware_Connections/) documentation.

---

## 🧰 Software and Libraries

### Development Environment

| Software / Technology | Purpose |
|---|---|
| Arduino IDE | Firmware development and uploading |
| ESP32 Board Package | ESP32 compilation and programming |
| Embedded C++ | Firmware implementation |
| FreeRTOS | Software timer management |
| SPI | RFID communication |
| Wire / I2C | LCD communication |
| WiFi | Wireless connectivity |
| HTTPClient | HTTP communication |
| ArduinoJson (if used in firmware) | JSON data handling |

### Hardware Libraries

The firmware uses the required peripheral libraries to communicate with the RFID reader and LCD display.

Refer to the actual `.ino` source file for the exact library names and versions.

---

## 🏗️ Firmware Architecture

The ESP32 firmware follows a structured process involving hardware initialization, RFID identification, feedback generation, and wireless data transmission.

### Firmware Execution Flow

```mermaid
flowchart TD
    A["ESP32 Power ON"] --> B["Initialize Hardware"]
    B --> C["Initialize RFID Reader"]
    C --> D["Initialize LCD, LED and Buzzer"]
    D --> E["Connect to Wi-Fi"]

    E --> F{"Wi-Fi Connected?"}
    F -->|No| G["Attempt Reconnection"]
    G --> F

    F -->|Yes| H["System Ready"]
    H --> I["Check RFID Card"]

    I --> J{"Card Detected?"}
    J -->|No| I
    J -->|Yes| K["Read RFID UID"]

    K --> L["Identify Card Type and UID Size"]
    L --> M{"Duplicate Within 2 Seconds?"}

    M -->|Yes| N["Ignore Repeated Scan"]
    N --> I

    M -->|No| O["Activate LED and Buzzer"]
    O --> P["Prepare JSON Data"]
    P --> Q["Send HTTP POST Request"]
    Q --> R{"Upload Successful?"}

    R -->|Yes| S["LCD Success + Two Beeps"]
    R -->|No| T["LCD Error + Three Beeps"]

    S --> I
    T --> I
```

---

## ⚙️ Firmware Features

<details>
<summary><b>01. RFID Reader Initialization</b></summary>

The ESP32 initializes the MFRC522 RFID reader through SPI communication.

The reader continuously checks for nearby RFID cards and tags.

When a card is detected, the firmware reads its UID for identification.

</details>

<details>
<summary><b>02. RFID UID Extraction</b></summary>

When an RFID card is detected, the ESP32 extracts its unique identification number.

The firmware also identifies:

- RFID UID.
- Card type.
- UID size.

This information is prepared for transmission to the Flask application.

</details>

<details>
<summary><b>03. LCD Display Management</b></summary>

The 16×2 I2C LCD provides information about:

- Wi-Fi connection status.
- System-ready status.
- RFID card detection.
- Card UID.
- Data transmission status.
- Upload success or failure.

</details>

<details>
<summary><b>04. LED Control Using FreeRTOS Timer</b></summary>

The LED indicator provides visual feedback whenever an RFID card is detected.

The LED automatically turns ON for approximately two seconds and then turns OFF using a FreeRTOS software timer.

This avoids depending on a blocking delay for the LED timeout.

</details>

<details>
<summary><b>05. Active Buzzer Control</b></summary>

The active buzzer generates audio feedback for different system operations.

| Operation | Buzzer Feedback |
|---|---|
| Card Detection | One short beep |
| Successful Upload | Two short beeps |
| Upload Failure | Three short beeps |

</details>

<details>
<summary><b>06. Wi-Fi Connectivity</b></summary>

The ESP32 connects to the configured Wi-Fi network to communicate with the local Flask application.

If the connection is lost, the firmware periodically attempts to reconnect.

</details>

---

## 🔄 RFID Scanning Workflow

The firmware performs the following operations whenever an RFID card is presented.

1. Detects an RFID card using MFRC
