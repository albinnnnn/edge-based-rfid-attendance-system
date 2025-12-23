# Setup – Edge-Based RFID Attendance System

---

## Requirements

- ESP32 boards (1 edge node, 2 end nodes)
- RC522 RFID readers
- Servo motor
- 2.4 GHz Wi-Fi network

---

## Connections

**End Node (ESP32 + RC522)**  
- RC522 connected using SPI pins
- Power the RC522 with 3.3V

**Edge Node (ESP32 + Servo)**  
- Servo signal connected to a GPIO pin
- Servo powered using appropriate VCC and GND

---

## Configuration

- Set Wi-Fi SSID and password in all ESP32 programs
- Upload the edge node code and note its IP address
- Update the edge node IP in the end node code
- Add valid RFID UIDs in the edge node program
- Set the Google Apps Script URL for logging

---

## Running

1. Power all ESP32 boards
2. Scan an RFID card on any end node
3. Access is validated at the edge node
4. Attendance is logged to the spreadsheet
