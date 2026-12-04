<a id="top"></a>

<div align="center">

# ⚡ Embedded Systems Projects

### Microcontrollers · Firmware · Hardware Interfacing · IoT

<p>
  <img src="https://img.shields.io/badge/FOCUS-EMBEDDED%20SYSTEMS-145DA0?style=for-the-badge" alt="Embedded Systems" />
  <img src="https://img.shields.io/badge/MCU-ESP32%20%7C%20ARDUINO-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="ESP32 and Arduino" />
  <img src="https://img.shields.io/badge/FIRMWARE-EMBEDDED%20C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="Embedded C++" />
  <img src="https://img.shields.io/badge/BACKEND-PYTHON%20%7C%20FLASK-3776AB?style=for-the-badge&logo=python&logoColor=white" alt="Python and Flask" />
</p>

**Hardware–software projects, built by hand, tested on real boards, and fully documented.**

<a href="#-project-showcase"><kbd> 🚀 Projects </kbd></a>&nbsp;
<a href="#-how-it-works"><kbd> 🧭 How it works </kbd></a>&nbsp;
<a href="#-build-it-yourself"><kbd> 🛠️ Build it </kbd></a>&nbsp;
<a href="#-repository-layout"><kbd> 🗂️ Layout </kbd></a>&nbsp;
<a href="#-technology-stack"><kbd> 🧰 Stack </kbd></a>&nbsp;
<a href="#-about"><kbd> 👨‍💻 About </kbd></a>

</div>

---

## 👋 About This Repository

This is my **embedded systems portfolio**. It collects practical work with microcontrollers, firmware, electronic components, communication interfaces, and IoT applications.

Each project lives in its own folder with its own code, wiring, diagrams, and test evidence, so you can understand, build, and test it independently.

<table>
<tr>
<td align="center" width="25%"><b>1</b><br/><sub>Project</sub></td>
<td align="center" width="25%"><b>5</b><br/><sub>Firmware stages</sub></td>
<td align="center" width="25%"><b>4</b><br/><sub>Interfaces · SPI · I²C · GPIO · Wi-Fi</sub></td>
<td align="center" width="25%"><b>15</b><br/><sub>Test photos and screenshots</sub></td>
</tr>
</table>

---

## 🚀 Project Showcase

### 01 · ESP32 RFID Monitoring System

<p>
  <img src="https://img.shields.io/badge/CONTROLLER-ESP32-E7352C?style=flat-square&logo=espressif&logoColor=white" alt="ESP32" />
  <img src="https://img.shields.io/badge/RFID-MFRC522-2563EB?style=flat-square" alt="MFRC522" />
  <img src="https://img.shields.io/badge/INTERFACES-SPI%20%7C%20I2C-7C3AED?style=flat-square" alt="SPI and I2C" />
  <img src="https://img.shields.io/badge/NETWORK-Wi--Fi%20%7C%20HTTP-16A34A?style=flat-square&logo=wifi&logoColor=white" alt="Wi-Fi" />
  <img src="https://img.shields.io/badge/BACKEND-Flask-000000?style=flat-square&logo=flask&logoColor=white" alt="Flask" />
  <img src="https://img.shields.io/badge/DATABASE-SQLite-003B57?style=flat-square&logo=sqlite&logoColor=white" alt="SQLite" />
  <img src="https://img.shields.io/badge/STATUS-WORKING-success?style=flat-square" alt="Working" />
</p>

> Tap an RFID card. The **ESP32** reads its UID through an **MFRC522** reader and confirms it on a **16×2 LCD**, an **LED**, and a **buzzer**. It then sends the scan over **Wi-Fi** to a **Python Flask** server, which saves it in **SQLite** and displays it on a **live dashboard**.

<div align="center">
  <img src="./Esp32_RFID_RC522_local_dashboard/Diagrams/system-architecture.png" alt="System architecture: RFID card → RC522 → ESP32 → Wi-Fi HTTP POST → Flask API → SQLite → live dashboard" width="100%" />
</div>

#### ✨ Features

| | Feature | Details |
|:-:|---|---|
| 🪪 | **RFID reading** | UID and card type (e.g., MIFARE 1KB) read over SPI |
| 🔁 | **Duplicate filter** | The same card is ignored if scanned again within 2 s |
| 📟 | **LCD status** | Wi-Fi state, card UID, and upload result on a 16×2 I²C display |
| 💡 | **LED + buzzer feedback** | LED on for 2 s per card. Beeps: 1 = new card, 2 = saved, 3 = failed |
| 📶 | **Self-healing Wi-Fi** | Non-blocking reconnect every 10 s with a 20 s timeout |
| 🌐 | **REST API** | `POST /api/scan` validates the UID format and byte length before saving |
| 🗄️ | **Permanent history** | Every scan is stored in `rfid_scans.db` (SQLite) |
| 📊 | **Live dashboard** | Auto-refresh every 1.5 s, search by UID or type, CSV export |

#### 📸 Real build *(click any image to enlarge)*

<table>
<tr>
<td width="50%"><a href="./Esp32_RFID_RC522_local_dashboard/Hardware_Connections/IMG_20261201_205634.jpg"><img src="./Esp32_RFID_RC522_local_dashboard/Hardware_Connections/IMG_20261201_205634.jpg" alt="Breadboard build with ESP32, RC522 and LCD" /></a></td>
<td width="50%"><a href="./Esp32_RFID_RC522_local_dashboard/Serial_Monitor_python_Dashboard_Outputs/IMG_20261201_205516.jpg"><img src="./Esp32_RFID_RC522_local_dashboard/Serial_Monitor_python_Dashboard_Outputs/IMG_20261201_205516.jpg" alt="Flask RFID dashboard in the browser" /></a></td>
</tr>
<tr>
<td align="center"><sub><b>Hardware</b> · ESP32 + RC522 + 16×2 LCD</sub></td>
<td align="center"><sub><b>Dashboard</b> · live scan history at localhost:5000</sub></td>
</tr>
<tr>
<td width="50%"><a href="./Esp32_RFID_RC522_local_dashboard/Hardware_Connections/IMG_20261201_091852.jpg"><img src="./Esp32_RFID_RC522_local_dashboard/Hardware_Connections/IMG_20261201_091852.jpg" alt="LCD showing Wi-Fi connected, ready to scan" /></a></td>
<td width="50%"><a href="./Esp32_RFID_RC522_local_dashboard/Serial_Monitor_python_Dashboard_Outputs/IMG_20261201_210508.jpg"><img src="./Esp32_RFID_RC522_local_dashboard/Serial_Monitor_python_Dashboard_Outputs/IMG_20261201_210508.jpg" alt="Arduino serial monitor output" /></a></td>
</tr>
<tr>
<td align="center"><sub><b>LCD</b> · live status messages</sub></td>
<td align="center"><sub><b>Serial monitor</b> · scan and upload log</sub></td>
</tr>
</table>

<div align="center">

➡️ **[OPEN THE FULL PROJECT FOLDER](./Esp32_RFID_RC522_local_dashboard/)**

</div>

<p align="right"><a href="#top">⬆ back to top</a></p>

---

## 🧭 How It Works

> [!TIP]
> Click any section below to expand it. The Mermaid diagrams are rendered live by GitHub.

<details open>
<summary><b>🔌 Circuit diagram and pin map</b></summary>
<br/>

<div align="center">
  <img src="./Esp32_RFID_RC522_local_dashboard/Diagrams/circuit-diagram.png" alt="Circuit diagram: ESP32 with RC522 on SPI, LCD on I2C, LED on GPIO 22 and buzzer on GPIO 21" width="100%" />
</div>

| Module | Module pin | ESP32 pin | Bus |
|---|---|---|:-:|
| RC522 | SDA / SS | `GPIO 4` | SPI |
| RC522 | SCK | `GPIO 18` | SPI |
| RC522 | MOSI | `GPIO 23` | SPI |
| RC522 | MISO | `GPIO 19` | SPI |
| RC522 | RST | `GPIO 2` | GPIO |
| RC522 | 3.3V / GND | `3V3` / `GND` | Power |
| 16×2 LCD (I²C, `0x27`) | SDA / SCL | `GPIO 32` / `GPIO 33` | I²C |
| LED | Anode → 220 Ω | `GPIO 22` | GPIO |
| Active buzzer | + | `GPIO 21` | GPIO |

> [!WARNING]
> The RC522 is a **3.3 V** module. Powering it from 5 V can permanently damage the chip.

</details>

<details>
<summary><b>⚙️ Firmware flowchart (ESP32)</b></summary>
<br/>

<div align="center">
  <img src="./Esp32_RFID_RC522_local_dashboard/Diagrams/firmware-flowchart.png" alt="Firmware flowchart: setup, Wi-Fi maintenance, card read, duplicate check, HTTP upload and feedback" width="90%" />
</div>

</details>

<details>
<summary><b>🔄 One scan, end to end (sequence)</b></summary>
<br/>

```mermaid
sequenceDiagram
    autonumber
    actor U as 👤 User
    participant R as RC522
    participant E as ESP32
    participant F as Flask API
    participant D as SQLite
    participant B as Dashboard

    U->>R: Tap RFID card
    R->>E: UID + SAK (SPI)
    E->>E: LED on · LCD "CARD DETECTED" · beep ×1
    alt Same UID within 2 s
        E->>E: LCD "DUPLICATE CARD" · ignore
    else New scan
        E->>F: POST /api/scan {uid, card_type, uid_size, device}
        F->>F: Validate UID format + size
        F->>D: INSERT INTO scans
        F-->>E: 201 Created
        E->>E: LCD "UPLOAD SUCCESS" · beep ×2
    end
    loop every 1.5 s
        B->>F: GET /api/scans + /api/stats
        F->>D: SELECT newest first
        F-->>B: JSON → table and stats update
    end
```

</details>

<details>
<summary><b>📶 Wi-Fi connection manager (state machine)</b></summary>
<br/>

```mermaid
stateDiagram-v2
    direction LR
    [*] --> Connecting: boot
    Connecting --> Connected: WL_CONNECTED
    Connecting --> Failed: 20 s timeout
    Failed --> Connecting: retry after 10 s
    Connected --> Lost: link drops
    Lost --> Connecting: retry after 10 s
    Connected --> Connected: scans upload

    note right of Connected: LCD shows WIFI CONNECTED / READY TO SCAN
```

</details>

<details>
<summary><b>🌐 Flask API: request validation</b></summary>
<br/>

```mermaid
flowchart TD
    A([POST /api/scan]) --> B{JSON object?}
    B -- no --> X1[/400 · Expected JSON body/]
    B -- yes --> C{UID = hex pairs<br/>AA:BB:CC:DD?}
    C -- no --> X2[/400 · Invalid RFID UID/]
    C -- yes --> D{≤ 10 bytes?}
    D -- no --> X3[/400 · UID is too long/]
    D -- yes --> E{uid_size integer<br/>and matches UID?}
    E -- no --> X4[/400 · uid_size mismatch/]
    E -- yes --> F[Add local timestamp]
    F --> G[(INSERT into rfid_scans.db)]
    G --> H([201 · status: saved])

    classDef ok fill:#f0fdf4,stroke:#22c55e,color:#15803d
    classDef bad fill:#fef2f2,stroke:#ef4444,color:#b91c1c
    class H,G ok
    class X1,X2,X3,X4 bad
```

| Method | Endpoint | Purpose |
|:-:|---|---|
| `GET` | `/` | Live dashboard page |
| `POST` | `/api/scan` | Receive a scan from the ESP32 |
| `GET` | `/api/scans?limit=200` | Scan history, newest first (max 1000) |
| `GET` | `/api/stats` | Total scans, unique cards, latest scan time |
| `GET` | `/health` | Health check |

</details>

<details>
<summary><b>🔔 LCD and buzzer feedback reference</b></summary>
<br/>

| Event | LCD line 1 | LCD line 2 | Buzzer |
|---|---|---|:-:|
| Power on | `RFID SYSTEM` | `INITIALIZING...` | 🔊 |
| Wi-Fi ready | `WIFI CONNECTED` | `READY TO SCAN` | — |
| Card tapped | `CARD DETECTED` | card UID | 🔊 |
| Duplicate (< 2 s) | `DUPLICATE CARD` | `SCAN IGNORED` | 🔊 |
| Saved | `UPLOAD SUCCESS` | `DATA SAVED!` | 🔊🔊 |
| No Wi-Fi | `UPLOAD FAILED` | `NO WIFI` | 🔊🔊🔊 |
| Server error | `SERVER ERROR` / `UPLOAD FAILED` | `HTTP <code>` / `CHECK SERVER` | 🔊🔊🔊 |
| Reader missing | `RC522 ERROR` | `CHECK WIRING` | — (halts) |

</details>

<details>
<summary><b>🪜 Firmware stages: built step by step</b></summary>
<br/>

The project was developed incrementally. Each sketch adds one hardware or network capability to the previous stage.

| # | Sketch | Adds |
|:-:|---|---|
| 1 | [`Esp32s3_RFID_Rc522`](./Esp32_RFID_RC522_local_dashboard/Arduino_Codes/Esp32s3_RFID_Rc522/) | RC522 read → Serial Monitor |
| 2 | [`…_python_flask_localhost`](./Esp32_RFID_RC522_local_dashboard/Arduino_Codes/Esp32s3_RFID_Rc522_python_flask_localhost/) | Wi-Fi + HTTP upload to Flask |
| 3 | [`…_LED_python_flask_localhost`](./Esp32_RFID_RC522_local_dashboard/Arduino_Codes/Esp32s3_RFID_Rc522_LED_python_flask_localhost/) | LED indicator (FreeRTOS timer) |
| 4 | [`…_LED_LCD_python_flask_localhost`](./Esp32_RFID_RC522_local_dashboard/Arduino_Codes/Esp32s3_RFID_Rc522_LED_LCD_python_flask_localhost/) | 16×2 I²C LCD status |
| 5 | [`…_LED_LCD_Buzzer_python_flask_localhost`](./Esp32_RFID_RC522_local_dashboard/Arduino_Codes/Esp32s3_RFID_Rc522_LED_LCD_Buzzer_python_flask_localhost/) | Buzzer patterns · **full build** |

</details>

<p align="right"><a href="#top">⬆ back to top</a></p>

---

## 🛠️ Build It Yourself

<details>
<summary><b>🧾 Parts list</b></summary>
<br/>

| Qty | Part | Notes |
|:-:|---|---|
| 1 | ESP32 DevKit V1 / ESP32-S3 | Any ESP32 dev board works if you remap the SPI/I²C GPIOs |
| 1 | MFRC522 (RC522) RFID module | Includes 13.56 MHz card and key tag |
| 1 | 16×2 LCD with I²C backpack | Default address `0x27` (or `0x3F`) |
| 1 | LED + 220 Ω resistor | Scan confirmation indicator |
| 1 | Active buzzer (3.3 V, low current) | Use an NPN transistor driver for higher-current buzzers |
| — | Breadboard, jumper wires, USB cable | |

</details>

<details>
<summary><b>1️⃣ Flash the ESP32</b></summary>
<br/>

1. Install the **ESP32 board package** in the Arduino IDE.
2. Install **MFRC522** and **LiquidCrystal I2C** from the Library Manager.
3. Open the Stage 5 full-build sketch and configure your network credentials (avoid committing personal credentials to public forks):

```cpp
const char* WIFI_SSID     = "your-wifi-name";
const char* WIFI_PASSWORD = "your-wifi-password";
const char* SERVER_URL    = "http://<your-PC-IP>:5000/api/scan";
```

4. Select your ESP32 board target, upload the firmware, and open the Serial Monitor at `115200` baud.

</details>

<details>
<summary><b>2️⃣ Run the dashboard</b></summary>
<br/>

```bash
pip install flask
cd Esp32_RFID_RC522_local_dashboard/Python_Flask_Dashboard
python rfid_dashboard.py
```

Open <kbd>http://localhost:5000</kbd>. The database file `rfid_scans.db` is created automatically next to the script.

> [!NOTE]
> The PC and ESP32 must be on the **same 2.4 GHz Wi-Fi network**. Find your PC's local IP with `ipconfig` (Windows) or `ip a` (Linux).

</details>

<details>
<summary><b>🩺 Troubleshooting</b></summary>
<br/>

| Symptom | Likely cause | Fix |
|---|---|---|
| LCD shows `RC522 ERROR` | Wiring or power | Verify SPI pins and ensure RC522 is powered from **3.3 V** |
| LCD blank or solid blocks | Contrast or I²C address | Adjust the backpack potentiometer; try `0x3F` instead of `0x27` |
| `UPLOAD FAILED / CHECK SERVER` | PC unreachable | Verify PC IP, ensure Flask is running, and allow port **5000** in Windows Firewall |
| `UPLOAD FAILED / NO WIFI` | Wrong credentials or 5 GHz band | Check SSID/password and connect to a **2.4 GHz** access point |
| `SERVER ERROR / HTTP 400` | Invalid JSON payload | Check the Flask terminal logs for the validation error |

</details>

<p align="right"><a href="#top">⬆ back to top</a></p>

---

## 🗂️ Repository Layout

Each project lives in its own self-contained directory. This root `README.md` serves as the portfolio index.

```text
Embedded_Systems_Projects/
├── README.md
└── Esp32_RFID_RC522_local_dashboard/
    ├── Arduino_Codes/                          # 5 firmware stages (Arduino / C++)
    ├── Diagrams/                               # architecture, circuit, flowchart (PNG + SVG)
    ├── Hardware_Connections/                   # photos of the real build
    ├── Python_Flask_Dashboard/                 # rfid_dashboard.py (Flask + SQLite)
    └── Serial_Monitor_python_Dashboard_Outputs/ # test evidence
```

---

## 🧰 Technology Stack

<div align="center">

<img src="https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP32" />
<img src="https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino" />
<img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++" />
<img src="https://img.shields.io/badge/FreeRTOS-5A9E3B?style=for-the-badge" alt="FreeRTOS" />
<img src="https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white" alt="Python" />
<img src="https://img.shields.io/badge/Flask-000000?style=for-the-badge&logo=flask&logoColor=white" alt="Flask" />
<img src="https://img.shields.io/badge/SQLite-003B57?style=for-the-badge&logo=sqlite&logoColor=white" alt="SQLite" />
<img src="https://img.shields.io/badge/Git-F05032?style=for-the-badge&logo=git&logoColor=white" alt="Git" />

</div>

| Area | Technologies |
|---|---|
| Microcontrollers | ESP32 / ESP32-S3 |
| Firmware | Embedded C++, Arduino framework, FreeRTOS software timers |
| Hardware interfaces | GPIO, SPI, I²C |
| Connectivity | Wi-Fi, HTTP, JSON |
| Backend and data | Python, Flask, SQLite |
| Tools | Arduino IDE, Python, Git, GitHub |

---

## 🧠 Development Areas

<table>
<tr>
<td width="50%" valign="top">

**🔧 Microcontroller and firmware**
- Microcontroller programming
- Embedded C/C++ development
- Peripheral initialization and control
- Firmware debugging and testing

</td>
<td width="50%" valign="top">

**🔌 Hardware interfacing**
- GPIO input and output
- SPI and I²C communication
- Sensor, display, and module integration
- Circuit connections and validation

</td>
</tr>
<tr>
<td width="50%" valign="top">

**📡 Connectivity and IoT**
- Wi-Fi connectivity
- HTTP device communication
- Embedded-to-application data exchange
- Local monitoring dashboards

</td>
<td width="50%" valign="top">

**🧪 Testing and documentation**
- Functional testing
- Serial output analysis
- Hardware troubleshooting
- Circuit diagrams and flowcharts

</td>
</tr>
</table>

---

## ➕ Adding a Project

<details>
<summary><b>Steps and a reusable template</b></summary>
<br/>

1. Create a new project folder in the repository root.
2. Add a project `README.md` and a `Diagrams/` folder.
3. Place firmware, hardware photos, software, and test evidence in subfolders.
4. Add an entry to **Project Showcase** above, linked with a relative path.

```md
### 02 · Project Name

<p>
  <img src="[https://img.shields.io/badge/CONTROLLER-NAME-blue?style=flat-square](https://img.shields.io/badge/CONTROLLER-NAME-blue?style=flat-square)" alt="Controller" />
</p>

> One-paragraph summary of what it does.

<img src="./Your_Project_Folder/Diagrams/system-architecture.png" width="100%" />

| | Feature | Details |
|:-:|---|---|
| 🔹 | Feature 1 | … |

➡️ **[OPEN PROJECT FOLDER](./Your_Project_Folder/)**
```

</details>

---

## 👨‍💻 About

<div align="center">

**Mahidhar Reddy**<br/>
<sub>Embedded Systems · Microcontrollers · Firmware Development · Hardware Interfacing · IoT</sub>

This repository documents my hands-on work in embedded systems, with a focus on practical builds, clear documentation, and steady improvement.

[![GitHub Profile](https://img.shields.io/badge/VIEW%20GITHUB%20PROFILE-Code--with--Mahidhar-181717?style=for-the-badge&logo=github)](https://github.com/Code-with-Mahidhar)

⭐ **If you found this useful, consider starring the repo!**

<sub><a href="#top">⬆ back to top</a></sub>

</div>
