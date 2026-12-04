# 🔧 Arduino Firmware – ESP32 RFID Monitoring System

\<p align="center">
&#x20; \<img src="[https://img.shields.io/badge/Platform-ESP32-red?style=for-the-badge&logo=espressif&logoColor=white](https://img.shields.io/badge/Platform-ESP32-red?style=for-the-badge\&logo=espressif\&logoColor=white)" />
&#x20; \<img src="[https://img.shields.io/badge/Language-Embedded%20C%2B%2B-blue?style=for-the-badge&logo=cplusplus&logoColor=white](https://img.shields.io/badge/Language-Embedded%20C%2B%2B-blue?style=for-the-badge\&logo=cplusplus\&logoColor=white)" />
&#x20; \<img src="[https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white](https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge\&logo=arduino\&logoColor=white)" />
&#x20; \<img src="[https://img.shields.io/badge/Communication-Wi--Fi-green?style=for-the-badge&logo=wifi&logoColor=white](https://img.shields.io/badge/Communication-Wi--Fi-green?style=for-the-badge\&logo=wifi\&logoColor=white)" />
&#x20; \<img src="[https://img.shields.io/badge/Protocol-HTTP%20%2F%20JSON-orange?style=for-the-badge](https://img.shields.io/badge/Protocol-HTTP%20%2F%20JSON-orange?style=for-the-badge)" />
\</p>

\<p align="center">
&#x20; \<b>ESP32 Firmware Development | RFID Interfacing | Wireless Communication | Hardware Control\</b>
\</p>

---

## 📑 Table of Contents

\<details open>
\<summary>\<b>📂 Explore Firmware Documentation\</b>\</summary>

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
- [Project Structure](#-project-structure)
- [Related Project Documentation](#-related-project-documentation)
- [Author](#-author)

\</details>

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

| S.No | Hardware Component  | Interface       | Function                 |
| ---- | ------------------- | --------------- | ------------------------ |
| 1    | ESP32 DevKit V1     | Main Controller | System control           |
| 2    | MFRC522 RFID Reader | SPI             | RFID card identification |
| 3    | 16×2 I2C LCD        | I2C             | Status and UID display   |
| 4    | LED Indicator       | GPIO            | Visual feedback          |
| 5    | Active Buzzer       | GPIO            | Audio feedback           |

### Communication Interfaces

| Interface | Purpose                                  |
| --------- | ---------------------------------------- |
| SPI       | Communication between ESP32 and MFRC522  |
| I2C       | Communication between ESP32 and LCD      |
| GPIO      | LED and buzzer control                   |
| Wi-Fi     | Wireless communication with Flask server |
| HTTP      | RFID data transmission                   |
| JSON      | Structured data exchange                 |

For exact GPIO assignments and wiring details, refer to the [Hardware Connections](../Hardware_Connections/) documentation.

---

## 🧰 Software and Libraries

### Development Environment

| Software / Technology | Purpose                            |
| --------------------- | ---------------------------------- |
| Arduino IDE           | Firmware development and uploading |
| ESP32 Board Package   | ESP32 compilation and programming  |
| Embedded C++          | Firmware implementation            |
| FreeRTOS              | Software timer management          |
| SPI                   | RFID communication                 |
| Wire / I2C            | LCD communication                  |
| WiFi                  | Wireless connectivity              |
| HTTPClient            | HTTP communication                 |
| ArduinoJson (if used) | JSON data handling                 |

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

\<details>
\<summary>\<b>01. RFID Reader Initialization\</b>\</summary>

The ESP32 initializes the MFRC522 RFID reader through SPI communication.

The reader continuously checks for nearby RFID cards and tags.

When a card is detected, the firmware reads its UID for identification.

\</details>

\<details>
\<summary>\<b>02. RFID UID Extraction\</b>\</summary>

When an RFID card is detected, the ESP32 extracts its unique identification number.

The firmware also identifies:

- RFID UID.
- Card type.
- UID size.

This information is prepared for transmission to the Flask application.

\</details>

\<details>
\<summary>\<b>03. LCD Display Management\</b>\</summary>

The 16×2 I2C LCD provides information about:

- Wi-Fi connection status.
- System-ready status.
- RFID card detection.
- Card UID.
- Data transmission status.
- Upload success or failure.

\</details>

\<details>
\<summary>\<b>04. LED Control Using FreeRTOS Timer\</b>\</summary>

The LED indicator provides visual feedback whenever an RFID card is detected.

The LED automatically turns ON for approximately two seconds and then turns OFF using a FreeRTOS software timer.

This avoids depending on a blocking delay for the LED timeout.

\</details>

\<details>
\<summary>\<b>05. Active Buzzer Control\</b>\</summary>

The active buzzer generates audio feedback for different system operations.

| Operation         | Buzzer Feedback   |
| ----------------- | ----------------- |
| Card Detection    | One short beep    |
| Successful Upload | Two short beeps   |
| Upload Failure    | Three short beeps |

\</details>

\<details>
\<summary>\<b>06. Wi-Fi Connectivity\</b>\</summary>

The ESP32 connects to the configured Wi-Fi network to communicate with the local Flask application.

If the connection is lost, the firmware periodically attempts to reconnect.

\</details>

---

## 🔄 RFID Scanning Workflow

The firmware performs the following operations whenever an RFID card is presented.

1. Detects an RFID card using the MFRC522 reader.
2. Reads the card's unique identification number (UID).
3. Identifies the card type and UID size.
4. Checks whether the card was scanned recently.
5. Activates the LED and buzzer feedback.
6. Prepares the RFID information in JSON format.
7. Sends the information to the Flask application using an HTTP POST request.
8. Receives and checks the server response.
9. Displays the upload result on the LCD.
10. Generates the corresponding buzzer feedback.
11. Returns to the RFID scanning loop.

---

## 🔔 Hardware Feedback System

The firmware uses an LED, active buzzer, and LCD to provide real-time feedback during system operation.

### Feedback Summary

| Hardware | Function            | Feedback                                           |
| -------- | ------------------- | -------------------------------------------------- |
| LED      | Visual indication   | Turns ON temporarily during card detection         |
| Buzzer   | Audio indication    | Different beep patterns for scan and upload status |
| LCD      | Information display | Shows system status, UID, and upload result        |

### LED Operation

- LED turns ON during RFID card detection.
- A FreeRTOS software timer controls the ON duration.
- LED automatically turns OFF after approximately two seconds.

### Buzzer Operation

- One beep indicates card detection.
- Two beeps indicate successful upload.
- Three beeps indicate upload failure.

---

## 📡 Wi-Fi and Flask Communication

The ESP32 communicates with the Python Flask application through a local Wi-Fi network.

### Communication Configuration

| Parameter     | Configuration                  |
| ------------- | ------------------------------ |
| Communication | Wi-Fi                          |
| Protocol      | HTTP                           |
| HTTP Method   | POST                           |
| Endpoint      | `/api/scan`                    |
| Data Format   | JSON                           |
| Server        | Local Python Flask application |

### Data Transmission Workflow

```mermaid
sequenceDiagram
    participant RFID as RC522 Reader
    participant ESP as ESP32
    participant WIFI as Wi-Fi Network
    participant FLASK as Python Flask
    participant DB as SQLite Database

    RFID->>ESP: RFID Card Detected
    ESP->>ESP: Read UID and Card Details
    ESP->>ESP: Prepare JSON Data
    ESP->>WIFI: Send HTTP POST
    WIFI->>FLASK: Forward Request
    FLASK->>FLASK: Process JSON Data
    FLASK->>DB: Store Accepted Record
    DB-->>FLASK: Storage Result
    FLASK-->>ESP: HTTP Response
    ESP->>ESP: Display Upload Status
```

### Example RFID JSON Structure

The following illustrates the data structure used for communication. Confirm the actual field names against your firmware and Flask API.

```json
{
  "uid": "A1B2C3D4",
  "card_type": "MIFARE 1KB",
  "uid_size": 4,
  "device": "ESP32_RFID_01"
}
```

### Important Network Configuration

The ESP32 must use the computer's local IPv4 address to communicate with Flask.

Example:

```text
http://192.168.1.100:5000/api/scan
```

Replace `192.168.1.100` with the actual IPv4 address of the computer running Flask.

Do not use `localhost` or `127.0.0.1` in the ESP32 firmware for this connection.

---

## ⏱️ Duplicate Scan Prevention

The firmware implements duplicate scan prevention to avoid repeatedly processing the same RFID card within a short time interval.

### Duplicate Detection Logic

- Reads the RFID card UID.
- Compares the UID with the previously scanned card.
- Checks the elapsed time since the previous scan.
- Ignores a repeated scan within the configured two-second interval.
- Allows the card to be processed again after the interval.

### Workflow

```mermaid
flowchart TD
    A["RFID Card Detected"] --> B["Read UID"]
    B --> C["Compare with Previous UID"]
    C --> D{"Same UID Within 2 Seconds?"}
    D -->|Yes| E["Ignore Duplicate"]
    D -->|No| F["Process RFID Scan"]
    F --> G["Transmit Data to Flask"]
    E --> H["Continue Scanning"]
    G --> H
```

---

## ⚙️ Configuration

Before uploading the firmware, verify the following configuration values in the Arduino source file.

| Configuration      | Description                         |
| ------------------ | ----------------------------------- |
| Wi-Fi SSID         | Local wireless network name         |
| Wi-Fi Password     | Network password                    |
| Flask Server IP    | Computer's local IPv4 address       |
| Flask Port         | Flask application port              |
| API Endpoint       | `/api/scan`                         |
| RFID SS Pin        | MFRC522 chip-select pin             |
| RFID RST Pin       | MFRC522 reset pin                   |
| LCD I2C Address    | I2C address of the LCD module       |
| LED Pin            | LED GPIO assignment                 |
| Buzzer Pin         | Active buzzer GPIO assignment       |
| Duplicate Interval | Two-second scan prevention interval |

**Security:** Do not publish real Wi-Fi credentials or private network details in a public GitHub repository. Use placeholders or a local configuration file excluded through `.gitignore`.

---

## 🚀 Installation and Upload

\<details open>
\<summary>\<b>Step 1 – Install Arduino IDE\</b>\</summary>

Install Arduino IDE on your computer.

\</details>

\<details>
\<summary>\<b>Step 2 – Install ESP32 Board Package\</b>\</summary>

Open Arduino IDE and install the ESP32 board package through Boards Manager.

\</details>

\<details>
\<summary>\<b>Step 3 – Install Required Libraries\</b>\</summary>

Install the libraries required by the firmware, such as:

- MFRC522.
- LiquidCrystal_I2C.
- WiFi.
- HTTPClient.
- ArduinoJson, if used.

The exact external libraries depend on the `.ino` source file.

\</details>

\<details>
\<summary>\<b>Step 4 – Open the Arduino Firmware\</b>\</summary>

Open the `.ino` firmware file from the `Arduino_Codes` folder.

\</details>

\<details>
\<summary>\<b>Step 5 – Configure the Board\</b>\</summary>

Select the appropriate ESP32 development board and COM port in Arduino IDE.

\</details>

\<details>
\<summary>\<b>Step 6 – Configure Wi-Fi and Flask Server\</b>\</summary>

Update the Wi-Fi credentials and Flask server address in the firmware configuration.

\</details>

\<details>
\<summary>\<b>Step 7 – Compile and Upload\</b>\</summary>

Compile the firmware and upload it to the ESP32 board.

\</details>

\<details>
\<summary>\<b>Step 8 – Open Serial Monitor\</b>\</summary>

Open the Arduino IDE Serial Monitor and select the baud rate configured in the firmware.

Verify the initialization messages, RFID detection, Wi-Fi connection, and HTTP communication output.

\</details>

---

## 🧪 Testing and Verification

Use the GitHub checkboxes below to track the firmware testing process.

- [ ] ESP32 board detected by Arduino IDE.
- [ ] Firmware compiles successfully.
- [ ] Firmware uploads successfully.
- [ ] RFID reader initializes successfully.
- [ ] LCD initializes successfully.
- [ ] Wi-Fi connection established.
- [ ] RFID card detection verified.
- [ ] UID extraction verified.
- [ ] Card type identification verified.
- [ ] UID size identification verified.
- [ ] LED feedback verified.
- [ ] Buzzer feedback verified.
- [ ] Duplicate scan prevention verified.
- [ ] JSON data prepared correctly.
- [ ] HTTP POST request transmitted.
- [ ] Flask server receives RFID information.
- [ ] Successful upload feedback verified.
- [ ] Failed upload feedback verified.

---

## 🛠️ Troubleshooting

\<details>
\<summary>\<b>❌ RFID reader is not detected\</b>\</summary>

- Verify MFRC522 wiring.
- Check SPI pin assignments.
- Verify the RFID reader power supply.
- Check the chip-select and reset connections.
- Confirm the MFRC522 library installation.

\</details>

\<details>
\<summary>\<b>📟 LCD is not displaying information\</b>\</summary>

- Verify SDA and SCL connections.
- Check the LCD I2C address.
- Verify the LCD power supply.
- Check the I2C library configuration.

\</details>

\<details>
\<summary>\<b>📡 ESP32 is not connecting to Wi-Fi\</b>\</summary>

- Verify Wi-Fi SSID and password.
- Check network availability.
- Confirm the ESP32 is within Wi-Fi range.
- Check the Serial Monitor for connection messages.

\</details>

\<details>
\<summary>\<b>🌐 Flask server is not receiving RFID data\</b>\</summary>

- Verify the computer's local IPv4 address.
- Check the Flask server IP configured in the firmware.
- Verify the API endpoint and port.
- Ensure both devices can communicate over the local network.
- Check Windows Firewall settings.
- Confirm that Flask is listening on a network-accessible interface.

\</details>

\<details>
\<summary>\<b>🔔 LED or buzzer is not working\</b>\</summary>

- Verify GPIO assignments.
- Check wiring and power connections.
- Confirm the LED polarity.
- Verify the active buzzer type and control logic.
- Check the firmware output for timer or GPIO-related errors.

\</details>

---

## 📁 Project Structure

```text
ESP32S3-RFID-Local-Dashboard/
│
├── README.md
│
├── Arduino_Codes/
│   ├── README.md
│   └── ESP32_RFID_Firmware.ino
│
├── Hardware_Connections/
│   └── README.md
│
├── Python_Flask_Dashboard/
│   ├── README.md
│   ├── app.py
│   ├── requirements.txt
│   ├── templates/
│   │   └── index.html
│   └── static/
│       ├── css/
│       └── js/
│
└── Serial_Monitor_python_Dashboard_Outputs/
    └── README.md
```

*This is an illustrative project structure. Keep the actual firmware filename and folder names consistent with your GitHub repository.*

---

## 🔗 Related Project Documentation

| Project Module   | Documentation                                                                       |
| ---------------- | ----------------------------------------------------------------------------------- |
| Main Project     | [Project Overview](../README.md)                                                    |
| Hardware Design  | [Hardware Connections](../Hardware_Connections/)                                    |
| Python Backend   | [Python Flask Dashboard](../Python_Flask_Dashboard/)                                |
| Testing Evidence | [Serial Monitor and Dashboard Outputs](../Serial_Monitor_python_Dashboard_Outputs/) |

---

## 👨‍💻 Author

\<p align="center">   \<b>Mahidhar Reddy\</b>\<br/>   Embedded Systems | ESP32 | RFID | Embedded C++ | Python | IoT   \<br/>\<br/>   \<a href="[https://github.com/Code-with-Mahidhar](https://github.com/Code-with-Mahidhar)">     \<img src="[https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge&logo=github](https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge\&logo=github)" />   \</a> \</p>

\<p align="center">   \<i>Developed as part of my self-learning and upskilling journey in Embedded Systems and IoT.\</i>\<br/>   \<b>Connecting Embedded Hardware with Python-Based Web Applications.\</b> \</p>
