# 📊 Python Flask RFID Monitoring Dashboard

<p align="center">
  <img src="https://img.shields.io/badge/Python-Backend-yellow?style=for-the-badge&logo=python&logoColor=black" />
  <img src="https://img.shields.io/badge/Flask-Framework-black?style=for-the-badge&logo=flask&logoColor=white" />
  <img src="https://img.shields.io/badge/SQLite-Database-blue?style=for-the-badge&logo=sqlite&logoColor=white" />
  <img src="https://img.shields.io/badge/HTML-CSS-JavaScript-orange?style=for-the-badge&logo=html5&logoColor=white" />
  <img src="https://img.shields.io/badge/API-REST-green?style=for-the-badge" />
</p>

<p align="center">
  <b>Real-Time RFID Monitoring | Local Web Dashboard | Database Management</b>
</p>

<p align="center">
  A Python Flask-based dashboard that receives RFID data from ESP32, stores scan records in SQLite, and presents them through a web interface.
</p>

---

## 🧭 Dashboard Documentation Navigator

<details open>
<summary><b>📂 Click to Explore All Sections</b></summary>

| Section | Description |
|---|---|
| [Overview](#-overview) | Project introduction |
| [Dashboard Preview](#-dashboard-preview) | Application screenshots |
| [Features](#-dashboard-features) | Dashboard capabilities |
| [Architecture](#-system-architecture) | System communication |
| [REST API](#-rest-api-integration) | ESP32 data reception |
| [Database](#-sqlite-database) | RFID record storage |
| [Project Structure](#-project-structure) | Folder organization |
| [Installation](#-installation-and-execution) | Run the application |
| [Testing](#-testing-checklist) | Verify functionality |
| [Troubleshooting](#-troubleshooting) | Common issues |

</details>

---

## 🔍 Overview

The Python Flask Dashboard is the backend and web interface component of the **ESP32 RFID Monitoring System**.

The application receives RFID scanning information from an ESP32 through a local Wi-Fi network using HTTP POST requests.

Flask processes the incoming JSON data and stores accepted RFID records in a local SQLite database. The web dashboard allows users to monitor scanning activity, view historical records, search RFID information, and export scan data.

**The application runs locally without requiring cloud hosting or an external database service.**

### Project Objectives

- Receive RFID data from ESP32 over Wi-Fi.
- Process incoming JSON information using Flask.
- Store RFID records in SQLite.
- Display scanning statistics.
- Monitor RFID scan history.
- Search and export scanning records.
- Automatically refresh dashboard information.

---

## 🖥️ Dashboard Preview

Add your actual dashboard screenshots in this section.

<p align="center">
  <img src="./screenshots/rfid-dashboard.png" alt="RFID Dashboard Preview" width="95%" />
</p>

<p align="center">
  <i>RFID Monitoring Dashboard – Replace this image path with your actual screenshot.</i>
</p>

<details>
<summary><b>📸 View More Dashboard Screenshots</b></summary>

<p align="center">
  <img src="./screenshots/scan-history.png" alt="RFID Scan History" width="90%" />
</p
