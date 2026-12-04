# Python Flask RFID Monitoring Dashboard

### Backend Development | REST API | SQLite Database | Web Dashboard

\<p align="center">
&#x20; \<img src="[https://img.shields.io/badge/Backend-Python-yellow?style=for-the-badge&logo=python&logoColor=black](https://img.shields.io/badge/Backend-Python-yellow?style=for-the-badge\&logo=python\&logoColor=black)" />
&#x20; \<img src="[https://img.shields.io/badge/Framework-Flask-black?style=for-the-badge&logo=flask&logoColor=white](https://img.shields.io/badge/Framework-Flask-black?style=for-the-badge\&logo=flask\&logoColor=white)" />
&#x20; \<img src="[https://img.shields.io/badge/Database-SQLite-blue?style=for-the-badge&logo=sqlite&logoColor=white](https://img.shields.io/badge/Database-SQLite-blue?style=for-the-badge\&logo=sqlite\&logoColor=white)" />
&#x20; \<img src="[https://img.shields.io/badge/Frontend-HTML%20%7C%20CSS%20%7C%20JS-orange?style=for-the-badge](https://img.shields.io/badge/Frontend-HTML%20%7C%20CSS%20%7C%20JS-orange?style=for-the-badge)" />
&#x20; \<img src="[https://img.shields.io/badge/API-HTTP%20REST-green?style=for-the-badge](https://img.shields.io/badge/API-HTTP%20REST-green?style=for-the-badge)" />
\</p>

\<p align="center">
&#x20; \<b>Local Web-Based RFID Monitoring and Database Management Application\</b>
\</p>

---

## 📑 Table of Contents

\<details open>
\<summary>\<b>Explore Dashboard Documentation\</b>\</summary>

- [Overview](#-overview)
- [Technologies Used](#-technologies-used)
- [Application Architecture](#-application-architecture)
- [Application Features](#-application-features)
- [REST API Integration](#-rest-api-integration)
- [Database Integration](#-database-integration)
- [Dashboard Functionality](#-dashboard-functionality)
- [Project Structure](#-project-structure)
- [Installation and Setup](#-installation-and-setup)
- [ESP32 Integration](#-esp32-integration)
- [Testing and Verification](#-testing-and-verification)
- [Troubleshooting](#-troubleshooting)
- [Future Enhancements](#-future-enhancements)
- [Related Documentation](#-related-documentation)
- [Author](#-author)

\</details>

---

## 🔍 Overview

This folder contains the Python Flask web application developed for the **ESP32 RFID Monitoring System**.

The Flask application acts as the backend server, receiving RFID scanning information from the ESP32 through Wi-Fi.

The application processes incoming JSON data, validates the received RFID information, and stores accepted scanning records in a locally hosted SQLite database.

A web-based dashboard provides a convenient interface for monitoring RFID scanning activities, viewing scan history, searching records, and exporting data.

The application runs entirely on a local computer without requiring cloud hosting or an external database service.

### Main Application Responsibilities

- Receive RFID information from ESP32.
- Process incoming JSON requests.
- Validate RFID scanning information.
- Store accepted records in SQLite.
- Retrieve RFID scanning history.
- Calculate dashboard statistics.
- Provide RFID search functionality.
- Export scanning history as CSV.
- Automatically refresh dashboard information.

---

## 💻 Technologies Used

| Technology    | Purpose                         |
| ------------- | ------------------------------- |
| Python        | Backend programming             |
| Flask         | Web application framework       |
| SQLite3       | Local database management       |
| HTML5         | Dashboard structure             |
| CSS3          | Dashboard styling               |
| JavaScript    | Dynamic dashboard functionality |
| JSON          | RFID data exchange              |
| HTTP REST API | ESP32 communication             |

---

## 🏗️ Application Architecture

The application follows a backend and frontend architecture.

### System Architecture Diagram

```mermaid
flowchart TD
    A["ESP32 RFID Controller"]
    B["Wi-Fi Network"]
    C["Flask REST API"]
    D["JSON Data Processing"]
    E["Data Validation"]
    F["SQLite Database"]
    G["Dashboard Backend"]
    H["HTML / CSS / JavaScript"]
    I["Web Browser Dashboard"]

    A -->|"HTTP POST"| B
    B --> C
    C --> D
    D --> E
    E -->|"Accepted Records"| F
    F --> G
    G --> H
    H --> I
```

### Application Workflow

1. ESP32 detects an RFID card.
2. ESP32 sends RFID information through an HTTP POST request.
3. Flask receives the JSON payload.
4. The backend validates the incoming information.
5. Accepted scanning records are stored in SQLite.
6. The dashboard retrieves the latest database information.
7. JavaScript updates the displayed information automatically.

---

## ✨ Application Features

### 1. RFID Data Reception

The Flask application receives RFID information from the ESP32 through an HTTP POST request.

**API Endpoint:**

`/api/scan`

The application processes the received JSON information and validates the scanning data before accepting it.

### 2. SQLite Database Integration

Accepted RFID scanning records are stored in a local SQLite database.

**Database File:** `rfid_scans.db`

**Database Table:** `scans`

### 3. Dashboard Statistics

The dashboard displays three important statistics:

| Statistic    | Description                               |
| ------------ | ----------------------------------------- |
| Total Scans  | Total accepted RFID scanning records      |
| Unique Cards | Number of distinct RFID card UIDs         |
| Latest Scan  | Most recent accepted scanning information |

### 4. RFID Scan History

The dashboard displays the permanent scanning history.

The records include:

- RFID UID.
- Card type.
- UID size.
- Device identification.
- Scanning timestamp.

### 5. Search Functionality

Users can search for RFID records using:

- RFID card UID.
- RFID card type.

This helps locate specific scanning records.

### 6. CSV Export

The dashboard provides a CSV export feature.

Users can download the RFID scanning history and open the exported file using Microsoft Excel or other spreadsheet applications.

### 7. Automatic Dashboard Refresh

The dashboard automatically refreshes its information every **1.5 seconds**.

This allows newly accepted RFID scanning records to appear without manually refreshing the browser.

---

## 🔗 REST API Integration

The Flask backend provides an HTTP endpoint for communication with the ESP32.

### API Details

| Parameter     | Value               |
| ------------- | ------------------- |
| Endpoint      | `/api/scan`         |
| HTTP Method   | POST                |
| Content Type  | application/json    |
| Data Format   | JSON                |
| Communication | Local Wi-Fi Network |

### Data Received from ESP32

The request contains the following RFID information:

| Parameter | Description                     |
| --------- | ------------------------------- |
| UID       | Unique RFID card identification |
| Card Type | RFID card type                  |
| UID Size  | UID length                      |
| Device    | ESP32 device identification     |

### API Communication Workflow

```mermaid
sequenceDiagram
    participant ESP as ESP32
    participant API as Flask API
    participant DB as SQLite
    participant UI as Dashboard

    ESP->>API: POST /api/scan
    Note over ESP,API: JSON RFID Information

    API->>API: Validate Request
    API->>DB: Insert Accepted Record
    DB-->>API: Database Result

    API-->>ESP: HTTP Response

    UI->>API: Request Dashboard Data
    API->>DB: Retrieve Scan Records
    DB-->>API: Scan Information
    API-->>UI: Dashboard Data
```

---

## 🗄️ Database Integration

The application uses SQLite3 for local database storage.

### Database Configuration

| Property        | Value           |
| --------------- | --------------- |
| Database Engine | SQLite3         |
| Database File   | `rfid_scans.db` |
| Table Name      | `scans`         |
| Storage Type    | Local Computer  |

### Database Table Structure

The `scans` table contains the following fields:

| Column     | Description                 |
| ---------- | --------------------------- |
| id         | Unique database record ID   |
| uid        | RFID card UID               |
| card_type  | RFID card type              |
| uid_size   | UID length                  |
| device     | ESP32 device identification |
| scanned_at | Scanning timestamp          |

### Database Workflow

```mermaid
flowchart TD
    A["Flask Receives RFID Data"]
    B["Validate RFID Information"]
    C{"Data Accepted?"}
    D["Insert Record into SQLite"]
    E["Return Error Response"]
    F["Retrieve Scan History"]
    G["Display on Dashboard"]

    A --> B
    B --> C
    C -->|Yes| D
    C -->|No| E
    D --> F
    F --> G
```

### Local Database Benefits

- No cloud database dependency.
- Local storage of scanning history.
- Persistent records across Flask application restarts.
- Simple database management.
- Easy integration with Python.

---

## 📊 Dashboard Functionality

The dashboard provides an interface for viewing and managing RFID scanning information.

### Dashboard Sections

| Section      | Function                     |
| ------------ | ---------------------------- |
| Total Scans  | Displays accepted scan count |
| Unique Cards | Displays distinct card count |
| Latest Scan  | Displays most recent scan    |
| Scan History | Displays stored RFID records |
| Search       | Filters records              |
| CSV Export   | Downloads scanning history   |

### Dashboard Refresh

The dashboard uses JavaScript to automatically request updated information every 1.5 seconds.

This keeps the displayed scanning information updated while the application is running.

---

## 📁 Project Structure

```text
Python_Flask_Dashboard/
│
├── README.md
│
├── app.py
│
├── requirements.txt
│
├── templates/
│   └── index.html
│
├── static/
│   ├── css/
│   │   └── style.css
│   │
│   └── js/
│       └── script.js
│
└── rfid_scans.db
```

**Note:** The database file is generated by the application when it initializes the database. Keep it out of GitHub if it contains actual RFID scanning records.

---

## 🚀 Installation and Setup

Follow these steps to run the Flask application locally.

### Prerequisites

- Python installed on your computer.
- pip package manager.
- ESP32 RFID Monitoring System.
- Computer and ESP32 connected to a network that permits local communication.

### Step 1: Verify Python Installation

Open Command Prompt or PowerShell:

```bash
python --version
```

Verify pip:

```bash
pip --version
```

### Step 2: Navigate to the Dashboard Folder

```bash
cd Python_Flask_Dashboard
```

### Step 3: Create a Virtual Environment

```bash
python -m venv venv
```

Activate the environment on Windows:

```bash
venv\Scripts\activate
```

### Step 4: Install Dependencies

```bash
pip install -r requirements.txt
```

### Step 5: Start the Flask Application

```bash
python app.py
```

### Step 6: Access the Dashboard

Open your web browser:

```text
http://localhost:5000
```

The RFID monitoring dashboard should now be available locally.

---

## 📡 ESP32 Integration

The ESP32 communicates with the Flask application through the local Wi-Fi network.

### Network Configuration

The ESP32 firmware must contain:

- Configured Wi-Fi SSID.
- Configured Wi-Fi password.
- Computer's local IPv4 address.
- Flask server port.

### Important Configuration

Use the computer's local network IP address in the ESP32 firmware.

For example:

```text
http://192.168.1.100:5000/api/scan
```

Replace the example IP address with the actual computer IP address.

**Important:** Do not use `localhost` or `127.0.0.1` in the ESP32 firmware. Those addresses refer to the ESP32 itself, not your computer.

Also ensure the Flask server listens on an address reachable from the local network, and that firewall rules permit the connection.

---

## 🧪 Testing and Verification

Use the following checklist to verify the Flask application.

- [ ] Python installation verified.
- [ ] Required dependencies installed.
- [ ] Flask application starts successfully.
- [ ] Local dashboard accessible.
- [ ] ESP32 successfully connects to the Flask server.
- [ ] HTTP POST request received.
- [ ] JSON information processed.
- [ ] Accepted records stored in SQLite.
- [ ] Total scan count updated.
- [ ] Unique card count updated.
- [ ] Latest scan information displayed.
- [ ] Search functionality verified.
- [ ] CSV export functionality verified.
- [ ] Automatic dashboard refresh verified.
- [ ] Scan history retained after restarting Flask.

---

## 🛠️ Troubleshooting

\<details>
\<summary>\<b>Flask application is not starting\</b>\</summary>

- Verify Python installation.
- Check whether Flask dependencies are installed.
- Verify the `requirements.txt` file.
- Check whether port 5000 is already being used.
- Review the terminal error messages.

\</details>

\<details>
\<summary>\<b>Dashboard is not opening\</b>\</summary>

- Confirm that the Flask application is running.
- Verify the browser address.
- Check whether port 5000 is available.
- Review Flask terminal output.

\</details>

\<details>
\<summary>\<b>ESP32 cannot communicate with Flask\</b>\</summary>

- Verify Wi-Fi connectivity.
- Check the computer's local IP address.
- Verify the API endpoint `/api/scan`.
- Ensure Flask is accessible over the local network.
- Check firewall settings.
- Verify the server port.

\</details>

\<details>
\<summary>\<b>RFID records are not appearing\</b>\</summary>

- Verify the incoming JSON structure.
- Check the Flask request validation.
- Inspect the server terminal output.
- Verify SQLite database initialization.
- Check the database insertion logic.

\</details>

\<details>
\<summary>\<b>CSV export is not working\</b>\</summary>

- Verify the CSV export route.
- Check database query results.
- Inspect browser download behavior.
- Review Flask application errors.

\</details>

---

## 🔮 Future Enhancements

- RFID user registration and management.
- User authentication and login.
- Advanced search and filtering.
- Dashboard analytics and graphical reports.
- Database backup and recovery.
- Multiple ESP32 device management.
- Role-based access control.

---

## 📚 Related Project Documentation

| Documentation          | Link                                                             |
| ---------------------- | ---------------------------------------------------------------- |
| Main Project Overview  | [Main README](../README.md)                                      |
| Arduino Firmware       | [Arduino Codes](../Arduino_Codes/)                               |
| Hardware Connections   | [Hardware Documentation](../Hardware_Connections/)               |
| Serial Monitor Outputs | [Execution Outputs](../Serial_Monitor_python_Dashboard_Outputs/) |

---

## 👨‍💻 Author

\<p align="center">   \<b>Mahidhar Reddy\</b>\<br/>   Embedded Systems | Python | Flask | IoT | Database Management   \<br/>\<br/>   \<a href="[https://github.com/Code-with-Mahidhar](https://github.com/Code-with-Mahidhar)">     \<img src="[https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge&logo=github](https://img.shields.io/badge/GitHub-Code--with--Mahidhar-black?style=for-the-badge\&logo=github)" />   \</a> \</p>

---

\<p align="center">
&#x20; \<i>Developed as part of my self-learning and upskilling journey in Embedded Systems and IoT.\</i>
&#x20; \<br/>
&#x20; \<b>Connecting Embedded Hardware with Python-Based Web Applications.\</b>
\</p>
