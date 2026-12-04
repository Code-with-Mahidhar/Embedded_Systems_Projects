# Serial Monitor and Python Dashboard Outputs

## Overview

This folder contains the execution outputs and screenshots captured during testing of the ESP32 RFID Monitoring System.

It documents the interaction between the ESP32 embedded firmware and the Python Flask monitoring dashboard.

The screenshots help demonstrate the system's operation, RFID card detection, Wi-Fi connectivity, data transmission, and dashboard updates.

## Output Documentation

### 1. ESP32 Serial Monitor Output

The serial monitor is used to observe the ESP32 firmware execution and debugging information.

It helps monitor:

- ESP32 initialization.
- RFID reader detection.
- Wi-Fi connection status.
- RFID card detection.
- UID extraction.
- Card information.
- HTTP communication status.
- Data upload results.
- Duplicate scan handling.

### 2. Python Flask Dashboard Output

The Python dashboard displays the RFID scanning information received from the ESP32.

The dashboard includes:

- Total scan count.
- Unique card count.
- Latest scan information.
- RFID card UID.
- Card type.
- UID size.
- Device identification.
- Scanning timestamp.

### 3. Database Output

The accepted RFID scanning records are stored in the local SQLite database.

The stored records can be reviewed through the database and dashboard.

### 4. Search and CSV Export

The dashboard provides search functionality for RFID records and allows the scanning history to be exported as a CSV file.

## Testing and Verification

The following operations are demonstrated through the captured outputs:

1. ESP32 startup and initialization.
2. Wi-Fi connectivity.
3. RFID card detection.
4. RFID UID identification.
5. HTTP data transmission.
6. Flask server data reception.
7. SQLite database storage.
8. Dashboard updates.
9. Duplicate scan prevention.
10. CSV export functionality.

## Screenshots

The images in this folder provide visual evidence of the system's execution and testing.

Each screenshot represents an output captured during the development and demonstration of the project.

## Project Objective

The purpose of this documentation is to maintain the execution results and demonstrate the successful integration of embedded hardware, wireless communication, backend processing, and database storage.

## Author

Mahidhar Reddy

GitHub: https://github.com/Code-with-Mahidhar
