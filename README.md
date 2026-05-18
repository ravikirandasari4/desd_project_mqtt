# iot-home-automation-mqtt
IoT-based Home Automation System using MQTT for Remote Monitoring, Security, and Environmental Sensing

## Overview

This project implements a smart home automation system using an **ESP8266** microcontroller and the **MQTT** protocol. The firmware publishes sensor data and listens for remote control commands through a Mosquitto MQTT broker.

The `Application` folder contains the Arduino sketch split across multiple `.ino` files and integrates:
- DHT11 temperature sensor
- PIR motion sensor
- MQ2 smoke sensor
- HC-SR04 ultrasonic sensor
- MQTT publish/subscribe communication

---

## Code Structure

The main sketch is built from these files inside `Application`:
- `communicationPubSub.ino` — main setup, Wi-Fi, MQTT connection, and loop logic
- `reconnect.ino` — MQTT reconnect and topic subscription handler
- `dth_temp.ino` — temperature publishing function
- `pir.ino` — PIR alarm detection and publishing
- `smoke.ino` — smoke/fire detection and publishing
- `sonic.ino` — ultrasonic range measurement and publish logic

---

## Key Features

- **Temperature monitoring** using a DHT11 sensor
- **Motion alarm system** using a PIR sensor
- **Fire/smoke detection** using an MQ2 sensor
- **Ultrasonic presence detection** using HC-SR04
- **MQTT-based remote control** and event publishing
- **ESP8266 integration** with Mosquitto broker

---

## MQTT Topics Used

The firmware publishes data on these topics:
- `temp` — publishes temperature values as strings
- `pir` — publishes motion status: `ALARM` or `___`
- `fire` — publishes `FIRE` when smoke is detected
- `esp8266` — publishes `SONIC_HIGH` / `SONIC_LOW` based on ultrasonic range

The firmware subscribes to these topics:
- `esp8266`
- `secure`
- `fire`
- `sonic`

Supported command payloads include:
- `pir` — enables PIR detection mode
- `sonic_hi`, `sonic_lo` — control ultrasonic LED state
- `on`, `off` — toggle ultrasonic monitoring behavior

---

## Hardware Connections

### ESP8266 GPIO mapping
- D3 — DHT11 data pin
- D7 — PIR sensor input
- D0 — PIR status LED output
- D4 — Sonic LED control
- D2 — HC-SR04 trigger pin
- D1 — HC-SR04 echo pin
- A0 — MQ2 smoke sensor analog input

---

## Firmware Configuration

These values are hard-coded in `communicationPubSub.ino` and should be updated for your network:
- `ssid` — Wi-Fi network name
- `password` — Wi-Fi password
- `mqttServer` — MQTT broker IP address
- `mqttPort` — MQTT broker port (default `1883`)
- `mqttUser` / `mqttPassword` — MQTT credentials

Current defaults in the code:
- `ssid = "OnePlus_3T"`
- `password = "only*4#U"`
- `mqttServer = "192.168.43.211"`
- `mqttUser = "pi"`
- `mqttPassword = "pi"`

---

## Getting Started

1. Install the **Arduino IDE** and add ESP8266 board support.
2. Connect the sensors and ESP8266 according to the pin mapping above.
3. Update Wi-Fi and MQTT broker settings in `communicationPubSub.ino`.
4. Open the project in Arduino IDE and upload the sketch to the ESP8266.
5. Run a Mosquitto broker on the Raspberry Pi or local network.
6. Use an MQTT client or dashboard app to subscribe to the topics and send control commands.

---

## Software Requirements

- Arduino IDE with ESP8266 board support
- Mosquitto MQTT broker
- MQTT client app (for testing)

---

## Notes

- The application combines sensor reading and MQTT communication into one integrated sketch.
- The `Application` folder files are merged by the Arduino build process into a single firmware image.
- Update the MQTT broker IP and credentials before deploying.

---

## Project Members

- **B. Shilpa Sopan**
- **D. Ajay**
- **D. Ravi Kiran**

---

## License

This project is intended for **academic and learning purposes**.
