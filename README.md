# Edge-Based RFID Attendance System

This project implements a distributed, edge-based RFID attendance system using multiple ESP32 nodes.
Two RFID-enabled end nodes capture card UIDs and forward them to a central edge node, which validates access and logs attendance to a cloud-hosted Google Sheet.

The system demonstrates edge computing, device-to-device communication, and cloud logging in an embedded IoT environment.

---

## System Overview

- 2 end nodes read RFID cards and forward UIDs over HTTP
- A single edge node validates IDs and makes access decisions
- Attendance data is logged to Google Sheets in real time
- Operates on a local Wi-Fi network with sub-second local latency

---

## Key Features

- Distributed ESP32 architecture with centralised validation
- HTTP retry logic on end nodes — retries up to 3 times with exponential backoff if the edge node is unreachable
- Offline queue on the edge node — failed Google Sheets logs are saved to SPIFFS flash and retried automatically on the next scan
- WiFi reconnection handling on end nodes
- Support for multiple entry points
- Scalable design — additional end nodes can be added without modifying the edge node

---

## Hardware

- ESP32 (edge node)
- ESP32 × 2 (end nodes)
- RC522 RFID readers
- Servo motor (access control demonstration)

---

## Software Stack

- Arduino framework
- ESP32 Wi-Fi + HTTP client/server
- SPIFFS (onboard flash filesystem for offline queue)
- Google Apps Script (cloud logging)

---

## Running the Project

Flash `edge_node/edge_node.ino` to the edge node ESP32 and `end_node/end_node.ino` to each end node.
Set your Wi-Fi credentials, Google Script URL, and edge node IP in the respective files before flashing.

```bash
# In each .ino file replace:
YOUR_WIFI               → your network SSID
YOUR_PASSWORD           → your network password
YOUR_GOOGLE_SCRIPT_URL  → deployed Apps Script web app URL
EDGE_NODE_IP            → local IP of the edge node ESP32
```

---

## Use Cases

- Classroom or lab attendance
- Multi-door access control
- Edge-based IoT data logging# Edge-Based RFID Attendance System

This project implements a distributed, edge-based RFID attendance system using multiple ESP32 nodes.
Two RFID-enabled end nodes capture card UIDs and forward them to a central edge node, which validates access and logs attendance to a cloud-hosted Google Sheet.

The system demonstrates edge computing, device-to-device communication, and cloud logging in an embedded IoT environment.

---

## System Overview

- 2 end nodes read RFID cards and forward UIDs over HTTP
- A single edge node validates IDs and makes access decisions
- Attendance data is logged to Google Sheets in real time
- Operates on a local Wi-Fi network with sub-second local latency

---

## Key Features

- Distributed ESP32 architecture with centralised validation
- HTTP retry logic on end nodes — retries up to 3 times with exponential backoff if the edge node is unreachable
- Offline queue on the edge node — failed Google Sheets logs are saved to SPIFFS flash and retried automatically on the next scan
- WiFi reconnection handling on end nodes
- Support for multiple entry points
- Scalable design — additional end nodes can be added without modifying the edge node

---

## Hardware

- ESP32 (edge node)
- ESP32 × 2 (end nodes)
- RC522 RFID readers
- Servo motor (access control demonstration)

---

## Software Stack

- Arduino framework
- ESP32 Wi-Fi + HTTP client/server
- SPIFFS (onboard flash filesystem for offline queue)
- Google Apps Script (cloud logging)

---

## Running the Project

Flash `edge_node/edge_node.ino` to the edge node ESP32 and `end_node/end_node.ino` to each end node.
Set your Wi-Fi credentials, Google Script URL, and edge node IP in the respective files before flashing.

```bash
# In each .ino file replace:
YOUR_WIFI               → your network SSID
YOUR_PASSWORD           → your network password
YOUR_GOOGLE_SCRIPT_URL  → deployed Apps Script web app URL
EDGE_NODE_IP            → local IP of the edge node ESP32
```

---

## Use Cases

- Classroom or lab attendance
- Multi-door access control
- Edge-based IoT data logging