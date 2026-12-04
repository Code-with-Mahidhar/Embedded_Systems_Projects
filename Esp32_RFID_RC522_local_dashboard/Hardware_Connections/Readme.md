# Hardware Connections – ESP32 RFID Monitoring System

### Circuit Design | Hardware Interfacing | ESP32 | RFID | IoT

<p align="center">
  <img src="https://img.shields.io/badge/Controller-ESP32-red?style=for-the-badge&logo=espressif&logoColor=white" />
  <img src="https://img.shields.io/badge/RFID-MFRC522-blue?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Display-16x2%20I2C-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Interface-SPI%20%7C%20I2C-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Project-IoT-brightgreen?style=for-the-badge" />
</p>

<p align="center">
  <b>Hardware Integration and Circuit Documentation for an ESP32-Based RFID Monitoring System</b>
</p>

---

## 📑 Table of Contents

<details open>
<summary><b>Explore Hardware Documentation</b></summary>

- [Overview](#-overview)
- [Hardware Components](#-hardware-components)
- [Hardware Architecture](#-hardware-architecture)
- [Circuit Diagrams](#-circuit-diagrams)
- [Communication Interfaces](#-communication-interfaces)
- [Component Working Principle](#-component-working-principle)
- [Hardware Interfacing](#-hardware-interfacing)
- [Power Supply and Grounding](#-power-supply-and-grounding)
- [Hardware Working Process](#-hardware-working-process)
- [Connection Verification](#-connection-verification)
- [Important Hardware Notes](#-important-hardware-notes)
- [Related Documentation](#-related-documentation)
- [Author](#-author)

</details>

---

## 🔍 Overview

This folder contains the hardware connection diagrams and circuit documentation for the **ESP32 RFID Monitoring System**.

The project integrates an ESP32 DevKit V1 with an MFRC522 RFID reader, 16×2 I2C LCD display, LED indicator, and active buzzer.

The ESP32 acts as the central controller, managing RFID card identification, peripheral communication, and hardware feedback.

The hardware is designed to work with the Arduino firmware and Python Flask application to create an integrated IoT-based RFID monitoring system.

### Hardware Integration Objectives

- Interface an MFRC522 RFID reader with ESP32 using SPI.
- Connect a 16×2 LCD display using I2C.
- Implement LED-based visual feedback.
- Implement buzzer-based audio feedback.
- Establish reliable power and ground connections.
- Integrate all hardware components into a single embedded system.

---

## 🔧 Hardware Components

| S.No | Component | Quantity | Function |
|---|---|---:|---|
| 1 | ESP32 DevKit V1 | 1 | Main microcontroller |
| 2 | MFRC522 RFID Reader | 1 | RFID card and tag detection |
| 3 | RFID Cards / Tags | As required | Identification |
| 4 | 16×2 I2C LCD Display | 1 | System status display |
| 5 | LED Indicator | 1 | Visual feedback |
| 6 | Active Buzzer | 1 | Audio feedback |
| 7 | Jumper Wires | As required | Electrical connections |

---

## 🏗️ Hardware Architecture

The ESP32 serves as the main controller and interfaces with the connected hardware peripherals through different communication protocols.

### Hardware Block Diagram

```mermaid
flowchart TD
    A["ESP32 DevKit V1"]

    A <-->|"SPI Communication"| B["MFRC522 RFID Reader"]
    A <-->|"I2C Communication"| C["16×2 LCD Display"]
    A -->|"GPIO Control"| D["LED Indicator"]
    A -->|"GPIO Control"| E["Active Buzzer"]

    B --> F["RFID Cards and Tags"]
    A --> G["Wi-Fi Communication"]
    G --> H["Python Flask Application"]
```

### Hardware Connection Overview

| ESP32 Interface | Connected Hardware | Function |
|---|---|---|
| SPI | MFRC522 | RFID communication |
| I2C | 16×2 LCD | Display communication |
| GPIO | LED | Visual indication |
| GPIO | Active Buzzer | Audio indication |
| Wi-Fi | Local Computer | Wireless data communication |

---

## 🖼️ Circuit Diagrams

The following diagrams illustrate the hardware architecture and connections used in this project.

### 1. ESP32 RFID Monitoring System – Flowchart

This diagram represents the overall system operation, including RFID detection, processing, hardware feedback, and data communication.

<p align="center">
  <img src="./ESP32%20RFID%20Monitoring%20System%20Flowchart.png" alt="ESP32 RFID Monitoring System Flowchart" width="100%" />
</p>

### 2. ESP32 RFID – RC522, LED, LCD and Buzzer Circuit

This circuit diagram illustrates the hardware interfacing between the ESP32 DevKit V1 and the connected RFID reader, LCD display, LED indicator, and active buzzer.

<p align="center">
  <img src="./esp32-rfid-rc522-led-lcd-buzzer.png" alt="ESP32 RFID RC522 LED LCD Buzzer Circuit Diagram" width="100%" />
</p>

---

## 🔌 Communication Interfaces

The project uses different interfaces for communication between the ESP32 and the connected hardware components.

### 1. SPI – Serial Peripheral Interface

The MFRC522 RFID reader communicates with the ESP32 using SPI.

SPI is used to exchange RFID commands and card identification information.

### 2. I2C – Inter-Integrated Circuit

The 16×2 LCD display communicates with the ESP32 through the I2C interface.

I2C allows the ESP32 to send display information using the SDA and SCL signal lines.

### 3. GPIO – General Purpose Input/Output

GPIO pins are used to control the LED indicator and active buzzer.

These provide visual and audio feedback during RFID operations.

### 4. Wi-Fi Communication

The ESP32 uses its built-in Wi-Fi functionality to transmit RFID information to the Python Flask application running on a local computer.

---

## ⚙️ Component Working Principle

<details>
<summary><b>01. ESP32 DevKit V1 – Main Controller</b></summary>

The ESP32 acts as the central processing unit of the project.

Its responsibilities include:

- Initializing connected hardware.
- Managing RFID reader communication.
- Controlling LCD display output.
- Managing LED and buzzer operations.
- Establishing Wi-Fi connectivity.
- Transmitting RFID information to the Flask application.

</details>

<details>
<summary><b>02. MFRC522 RFID Reader</b></summary>

The MFRC522 is used to read RFID cards and tags.

When a card is placed near the reader, the module communicates with the ESP32 through SPI and provides the card UID for identification.

</details>

<details>
<summary><b>03. 16×2 I2C LCD Display</b></summary>

The LCD displays important system information, including:

- Wi-Fi connection status.
- System-ready status.
- RFID card detection.
- Card UID.
- Data upload status.

</details>

<details>
<summary><b>04. LED Indicator</b></summary>

The LED provides visual feedback when an RFID card is detected.

It turns ON for approximately two seconds and then automatically turns OFF through firmware-controlled timing.

</details>

<details>
<summary><b>05. Active Buzzer</b></summary>

The active buzzer provides audio feedback for different system events.

| Operation | Audio Feedback |
|---|---|
| RFID Card Detection | One short beep |
| Successful Data Upload | Two short beeps |
| Upload Failure | Three short beeps |

</details>

---

## 🔗 Hardware Interfacing

The hardware components are connected to the ESP32 through SPI, I2C, and GPIO interfaces.

### Interface Summary

| Component | Interface | Connection Purpose |
|---|---|---|
| MFRC522 | SPI | RFID data communication |
| LCD Display | I2C | Display control |
| LED | GPIO | Visual indication |
| Active Buzzer | GPIO | Audio indication |

### GPIO Pin Assignments

The exact GPIO assignments must match the Arduino firmware.

Use the following table as a reference template and fill in the actual pin numbers from your `.ino` file.

| Component | Signal | ESP32 GPIO |
|---|---|---|
| MFRC522 | SS / SDA | Verify firmware |
| MFRC522 | SCK | Verify firmware |
| MFRC522 | MOSI | Verify firmware |
| MFRC522 | MISO | Verify firmware |
| MFRC522 | RST | Verify firmware |
| LCD | SDA | Verify firmware |
| LCD | SCL | Verify firmware |
| LED | Control | Verify firmware |
| Active Buzzer | Control | Verify firmware |

---

## ⚡ Power Supply and Grounding

Proper power distribution is important for reliable hardware operation.

### Important Power Considerations

- Verify the operating voltage of each module before connecting it.
- The MFRC522 operates at 3.3V; do not connect its power input to 5V.
- Ensure that the ESP32 and connected peripherals share a common ground.
- Verify the LCD module's supply requirements.
- Use suitable current-limiting resistance for a standard LED.
- Check the buzzer's voltage and current requirements before connecting it directly to an ESP32 GPIO. Use a suitable driver if required.

---

## 🔄 Hardware Working Process

The complete hardware operation follows this sequence:

```mermaid
flowchart TD
    A["Power ON ESP32"] --> B["Initialize Hardware"]
    B --> C["Initialize MFRC522"]
    C --> D["Initialize LCD"]
    D --> E["Initialize LED and Buzzer"]
    E --> F["RFID Reader Checks for Card"]

    F --> G{"Card Detected?"}
    G -->|No| F
    G -->|Yes| H["Read RFID UID"]

    H --> I["ESP32 Processes Card Information"]
    I --> J["LED and Buzzer Feedback"]
    I --> K["Display Information on LCD"]
    I --> L["Send Information Through Wi-Fi"]

    L --> M["Flask Server"]
    M --> N["Upload Status"]
    N --> O["LCD and Buzzer Feedback"]
    O --> F
```

---

## 🧪 Connection Verification

Before powering ON the complete system, verify the hardware connections.

- [ ] ESP32 DevKit V1 is correctly powered.
- [ ] MFRC522 power supply is connected to 3.3V.
- [ ] MFRC522 SPI connections are verified.
- [ ] LCD I2C connections are verified.
- [ ] LCD I2C address is checked.
- [ ] LED polarity and current-limiting resistor are verified.
- [ ] Active buzzer polarity and drive requirements are verified.
- [ ] Common ground connections are established.
- [ ] All GPIO assignments match the firmware.
- [ ] No short circuits are present.

---

## ⚠️ Important Hardware Notes

1. Always verify module voltage requirements before making connections.
2. Do not apply 5V directly to ESP32 GPIO pins.
3. Verify the MFRC522 SPI pin assignments.
4. Check LCD I2C address compatibility.
5. Use appropriate current-limiting and driver circuitry where necessary.
6. Ensure all hardware connections are secure.
7. Cross-check the circuit diagram with the actual Arduino firmware before powering the system.

---

## 📂 Related Project Documentation

| Documentation | Link |
|---|---|
| Main Project Overview | [Main README](../README.md) |
| Arduino Firmware | [Arduino Codes](../Arduino_Codes/) |
| Python Flask Dashboard | [Python Flask Dashboard](../Python_Flask_Dashboard/) |
| Serial Monitor Outputs | [Execution Outputs](../Serial_Monitor_python_Dashboard_Outputs/) |

---

## 👨‍💻 Author

<p align="center">
  <b>Mahidhar Reddy</b><br/>
  Embedded Systems | ESP32 | Arduino | IoT | Hardware Interfacing
  <br/><br/>
  <a href="https://github.com/Code-with-Mahidhar">
    <img src="https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge&logo=github" />
  </a>
</p>

---

<p align="center">
  <i>Developed as part of my self-learning and upskilling journey in Embedded Systems and IoT.</i>
  <br/>
  <b>Designing, Interfacing and Integrating Embedded Hardware Systems.</b>
</p>
