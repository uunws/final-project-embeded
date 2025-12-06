# 👏 Smart Sound-Reactive Lighting System (IoT Enabled)

![Project Status](https://img.shields.io/badge/Status-Completed-success?style=for-the-badge&logo=github)
![Hardware](https://img.shields.io/badge/Hardware-STM32_Nucleo--F411RE-blue?style=for-the-badge&logo=stmicroelectronics)
![Bridge](https://img.shields.io/badge/Bridge-ESP32-green?style=for-the-badge&logo=espressif)
![Cloud](https://img.shields.io/badge/Cloud-NETPIE_2020-orange?style=for-the-badge)

> **"Lighting control at the clap of your hands... intelligently."**
> An embedded system project that combines STM32 logic, analog sensors, and Cloud connectivity.

---

## 📖 Overview
This project is not just a clap switch. It is an **Environment-Aware Smart Lighting System**.
It utilizes the computing power of **STM32** to process analog signals from microphones and light sensors, deciding when to turn on the light based on ambient conditions. It then communicates with **ESP32** to sync data with the **NETPIE 2020 Cloud**, allowing for real-time monitoring and historical data analysis.

---

## ✨ Key Features

### 🧠 Intelligent Logic
- **👏 Peak Detection:** Uses a sampling algorithm to detect sharp sound spikes (claps) while ignoring background noise.
- **🌑 Day/Night Mode:** Automatically disables the light trigger during the day to save energy.
- **🛡️ Safety Cut-off:** If the light is on and the sun comes up (or room gets bright), the system forces the light OFF immediately.

### ☁️ IoT Connectivity
- **📡 Real-time Dashboard:** Monitor Light status (ON/OFF), LDR intensity, and System Mode via Web Dashboard.
- **📊 Data Logging:** Historical data visualization (Graph) using **NETPIE Feed** to track usage over time.
- **⚡ JSON Communication:** Structured data transmission between MCU and Cloud.

---

## ⚙️ System Architecture

```mermaid
graph LR
    subgraph Sensors
    MIC[🎤 Microphone]
    LDR[☀️ LDR Sensor]
    end

    subgraph "Processing Unit"
    STM[📟 STM32 Nucleo-F411RE]
    end

    subgraph "IoT Gateway"
    ESP[📶 ESP32-S3]
    end

    subgraph "Cloud Platform"
    NET[☁️ NETPIE]
    end

    MIC -->|Analog Signal| STM
    LDR -->|Analog Signal| STM
    STM -->|Logic Control| LED[💡 RGB LED]
    STM -->|JSON via UART| ESP
    ESP -->|MQTT Protocol| NET
```
-----

## 🛠️ Hardware & Wiring

### Components List

| Component | Description |
|-----------|-------------|
| **STM32 Nucleo-F411RE** | Main Microcontroller (Logic & Sensor Reading) |
| **ESP32-S3** | Wi-Fi Bridge (UART to MQTT) |
| **Microphone Module** | KY-037/038 (Sound Sensor) |
| **LDR Module** | Light Dependent Resistor |
| **RGB LED** | Output Actuator |

### 🔌 Pin Mapping

#### 1\. STM32 (Nucleo-F411RE)

| Pin | Component | Note |
|-----|-----------|------|
| **PA0** | LDR Sensor | ADC Input |
| **PA1** | Mic Sensor | ADC Input |
| **PA9** | ESP32 RX | UART TX |
| **PA10**| ESP32 TX | UART RX |
| **PBx** | RGB LED | Digital Output |

#### 2\. ESP32 (Bridge)

| Pin | Component | Note |
|-----|-----------|------|
| **GPIO 16** | STM32 TX | UART RX (Receive Data) |
| **GPIO 17** | STM32 RX | UART TX (Send Data) |
| **GND** | STM32 GND | **Common Ground is required\!** |

-----

## 💻 Software & Implementation

### 📟 STM32 (STM32CubeIDE)

  - **ADC (Analog-to-Digital):** Reads sensor values.
  - **Peak Detection Algorithm:** Samples 100 values in a loop to find the maximum sound amplitude.
  - **UART Communication:** Sends system status as a JSON string:
    ```json
    {"led":1, "ldr":2048, "mic":3000, "mode":"NIGHT"}
    ```

### 📶 ESP32 (Arduino IDE)

  - **JSON Parsing:** Uses `ArduinoJson` library to unpack data from STM32.
  - **NTP Time Sync:** Fetches real-time clock from the internet.
  - **MQTT Publisher:** Sends data to NETPIE 2020 (Shadow & Feed).

-----

## 📸 Dashboard Showcase

<img width="1228" height="694" alt="Screenshot 2568-12-06 at 23 44 27" src="https://github.com/user-attachments/assets/cc540375-538d-42e6-b668-3bd1125db330" />



-----

## 🚀 How to Run

1.  **Hardware Setup:** Connect all sensors and link STM32 with ESP32 via UART (ensure common ground).
2.  **STM32:** Flash the `main.c` code using STM32CubeIDE.
3.  **ESP32:** Update WiFi credentials and NETPIE tokens in `.ino` file, then flash using Arduino IDE.
4.  **Cloud:** Create a Device and Feed (`sensor_log`) in NETPIE 2020.
5.  **Enjoy:** Clap your hands in the dark to see the magic\! ✨

-----

## 👥 Team Members

  - **Nantaporn Phuaphanbun** - System Architect & Integration Lead
  - **Chayut Archamongkol** - Cloud Architecture & NETPIE 2020
  - **Chanatda Konchom** - STM32 Logic & Hardware Integration
  - **Khanapong Kamchoom** - ESP32 & Documentation & Testing

-----

*Created for Embedded Systems Final Project, 2025.*
