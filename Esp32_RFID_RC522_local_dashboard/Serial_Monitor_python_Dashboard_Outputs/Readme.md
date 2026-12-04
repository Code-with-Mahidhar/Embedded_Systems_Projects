

# 📊 ESP32 RFID – Serial Monitor and Python Dashboard Outputs

\<p align="center">
&#x20; \<img src="[https://img.shields.io/badge/ESP32-Serial%20Monitor-red?style=for-the-badge&logo=espressif](https://img.shields.io/badge/ESP32-Serial%20Monitor-red?style=for-the-badge\&logo=espressif)" />
&#x20; \<img src="[https://img.shields.io/badge/Python-Flask%20Dashboard-yellow?style=for-the-badge&logo=python](https://img.shields.io/badge/Python-Flask%20Dashboard-yellow?style=for-the-badge\&logo=python)" />
&#x20; \<img src="[https://img.shields.io/badge/Database-SQLite-blue?style=for-the-badge&logo=sqlite](https://img.shields.io/badge/Database-SQLite-blue?style=for-the-badge\&logo=sqlite)" />
&#x20; \<img src="[https://img.shields.io/badge/Testing-Execution%20Evidence-green?style=for-the-badge](https://img.shields.io/badge/Testing-Execution%20Evidence-green?style=for-the-badge)" />
\</p>

\<p align="center">
&#x20; \<b>ESP32 Execution Logs | RFID Detection | Flask Dashboard | Database Verification\</b>
\</p>

---

## 🧭 Documentation Navigator

\<details open>
\<summary>\<b>📂 Click to Explore the Documentation\</b>\</summary>

| Section                                                   | Description           |
| --------------------------------------------------------- | --------------------- |
| [Overview](#-overview)                                    | Folder purpose        |
| [ESP32 Serial Monitor](#-esp32-serial-monitor-output)     | Firmware execution    |
| [Python Flask Dashboard](#-python-flask-dashboard-output) | Dashboard results     |
| [Database Output](#-sqlite-database-output)               | Stored RFID records   |
| [Search and CSV Export](#-search-and-csv-export)          | Data management       |
| [Testing and Verification](#-testing-and-verification)    | Test scenarios        |
| [Screenshot Gallery](#-screenshot-gallery)                | Execution screenshots |
| [Project Workflow](#-complete-system-workflow)            | End-to-end operation  |
| [Author](#-author)                                        | Project information   |

\</details>

---

## 🔍 Overview

This folder contains the execution outputs and screenshots captured during the development and testing of the **ESP32 RFID Monitoring System**.

It demonstrates the integration between:

- ESP32 embedded firmware.
- RC522 RFID reader.
- Wi-Fi communication.
- Python Flask backend.
- SQLite local database.
- Web-based RFID monitoring dashboard.

The captured outputs provide visual evidence of RFID card detection, UID identification, wireless data transmission, database storage, and dashboard updates.

---

## 📟 ESP32 Serial Monitor Output

\<details open>
\<summary>\<b>🔌 View ESP32 Serial Monitor Documentation\</b>\</summary>

The Arduino IDE Serial Monitor is used to observe the ESP32 firmware execution and debugging information.

### Operations Monitored

| Operation               | Description                             |
| ----------------------- | --------------------------------------- |
| ESP32 Initialization    | Startup and firmware initialization     |
| RFID Reader Detection   | RC522 reader initialization             |
| Wi-Fi Connection        | Wireless network connection status      |
| RFID Card Detection     | Detecting a presented RFID card         |
| UID Extraction          | Reading the RFID card UID               |
| Card Information        | Displaying card details                 |
| HTTP Communication      | Sending information to Flask            |
| Upload Status           | Monitoring successful or failed uploads |
| Duplicate Scan Handling | Observing duplicate scan prevention     |

### Serial Monitor Screenshot



*ESP32 serial output showing firmware execution and RFID communication.*

\</details>

---

## 🖥️ Python Flask Dashboard Output

\<details open>
\<summary>\<b>📊 View Dashboard Output Documentation\</b>\</summary>

The Python Flask dashboard displays RFID scanning information received from the ESP32.

### Dashboard Information

| Dashboard Component | Description                       |
| ------------------- | --------------------------------- |
| Total Scans         | Total accepted RFID scan records  |
| Unique Cards        | Number of distinct RFID card UIDs |
| Latest Scan         | Most recent accepted scan         |
| RFID UID            | Unique card identification        |
| Card Type           | Detected RFID card type           |
| UID Size            | RFID UID length                   |
| Device              | ESP32 device identification       |
| Timestamp           | Date and time of scanning         |

### Dashboard Screenshot



*Web dashboard displaying RFID scanning information.*

\</details>

---

## 🗄️ SQLite Database Output

\<details>
\<summary>\<b>💾 View Database Output Documentation\</b>\</summary>

Accepted RFID scanning records are stored in the local SQLite database.

**Database file:** `rfid_scans.db`

**Database table:** `scans`

### Stored Database Fields

| Column       | Description                 |
| ------------ | --------------------------- |
| `id`         | Unique database record ID   |
| `uid`        | RFID card UID               |
| `card_type`  | RFID card type              |
| `uid_size`   | UID length                  |
| `device`     | ESP32 device identification |
| `scanned_at` | Scanning timestamp          |

### Database Screenshot



*SQLite database records captured during project testing.*

\</details>

---

## 🔎 Search and CSV Export

\<details>
\<summary>\<b>📥 View Search and Export Documentation\</b>\</summary>

The dashboard provides search functionality for locating RFID records and CSV export functionality for downloading scanning history.

### Search Functionality

Users can search scanning records using:

- RFID card UID.
- RFID card type.

### CSV Export

The scanning history can be exported into CSV format for further review using spreadsheet applications such as Microsoft Excel.

### Search and Export Screenshot



*Dashboard search and CSV export functionality.*

\</details>

---

## 🧪 Testing and Verification

The following operations are demonstrated through the captured execution outputs.

\<details open>
\<summary>\<b>✅ System Testing Checklist\</b>\</summary>

- [ ] ESP32 startup and initialization.
- [ ] RFID reader detection.
- [ ] Wi-Fi connectivity.
- [ ] RFID card detection.
- [ ] RFID UID identification.
- [ ] HTTP data transmission.
- [ ] Flask server data reception.
- [ ] SQLite database storage.
- [ ] Dashboard statistics update.
- [ ] Scan history display.
- [ ] Duplicate scan prevention.
- [ ] Search functionality.
- [ ] CSV export functionality.

\</details>

---

## 🔄 Complete System Workflow

The following diagram illustrates the complete data flow from RFID card detection to dashboard visualization.

```mermaid
flowchart TD
    A["RFID Card / Tag"]
    B["RC522 RFID Reader"]
    C["ESP32 Firmware"]
    D["Wi-Fi Communication"]
    E["Python Flask API"]
    F["JSON Processing"]
    G[("SQLite Database")]
    H["Python Dashboard"]
    I["Search and CSV Export"]

    A --> B
    B --> C
    C --> D
    D --> E
    E --> F
    F --> G
    G --> H
    H --> I
```

### Data Processing Sequence

1. An RFID card is presented to the RC522 reader.
2. ESP32 reads the card UID and information.
3. ESP32 transmits the data through Wi-Fi.
4. Flask receives and processes the HTTP request.
5. Accepted RFID information is stored in SQLite.
6. The dashboard retrieves and displays the updated records.
7. Users can search and export the scanning history.

---

## 🖼️ Screenshot Gallery

\<details open>
\<summary>\<b>📸 Expand to View All Project Execution Evidence\</b>\</summary>

| Screenshot | Description                                   |
| ---------- | --------------------------------------------- |
|            | **ESP32 Serial Monitor** – Firmware execution |
|            | **Flask Dashboard** – RFID monitoring         |
|            | **SQLite Database** – Stored scan records     |
|            | **Search and CSV Export** – Data management   |

\</details>

---

## 🎯 Project Objective

The purpose of this documentation is to maintain the execution results and demonstrate the successful integration of embedded hardware, wireless communication, backend processing, and database storage.

These outputs help verify the complete RFID monitoring workflow, from card detection on the ESP32 to record visualization through the local Python Flask dashboard.

---

## 🔗 Related Project Documentation

| Project Module  | Documentation                                        |
| --------------- | ---------------------------------------------------- |
| Main Project    | [Project Overview](../README.md)                     |
| ESP32 Firmware  | [Arduino Codes](../Arduino_Codes/)                   |
| Hardware Design | [Hardware Connections](../Hardware_Connections/)     |
| Python Backend  | [Python Flask Dashboard](../Python_Flask_Dashboard/) |

---

## 👨‍💻 Author

\<p align="center">   \<b>Mahidhar Reddy\</b>\<br/>   Embedded Systems | ESP32 | RFID | Python | Flask | IoT   \<br/>\<br/>   \<a href="[https://github.com/Code-with-Mahidhar](https://github.com/Code-with-Mahidhar)">     \<img src="[https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge&logo=github](https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge\&logo=github)" />   \</a> \</p>

\<p align="center">   \<i>Developed as part of my self-learning and upskilling journey in Embedded Systems and IoT.\</i>\<br/>   \<b>From Embedded Hardware Execution to Web-Based Monitoring.\</b> \</p>
