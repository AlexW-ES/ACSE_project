# 🚴 ACSE_project

**ACSE** (*Assisted Cycling System Eembedded*) is my personal embedded cycling computer project, combining standard and advanced cycling features (GPS turn-by-turn navigation, speed, vertical drop, etc.) with embedded AI to track key physiological metrics (power, effort, fatigue, and training load) and provide real-time feedback on the cyclist's physiological state.

---

## 🎯 Overview

In this project the system relies on a **dual-MCU architecture**:
* A **STM32H753ZI** running **FreeRTOS** handles deterministic sensor polling (I2C/UART/DMA), LVGL graphics rendering, and embedded AI inference.
* An **ESP32-WROOM-32E** offloads the entire Bluetooth Low Energy (BLE) stack, managing external sensor pairing/bonding and smartphone communication without impacting real-time tasks on the main controller.

  💡 *Development note:* Built as a hands-on hobby and learning project, using ClaudeAI as a technical guide to understand, learn, and explore embedded concepts and structure milestones (as I had not covered all of these topics in IUT, where I exclusively worked on PIC microcontrollers, or earlier), while manually retyping the entire codebase myself, debating technical solutions, and testing implementations to stay actively engaged with the logic and embedded systems concepts (full core documentation and comments will be added once the core features are finalized).

---

## 🏗️ System Architecture

<img width="871" height="628" alt="image" src="https://github.com/user-attachments/assets/31677dbc-1c1c-4b08-9e13-af66482aad2e" />

---

## 🧩 Hardware Components & Roles

### Microcontroller
* **STM32H753ZI (Nucleo-144):** Central brain of the system; handles FreeRTOS tasks, sensor fusion, LVGL graphics rendering, local I/O, and embedded AI execution.
* **ESP32-WROOM-32E:** Wireless bridge between Bluetooth Low Energy (BLE) devices (smartphone app, HR sensor `0x180D`, RPM sensor `0x1816`) and the STM32; manages BLE connections, pairing, bonding, and auto-reconnection.

### UI Shield
* **RVA35HI-Nucleo144 Rev1.1 (Riverdi Touchscreen):** Capacitive touchscreen (`ILI9488` + `ILI2130`) displaying 6 main ride pages, 4 AI overlay pages, and a system overlay (including sensor pairing).

### GPS
* **u-blox NEO-M8N-0-10:** Provides cyclist speed, UTC time, latitude, and longitude for GPX tracking and slope/steep calculations.

### Embedded Sensors
* **BME280:** Measures ambient temperature and barometric pressure to compute accurate altitude and vertical drop.
* **BH1750:** Measures ambient light intensity for automatic display backlight adjustment.
* **MPU6050:** 6-axis accelerometer and gyroscope used to detect bike acceleration and inclination on climbs/descents.

### System Input/Output
* **PB1:**
* **PB2:**
*  **PB3:** 
* **74HC595 + HR Zone LEDs:** Shift-register-driven 5-LED bar graph indicating the current Heart Rate training zone.
* **Buzzer:** Provides audio alerts and user feedback.
* **System State RGB LED:** Displays overall system status.

---

## ✨ Key Features

* **Real-Time Cycling Telemetry:** Speed, averages, barometric altitude, vertical drop, slope inclination, and GPS positioning.
* **Embedded AI Physiological Tracking:** Real-time estimation of power, effort, fatigue, and training metrics.
* **Multi-Page Touchscreen Interface:** 6 main screens + AI and system overlays built with LVGL / SquareLine Studio.
* **BLE Sensor & App Connectivity:** Automatic pairing, bonding, and reconnection for external HR/RPM sensors and smartphone synchronization.
* **Navigation & Post-Ride Analytics *(Planned)*:** Turn-by-turn GPX guidance, TSS calculation, and `.FIT` file export.

---

## 🗂️ Repository Structure

```text
ACSE_project/
├── Core/                           # STM32 main application code (FreeRTOS tasks, drivers, UI logic)
├── Drivers/                        # STM32H7 HAL & CMSIS drivers
├── Middlewares/                    # Third-party libraries (FreeRTOS, LVGL)
├── ACSE_CONN_BRIDGE_ESP32_V1.0/    # ESP32 BLE connection bridge firmware
└── project_ACSE_V1.1.ioc           # STM32CubeMX pinout & peripheral configuration
```

## 🗺️ Status Roadmap

[✅] Stage 1: Selection of the hardware components

[✅] Stage 2: Configuration of STM32H7 pinout, Timer, FreeRTOS, USART, I2C, SPI and DMA on STM32CubeMX

[✅] Stage 3: Creation of the User Interface with LVGL on SquareLine Studio and implementation with touch in STM32CubeIDE

[✅] Stage 4: Embedded sensors and GPS programmation

[✅] Stage 5: ESP32 BLE connection bridge and connection mechanics (bonds, pairing, auto-reconnect)

[🛠️] Stage 6: Hardware output programmation (push buttons, buzzer, HR zone LEDs and system state RGB LED)

[⚙️] Stage 7: FreeRTOS tasks, mutexes and queues programming (progress while coding)

[🛠️] Stage 8: Embedded AI for training (data collect, AI training, integration)

[📋] Stage 9: Premium Features (GPX, TSS, .FIT generation)

[📋] Stage 10: Smartphone app (BLE, realtime dashboard, with Flutter)

[📋] Stage 11: PCB, 3D enclosure and casing design

[📋] Stage 12: Smartphone app premium features
