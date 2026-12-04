# ESP32 RFID Monitoring System
### IoT-Based RFID Monitoring with ESP32, Python Flask & SQLite

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-red?style=for-the-badge&logo=espressif&logoColor=white" />
  <img src="https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/Backend-Python-yellow?style=for-the-badge&logo=python&logoColor=black" />
  <img src="https://img.shields.io/badge/Framework-Flask-black?style=for-the-badge&logo=flask&logoColor=white" />
  <img src="https://img.shields.io/badge/Database-SQLite-blue?style=for-the-badge&logo=sqlite&logoColor=white" />
  <img src="https://img.shields.io/badge/Project-IoT-green?style=for-the-badge" />
</p>

<p align="center">
  <b>Embedded Hardware + Wireless Communication + Web Application + Local Database</b>
</p>

---

## 📑 Table of Contents

<details open>
<summary><b>Explore Project Documentation</b></summary>

- [Project Overview](#-project-overview)
- [Project Objectives](#-project-objectives)
- [Hardware Components](#-hardware-components)
- [Technologies Used](#-technologies-used)
- [System Architecture](#-system-architecture)
- [System Working Principle](#-system-working-principle)
- [Key Features](#-key-features)
- [Project Documentation](#-project-documentation)
- [Dashboard Overview](#-dashboard-overview)
- [Database Structure](#-database-structure)
- [Installation and Setup](#-installation-and-setup)
- [Testing and Demonstration](#-testing-and-demonstration)
- [Future Enhancements](#-future-enhancements)
- [Skills Demonstrated](#-skills-demonstrated)
- [Author](#-author)

</details>

---

## 🔍 Project Overview

The **ESP32 RFID Monitoring System** is an IoT-based embedded project developed using ESP32 DevKit V1, MFRC522 RFID Reader, 16×2 I2C LCD, LED indicator, Active Buzzer, Python Flask, and SQLite.

The system identifies RFID cards and tags, transmits scanning information through Wi-Fi, and stores accepted scan records in a locally hosted SQLite database.

A Python Flask web dashboard provides real-time monitoring, scan history, card identification, search functionality, and CSV export.

The project demonstrates the integration of embedded hardware with a locally hosted software application to build a complete IoT monitoring solution.

## 🎯 Project Objectives

- Develop an RFID-based identification system using ESP32.
- Establish SPI communication between ESP32 and MFRC522.
- Integrate LCD, LED, and buzzer for system feedback.
- Implement wireless communication using Wi-Fi.
- Transfer RFID information through HTTP POST requests.
- Develop a Python Flask application to receive and process RFID data.
- Store scanning records using SQLite.
- Build a web dashboard for monitoring and managing RFID records.
- Implement duplicate scan prevention.

---

## 🔧 Hardware Components

| S.No | Component | Description |
|---|---|---|
| 1 | ESP32 DevKit V1 | Main microcontroller |
| 2 | MFRC522 RFID Reader | RFID card and tag identification |
| 3 | RFID Cards and Tags | Identification devices |
| 4 | 16×2 I2C LCD Display | System status and scan information |
| 5 | LED Indicator | Visual feedback |
| 6 | Active Buzzer | Audio feedback |
| 7 | Jumper Wires | Hardware connections |

## 💻 Technologies Used

| Technology | Purpose |
|---|---|
| ESP32 | Embedded controller |
| Arduino IDE | Firmware development |
| Embedded C++ | Microcontroller programming |
| SPI | RFID communication |
| I2C | LCD communication |
| Wi-Fi | Wireless connectivity |
| HTTP POST | Data transmission |
| JSON | Data exchange |
| Python | Backend programming |
| Flask | Web application framework |
| HTML, CSS | Dashboard interface |
| JavaScript | Dynamic dashboard updates |
| SQLite3 | Local database management |

---

## 🏗️ System Architecture

The system is divided into five major layers:

1. **Hardware Layer:** RFID reader, ESP32, LCD, LED and buzzer.
2. **Communication Layer:** Wi-Fi, HTTP POST and JSON.
3. **Backend Layer:** Python Flask application.
4. **Database Layer:** SQLite local storage.
5. **Presentation Layer:** Web-based RFID monitoring dashboard.

### System Workflow

```mermaid
flowchart TD
    A["RFID Card / Tag"] --> B["MFRC522 RFID Reader"]
    B --> C["ESP32 DevKit V1"]

    C --> D["Read UID and Identify Card"]
    D --> E["LCD + LED + Buzzer"]

    D --> F["Prepare JSON Data"]
    F --> G["Wi-Fi Communication"]
    G --> H["HTTP POST /api/scan"]

    H --> I["Python Flask Server"]
    I --> J["Validate RFID Information"]
    J --> K["SQLite Database"]

    K --> L["Python Flask Dashboard"]
    L --> M["Live Scan Statistics"]
    L --> N["RFID Scan History"]
    L --> O["Search and CSV Export"]
```

---

## ⚙️ System Working Principle

<details>
<summary><b>01. Hardware Initialization</b></summary>

The ESP32 initializes the connected RFID reader, LCD display, LED indicator, active buzzer and Wi-Fi connection.

</details>

<details>
<summary><b>02. RFID Card Detection</b></summary>

The MFRC522 continuously checks for RFID cards and tags.

When a card is detected, the ESP32 extracts:

- RFID UID
- Card type
- UID size

</details>

<details>
<summary><b>03. Hardware Feedback</b></summary>

- LED turns ON for approximately two seconds.
- Buzzer generates a short beep.
- LCD displays card detection information.

The LED operation is controlled using a FreeRTOS software timer.

</details>

<details>
<summary><b>04. Wi-Fi and HTTP Communication</b></summary>

The ESP32 prepares the RFID information in JSON format and sends it to the Flask application using an HTTP POST request.

API endpoint:

`/api/scan`

</details>

<details>
<summary><b>05. Backend Processing and Database Storage</b></summary>

The Flask application receives and validates the RFID information.

Accepted scanning records are stored in the SQLite database.

</details>

<details>
<summary><b>06. Dashboard Monitoring</b></summary>

The dashboard displays updated scanning information, total scans, unique cards, latest scan and permanent scan history.

Users can also search records and export scan history as CSV.

</details>

---

## ✨ Key Features

| Feature | Description |
|---|---|
| RFID Identification | Reads unique RFID card identifiers |
| Card Classification | Identifies card type and UID size |
| Wi-Fi Connectivity | Connects ESP32 with the local server |
| LCD Monitoring | Displays system and scanning
