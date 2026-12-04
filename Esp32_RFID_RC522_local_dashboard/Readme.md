# ESP32 RFID Monitoring System – IoT-Based Local Dashboard

## Project Overview

The ESP32 RFID Monitoring System is an IoT-based embedded project developed using ESP32 DevKit V1, MFRC522 RFID Reader, 16×2 I2C LCD, LED indicator, Active Buzzer, Python Flask, and SQLite.

The system identifies RFID cards and tags, transmits scanning information through Wi-Fi, and stores accepted scan records in a locally hosted SQLite database.

A Python Flask web dashboard provides real-time monitoring, scan history, card identification, search functionality, and CSV export.

## Hardware Components

- ESP32 DevKit V1
- MFRC522 RFID Reader
- RFID Cards and Tags
- 16×2 I2C LCD Display
- LED Indicator
- Active Buzzer
- Jumper Wires

## Technologies Used

- Arduino IDE and Embedded C++
- ESP32
- SPI Communication
- I2C Communication
- Wi-Fi
- HTTP POST and REST API
- JSON
- Python
- Flask
- HTML, CSS and JavaScript
- SQLite3

## System Features

- RFID UID identification
- Card type and UID size detection
- Wireless ESP32-to-Flask communication
- LCD status monitoring
- LED and buzzer indications
- Two-second duplicate scan cooldown
- Automatic Wi-Fi reconnection
- Local SQLite database storage
- Live dashboard updates every 1.5 seconds
- RFID search functionality
- CSV scan history export

## System Architecture

1. **Hardware:** ESP32 communicates with the RC522 RFID reader, LCD, LED, and buzzer.
2. **Communication:** ESP32 sends RFID information in JSON format through Wi-Fi using HTTP POST.
3. **Backend:** Python Flask receives and validates the RFID information.
4. **Database:** SQLite stores accepted scanning records.
5. **Dashboard:** The web application displays scan statistics and history.

## Project Directory

| Folder | Description |
|---|---|
| Arduino_Codes | ESP32 embedded firmware |
| Hardware_Connections | Circuit diagrams and hardware wiring |
| Python_Flask_Dashboard | Python Flask application and web dashboard |
| Serial_Monitor_python_Dashboard_Outputs | Serial monitor and dashboard output screenshots |

## Dashboard Access

Run the Flask application on your computer and access:

`http://localhost:5000`

The ESP32 must use the computer's reachable local network IP address to communicate with the Flask server.

## Database

- Database: SQLite3
- Database file: `rfid_scans.db`
- Table: `scans`

The database maintains accepted RFID scan records locally without requiring cloud deployment.

## Project Demonstration

The demonstration covers hardware interfacing, RFID scanning, Wi-Fi communication, Flask integration, database storage, live dashboard updates, duplicate scan prevention, and CSV export.

## Author

**Mahidhar Reddy**

GitHub: https://github.com/Code-with-Mahidhar

*Developed as part of my self-learning and upskilling journey in Embedded Systems and IoT.*
