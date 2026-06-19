# Smart Solar Tracker (ESP32 IoT System)

## 📌 Overview

This project implements a smart solar tracking system using ESP32, combining real-time control, IoT communication, and an advanced web-based visualization interface.

The system dynamically adjusts the solar panel angle based on light intensity while providing both local and remote control via MQTT and a real-time web dashboard.

---

## ⚙️ System Architecture

### 1. Control Layer

* Closed-loop tracking using dual LDR sensors
* Proportional control algorithm (P-controller)
* Servo-based mechanical actuation

### 2. Communication Layer

#### MQTT Interface

* Remote control via topics:

  * `solar/cmd/mode`
  * `solar/cmd/angle`
* Telemetry publishing:

  * Voltage, Current, Power, Angle, Mode

#### HTTP Web Server

* Runs on ESP32 (port 80)
* Provides:

  * Real-time dashboard
  * REST-like API endpoints:

    * `/getData`
    * `/setMode`
    * `/setAngle`

---

## 🖥️ Web Dashboard Features

* Real-time 3D solar panel visualization
* Virtual sun tracking (overhead arc simulation)
* Live telemetry charts
* Manual/Auto mode switching
* Servo control via slider

---

## 📡 Telemetry System

Measured and streamed parameters:

* Voltage (ADC-based scaling)
* Current (simulated / placeholder)
* Power calculation (P = V × I)
* LDR sensor readings

---

## 🔧 Hardware Components

* ESP32
* 2x LDR sensors
* Servo motor
* OLED display (SSD1306)
* Voltage sensing circuit

---

## 🧠 Key Design Concepts

* Non-blocking architecture (millis-based timing)
* Dual communication protocols (MQTT + HTTP)
* Embedded web UI rendering (PROGMEM HTML)
* State-based control (Auto vs Manual)

---

## 🚀 Features

* Autonomous solar tracking
* Remote control via MQTT
* Local control via Web UI
* Real-time telemetry visualization
* Fail-safe manual override

---

## ⚠️ Notes

* MQTT broker: public (HiveMQ)
* Current measurement is simulated (for demo)
* Designed for scalability (can integrate cloud easily)

---

## 🔮 Future Improvements

* Replace simulated current with real sensor (INA219)
* Add MPPT algorithm
* Secure MQTT (TLS)
* Data logging (SD card / cloud)
* Mobile app integration

---

## 📜 License

MIT License

