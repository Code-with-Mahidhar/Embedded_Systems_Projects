# 📊 ESP32 RFID – Serial Monitor and Python Dashboard Outputs

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-Serial_Monitor-red?style=for-the-badge&logo=espressif" />
  <img src="https://img.shields.io/badge/Python-Flask_Dashboard-yellow?style=for-the-badge&logo=python" />
  <img src="https://img.shields.io/badge/Database-SQLite-blue?style=for-the-badge&logo=sqlite" />
  <img src="https://img.shields.io/badge/Testing-Execution_Evidence-green?style=for-the-badge" />
</p>

<p align="center">
  <b>RFID Detection | ESP32 Execution Logs | Web Dashboard | Database Verification</b>
</p>

---

## 🧭 Documentation Navigator

<details open>
<summary><b>📂 Click here to explore the project outputs</b></summary>

1. [Project Overview](#-project-overview)
2. [ESP32 Serial Monitor](#-1-esp32-serial-monitor-output)
3. [Python Flask Dashboard](#-2-python-flask-dashboard-output)
4. [SQLite Database](#-3-sqlite-database-output)
5. [Search and CSV Export](#-4-search-and-csv-export)
6. [System Workflow](#-complete-system-workflow)
7. [Testing Checklist](#-testing-and-verification)
8. [Screenshot Gallery](#-execution-screenshot-gallery)
9. [Related Documentation](#-related-project-documentation)

</details>

---

## 🔍 Project Overview

This folder contains the execution outputs and screenshots captured during the development and testing of the **ESP32 RFID Monitoring System**.

It demonstrates the integration of:

- ESP32 embedded firmware
- RC522 RFID reader
- Wi-Fi communication
- Python Flask backend
- SQLite local database
- Web-based RFID monitoring dashboard

The screenshots provide visual evidence of RFID card detection, UID identification, wireless data transmission, database storage, and dashboard updates.

---

## 📟 1. ESP32 Serial Monitor Output

<details open>
<summary><b>🔌 Click to view Serial Monitor details</b></summary>

The Arduino IDE Serial Monitor is used to observe ESP32 firmware execution and debugging information.

### Operations Monitored

| Operation | Description |
|---|---|
| ESP32 Initialization | Startup and firmware initialization |
| RFID Reader Detection | RC522 reader initialization |
| Wi-Fi Connection | Wireless network connection status |
| RFID Card Detection | Detecting a presented RFID card |
| UID Extraction | Reading the RFID card UID |
| Card Information | Displaying card details |
| HTTP Communication | Sending information to Flask |
| Upload Status | Successful or failed upload information |
| Duplicate Scan Handling | Duplicate scan prevention |

### Serial Monitor Screenshot

![ESP32 Serial Monitor Output](./ESP32_Serial_Monitor_Output.png)

*ESP32 serial output showing firmware execution and RFID communication.*

</details>

---

## 🖥️ 2. Python Flask Dashboard Output

<details open>
<summary><b>📊 Click to view Dashboard details</b></summary>

The Python Flask dashboard displays RFID scanning information received from the ESP32.

### Dashboard Information

| Component | Description |
|---|---|
| Total Scans | Total accepted RFID scan records |
| Unique Cards | Number of distinct RFID card UIDs |
| Latest Scan | Most recent accepted scan |
| RFID UID | Unique card identification |
| Card Type | Detected RFID card type |
| UID Size | RFID UID length |
| Device | ESP32 device identification |
| Timestamp | Date and time of scanning |

### Dashboard Screenshot

![Python Flask Dashboard Output](./Python_Flask_Dashboard_Output.png)

*Web dashboard displaying RFID scanning information.*

</details>

---

## 🗄️ 3. SQLite Database Output

<details>
<summary><b>💾 Click to view Database details</b></summary>

Accepted RFID scanning records are stored in the local SQLite database.

| Property | Value |
|---|---|
| Database File | `rfid_scans.db` |
| Database Table | `scans` |
| Database Engine | SQLite3 |
| Storage | Local computer |

### Stored Database Fields

| Column | Description |
|---|---|
| `id` | Unique database record ID |
| `uid` | RFID card UID |
| `card_type` | RFID card type |
| `uid_size` | UID length |
| `device` | ESP32 device identification |
| `scanned_at` | Scanning timestamp |

### Database Screenshot

![SQLite Database Output](./SQLite_Database_Output.png)

*SQLite database records captured during project testing.*

</details>

---

## 🔎 4. Search and CSV Export

<details>
<summary><b>📥 Click to view Search and Export details</b></summary>

The dashboard provides search functionality for locating RFID records and CSV export functionality for downloading scanning history.

### Search Functionality

Users can search scanning records using:

- RFID card UID
- RFID card type

### CSV Export

The scanning history can be exported into CSV format for further review using spreadsheet applications such as Microsoft Excel.

### Search and Export Screenshot

![Search and CSV Export Output](./Search_and_CSV_Export_Output.png)

*Dashboard search and CSV export functionality.*

</details>

---

## 🔄 Complete System Workflow

The following diagram illustrates the complete data flow from RFID card detection to dashboard visualization.

```mermaid
flowchart TD
    A["RFID Card / Tag"] --> B["RC522 RFID Reader"]
    B --> C["ESP32 Firmware"]
    C --> D["Wi-Fi Communication"]
    D --> E["Python Flask API"]
    E --> F["JSON Processing"]
    F --> G[("SQLite Database")]
    G --> H["Python Dashboard"]
    H --> I["Search and CSV Export"]
```

### Data Processing Sequence

1. An RFID card is presented to the RC522 reader.
2. ESP32 reads the card UID and information.
3. ESP32 transmits the data through Wi-Fi.
4. Flask receives and processes the HTTP request.
5. Accepted RFID information is stored in SQLite.
6. The dashboard retrieves and displays updated records.
7. Users can search and export scanning history.

---

## 🧪 Testing and Verification

<details open>
<summary><b>✅ Expand the system testing checklist</b></summary>

Use the checkboxes to track the testing operations demonstrated by your screenshots.

- [ ] ESP32 startup and initialization
- [ ] RFID reader detection
- [ ] Wi-Fi connectivity
- [ ] RFID card detection
- [ ] RFID UID identification
- [ ] HTTP data transmission
- [ ] Flask server data reception
- [ ] SQLite database storage
- [ ] Dashboard statistics update
- [ ] Scan history display
- [ ] Duplicate scan prevention
- [ ] Search functionality
- [ ] CSV export functionality

</details>

---

## 🖼️ Execution Screenshot Gallery

<details open>
<summary><b>📸 Click to expand the project screenshot gallery</b></summary>

### 1. ESP32 Serial Monitor

![Serial Monitor](./ESP32_Serial_Monitor_Output.png)

### 2. Python Flask Dashboard

![Flask Dashboard](./Python_Flask_Dashboard_Output.png)

### 3. SQLite Database

![SQLite Database](./SQLite_Database_Output.png)

### 4. Search and CSV Export

![Search and CSV Export](./Search_and_CSV_Export_Output.png)

</details>

---

## 🎯 Project Objective

The purpose of this documentation is to maintain execution results and demonstrate the successful integration of embedded hardware, wireless communication, backend processing, and database storage.

These outputs help verify the complete RFID monitoring workflow, from card detection on the ESP32 to record visualization through the local Python Flask dashboard.

---

## 🔗 Related Project Documentation

| Project Module | Documentation |
|---|---|
| Main Project | [Project Overview](../README.md) |
| ESP32 Firmware | [Arduino Codes](../Arduino_Codes/) |
| Hardware Design | [Hardware Connections](../Hardware_Connections/) |
| Python Backend | [Python Flask Dashboard](../Python_Flask_Dashboard/) |

---

## 👨‍💻 Author

<p align="center">
  <b>Mahidhar Reddy</b><br/>
  Embedded Systems | ESP32 | RFID | Python | Flask | IoT
  <br/><br/>
  <a href="https://github.com/Code-with-Mahidhar">
    <img src="https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge&logo=github" />
  </a>
</p>

<p align="center">
  <i>Developed as part of my self-learning and upskilling journey in Embedded Systems and IoT.</i><br/>
  <b>From Embedded Hardware Execution to Web-Based Monitoring.</b>
</p>
