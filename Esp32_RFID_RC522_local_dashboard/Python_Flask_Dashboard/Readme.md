# Python Flask RFID Monitoring Dashboard

## Overview

This folder contains the Python Flask web application developed for the ESP32 RFID Monitoring System.

The Flask application receives RFID scanning information from the ESP32 through Wi-Fi, processes the incoming JSON data, and stores accepted scan records in a local SQLite database.

The dashboard provides a web-based interface for monitoring RFID scanning activity.

## Technologies Used

- Python
- Flask
- SQLite3
- HTML
- CSS
- JavaScript
- JSON
- HTTP REST API

## Application Features

### 1. RFID Data Reception

The Flask application receives RFID information from ESP32 using an HTTP POST request.

**API Endpoint:**

`/api/scan`

### 2. Database Integration

Accepted RFID scan records are stored in the local SQLite database.

**Database file:** `rfid_scans.db`

**Table:** `scans`

Database fields:

- ID
- UID
- Card Type
- UID Size
- Device
- Scanned At

### 3. Dashboard Statistics

The dashboard displays:

- Total Scans
- Unique Cards
- Latest Scan

### 4. RFID Scan History

Displays accepted RFID records with their UID, card type, UID size, device name, and scanning timestamp.

### 5. Search Functionality

Users can search the scanning records using RFID card UID or card type.

### 6. CSV Export

Allows users to export RFID scanning history into CSV format for offline analysis using Microsoft Excel.

### 7. Automatic Refresh

The dashboard automatically refreshes its information every 1.5 seconds.

## Project Structure

```text
Python_Flask_Dashboard/
│
├── app.py
├── requirements.txt
│
├── templates/
│   └── index.html
│
└── static/
    ├── css/
    └── js/
```

## Installation

### Step 1: Install Python

Install Python on your computer and verify the installation:

```bash
python --version
```

### Step 2: Install Dependencies

Open a terminal inside this folder and execute:

```bash
pip install -r requirements.txt
```

### Step 3: Start Flask Application

Execute:

```bash
python app.py
```

### Step 4: Open Dashboard

Open your browser and navigate to:

```text
http://localhost:5000
```

## ESP32 Communication

The ESP32 and computer must be connected to a network that permits communication between them.

Configure the ESP32 with the computer's local IP address and the Flask server port.

Do not use `localhost` as the server address in the ESP32 firmware.

## Database Management

SQLite3 maintains RFID scanning history locally.

The database records remain available after restarting the Flask application.

No cloud database or external hosting service is required.

## Author

Mahidhar Reddy

GitHub: https://github.com/Code-with-Mahidhar
