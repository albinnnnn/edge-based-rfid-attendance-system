# Edge-Based RFID Attendance System

This project implements a **distributed, edge-based RFID attendance system** using multiple ESP32 nodes.  
Two RFID-enabled end nodes capture card UIDs and forward them to a central edge node, which validates access and logs attendance to a cloud-hosted spreadsheet.

The system demonstrates **edge computing**, **device-to-device communication**, and **cloud logging** in an embedded IoT environment.

---

## System Overview

- 2 **end nodes** read RFID cards
- A single **edge node** validates IDs and makes access decisions
- Attendance data is logged to a cloud spreadsheet in real time
- Designed to operate on a local Wi-Fi network with minimal latency

---

## Key Features

- Distributed ESP32 architecture
- Centralized validation at the edge node
- Real-time attendance logging to Google Sheets
- Support for multiple entry points
- Simple HTTP-based communication
- Scalable design (more end nodes can be added)

---

## Hardware Used

- ESP32 (Edge Node)
- ESP32 (2 × End Nodes)
- RC522 RFID readers
- Servo motor (for access control demonstration)
- Jumper wires and power supply

---

## Software Stack

- Arduino framework
- ESP32 Wi-Fi stack
- HTTP client/server communication
- Google Apps Script (cloud logging)

---

## Use Cases

- Attendance systems
- Access control
- Multi-door authentication
- Edge-based IoT systems

---

