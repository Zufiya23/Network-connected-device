# Network-connected-device
# Task 03 - Network Connected Device

## Overview
This project uses an ESP32 with a DHT22 sensor to measure temperature and humidity, and sends the data to the cloud using MQTT over WiFi.

## Hardware Used
- ESP32
- DHT22 Temperature & Humidity Sensor
- Wokwi Simulator

## How It Works
1. ESP32 connects to WiFi.
2. It reads Temperature and Humidity from DHT22 every 5 seconds.
3. Data is published to an MQTT Broker.
4. Data can be viewed live on any MQTT Client like MQTTX.

## MQTT Details
- **Broker:** broker.emqx.io
- **Port:** 1883 (MQTT) / 8084 (WebSocket)
- **Topic:** college/task3/temp
- **Message Format:** Temp: 26.00 Hum: 47.00

## Key Features
- **Auto Reconnect:** If WiFi or MQTT disconnects, it automatically reconnects.
- **Offline Buffering:** If the network is down, data is saved and sent later when reconnected.
- **Live Monitoring:** Real-time data on MQTTX Dashboard.

## How to Run
1. Open the project in Wokwi.
2. Press Play to start the simulation.
3. Open MQTTX Web Client and connect to `broker.emqx.io`.
4. Subscribe to topic `college/task3/temp` to see live data.

## Output
![Screenshot](screenshot.png)
