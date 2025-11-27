# 🌱 Smart Greenhouse IoT System (ESP32)


This project is an automated control system for a greenhouse ("Horta Inteligente"), developed using **C++** on an **ESP32**. It manages irrigation and ventilation based on sensor readings and communicates with a central server via **MQTT (SSL/TLS)**.

**Developed by:**

Maria Luisa

## 🚀 Key Features

* **Modular Architecture**: Code separated into logic managers (Sensors, Actuators, MQTT, Logic).
* **Dual Mode Operation**: 
    * **Automatic**: Autonomous control based on sensor thresholds.
    * **Manual**: Remote control via MQTT commands.
* **Connectivity**: 
    * Secure MQTT connection (MQTTS) with client certificate authentication.
    * JSON payload parsing using `ArduinoJson`.
    * Over-the-air (OTA) setpoint adjustments.
* **Hardware Abstraction**:
    * **Sensors**: DHT22 (Temp/Humidity), Capacitive Soil Moisture Sensors.
    * **Actuators**: Water Pumps, Solenoid Valves, Ventilation Fans.

## 🛠️ Hardware

* **Microcontroller**: ESP32 DevKit V1
* **Sensors**: 
    * 2x Capacitive Soil Moisture Sensors (Analog)
    * 1x DHT22 (Temperature & Air Humidity)
* **Actuators**:
    * Relay Module (4 channels) controlling Pumps and Fans.

## 📂 Project Structure

This project uses a modular C++ approach compatible with Arduino IDE:

* `Smart_Greenhouse.ino`: Main entry point and loop.
* `*_manager.cpp/h`: Hardware abstraction layers.
* `*_logic.cpp/h`: Control algorithms (Hysteresis for fan, Thresholds for irrigation).
* `mqtt_manager.cpp`: Handles Wi-Fi, SSL certificates, and MQTT pub/sub.

## ⚠️ Configuration Note

The file `config.h` (or similar) contains pin definitions. 
**Note:** WiFi credentials and SSL certificates have been sanitized for security. You must provide your own `secrets.h` or update the definitions before compiling.

## 📦 Dependencies

* `PubSubClient` (Nick O'Leary)
* `ArduinoJson` (Benoit Blanchon)
* `DHT sensor library` (Adafruit)