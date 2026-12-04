<div align="center">

# ⚡ Embedded Systems Projects

### Practical Work in Microcontrollers · Firmware · Hardware Interfacing · IoT

<p>
  <img src="https://img.shields.io/badge/FOCUS-EMBEDDED%20SYSTEMS-145DA0?style=for-the-badge" alt="Embedded Systems" />
  <img src="https://img.shields.io/badge/MCU-ESP32%20%7C%20ARDUINO-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="ESP32 and Arduino" />
  <img src="https://img.shields.io/badge/FIRMWARE-EMBEDDED%20C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="Embedded C++" />
  <img src="https://img.shields.io/badge/TOOLS-PYTHON%20%7C%20GITHUB-3776AB?style=for-the-badge&logo=python&logoColor=white" alt="Python and GitHub" />
</p>

**Building and documenting hardware–software projects through hands-on development.**

[Project Showcase](#-project-showcase) · [Repository Layout](#-repository-layout) · [Technology Stack](#-technology-stack) · [About](#-about)

</div>

---

## 👋 About This Repository

This repository is my **Embedded Systems project portfolio**, bringing together practical work involving microcontrollers, firmware development, electronic components, communication interfaces, and IoT applications.

Projects are maintained in individual folders. Each project has its own documentation and supporting files, making it easier to understand, build, test, and improve independently.

<details open>
<summary><b>🧭 Navigate this portfolio</b></summary>

| Section | What you'll find |
|---|---|
| [Project Showcase](#-project-showcase) | Current projects and their documentation |
| [Repository Layout](#-repository-layout) | How the project files are organized |
| [Technology Stack](#-technology-stack) | Tools and technologies used in the portfolio |
| [Development Areas](#-development-areas) | Embedded topics explored through projects |
| [Adding a Project](#-adding-a-project) | A reusable structure for future work |
| [About](#-about) | Portfolio owner and focus |

</details>

---

## 🚀 Project Showcase

> **Current portfolio project**

### 01 · ESP32 RFID Monitoring System

<details open>
<summary><b>ESP32 · MFRC522 · LCD · LED · Buzzer · Python Flask</b></summary>

<p>
  <img src="https://img.shields.io/badge/CONTROLLER-ESP32-red?style=flat-square&logo=espressif&logoColor=white" alt="ESP32" />
  <img src="https://img.shields.io/badge/RFID-MFRC522-blue?style=flat-square" alt="MFRC522" />
  <img src="https://img.shields.io/badge/INTERFACES-SPI%20%7C%20I2C-informational?style=flat-square" alt="SPI and I2C" />
  <img src="https://img.shields.io/badge/NETWORK-Wi--Fi-green?style=flat-square&logo=wifi&logoColor=white" alt="Wi-Fi" />
  <img src="https://img.shields.io/badge/BACKEND-Flask-black?style=flat-square&logo=flask&logoColor=white" alt="Flask" />
  <img src="https://img.shields.io/badge/DATABASE-SQLite-003B57?style=flat-square&logo=sqlite&logoColor=white" alt="SQLite" />
</p>

**Project overview**

An RFID monitoring system built using an ESP32 and MFRC522 reader. The ESP32 reads card information and sends scan data over a local Wi-Fi network to a Python Flask dashboard. The application processes the incoming data and maintains scan records in an SQLite database.

**Hardware and software**

| Category | Components |
|---|---|
| Controller | ESP32 development board |
| RFID | MFRC522 reader and RFID cards/tags |
| User feedback | 16×2 I2C LCD, LED, active buzzer |
| Firmware | Arduino framework, Embedded C++ |
| Communication | SPI, I2C, Wi-Fi, HTTP |
| Dashboard | Python, Flask |
| Database | SQLite |

**Implemented system functions**

- RFID card detection and UID extraction.
- Card information transfer from ESP32 to a local Flask application.
- HTTP-based communication using a local network.
- LCD status display and LED/buzzer feedback.
- Scan record handling through the dashboard.

**Explore the project**

<div align="center">

➡️ **[OPEN ESP32 RFID PROJECT DOCUMENTATION](./Esp32_RFID_RC522_local_dashboard/)**

</div>

<details>
<summary><b>System communication flow</b></summary>

```mermaid
flowchart LR
    A["RFID Card"] --> B["MFRC522 Reader"]
    B --> C["ESP32 Firmware"]
    C --> D["Wi-Fi / HTTP"]
    D --> E["Python Flask API"]
    E --> F[("SQLite Database")]
    E --> G["Local Dashboard"]
    C --> H["LCD · LED · Buzzer"]
```

</details>
</details>

---

## 🗂️ Repository Layout

Each project is kept in a dedicated directory. The root `README.md` acts as the portfolio index, while each project-level `README.md` explains that project's implementation.

```text
Embedded_Systems_Projects/
│
├── README.md
│
└── Esp32_RFID_RC522_local_dashboard/
    ├── README.md
    ├── Arduino_Codes/
    │   └── README.md
    ├── Hardware_Connections/
    │   └── README.md
    ├── Python_Flask_Dashboard/
    │   └── README.md
    └── Serial_Monitor_python_Dashboard_Outputs/
        └── README.md
```

<sub>Folder names shown here should match the names in the repository. Add new project folders at the same level as the RFID project folder.</sub>

---

## 🧰 Technology Stack

The following table summarizes technologies used in the current RFID project and the broader areas represented by this portfolio. Refer to each project's documentation for its exact dependencies.

| Area | Technologies |
|---|---|
| Microcontrollers | ESP32 |
| Firmware development | Embedded C++, Arduino framework |
| Hardware interfaces | GPIO, SPI, I2C |
| Wireless communication | Wi-Fi |
| Application protocol | HTTP, JSON |
| Backend development | Python, Flask |
| Data storage | SQLite |
| Development tools | Arduino IDE, Python |
| Version control | Git, GitHub |

---

## 🧠 Development Areas

<details>
<summary><b>01 · Microcontroller & Firmware Development</b></summary>

- Microcontroller programming
- Embedded C/C++ development
- Peripheral initialization and control
- Firmware debugging and testing

</details>

<details>
<summary><b>02 · Hardware Interfacing</b></summary>

- GPIO-based input and output
- SPI and I2C communication
- Sensor, display, and module integration
- Circuit connections and hardware validation

</details>

<details>
<summary><b>03 · Embedded Connectivity & IoT</b></summary>

- Wi-Fi connectivity
- HTTP-based device communication
- Embedded-to-application data exchange
- Local monitoring and dashboard integration

</details>

<details>
<summary><b>04 · Testing & Documentation</b></summary>

- Functional testing
- Serial output analysis
- Hardware troubleshooting
- Circuit diagrams and project documentation

</details>

---

## ➕ Adding a Project

New projects can be added without changing the existing project structure.

1. Create a new project folder in the repository root.
2. Add a project-specific `README.md`.
3. Organize firmware, hardware documents, software, and test evidence into relevant subfolders.
4. Add a new entry in the **Project Showcase** section above.
5. Link the entry to its folder using a relative GitHub link.

<details>
<summary><b>Reusable project entry template</b></summary>

Copy and customize this Markdown for the next project:

```md
### 02 · Project Name

<details>
<summary><b>Controller · Main components · Application</b></summary>

**Project overview**

Describe the purpose and operation of the project.

**Hardware and software**

- Controller:
- Sensors / modules:
- Communication:
- Programming language:
- Software / tools:

**Key functions**

- Feature 1
- Feature 2
- Feature 3

**Explore the project**

➡️ [OPEN PROJECT DOCUMENTATION](./Your_Project_Folder/)

</details>
```

</details>

---

## 📚 Project Documentation Approach

Each project should provide the information needed to understand and reproduce its work, where applicable:

- Project overview and objectives
- Hardware list and connection details
- Firmware and application source code
- System architecture or workflow
- Installation and configuration instructions
- Test results, screenshots, and demonstration evidence
- Troubleshooting information

---

## 👨‍💻 About

**Mahidhar Reddy**  
*Embedded Systems · Microcontrollers · Firmware Development · Hardware Interfacing · IoT*

This repository documents my hands-on learning and development in embedded systems. It brings together hardware and software work, with an emphasis on practical implementation, clear documentation, and continuous improvement.

<div align="center">

[![GitHub Profile](https://img.shields.io/badge/VIEW%20GITHUB%20PROFILE-Code--with--Mahidhar-181717?style=for-the-badge&logo=github)](https://github.com/Code-with-Mahidhar)

**Thanks for visiting!**

</div>
