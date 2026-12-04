# ESP32 RFID Attendance Monitoring System

An RFID-based attendance system built using an ESP32. It scans registered RFID cards, verifies user access, and records attendance through Google Sheets.

## Overview

This project uses an ESP32 and an RFID reader to identify registered users through their RFID card UID. Once a card is scanned, the system checks it against a predefined list of authorized users.

If the card is recognized, access is granted and the attendance information is sent to Google Sheets through a Google Apps Script web app. An OLED display, LEDs, and a buzzer provide feedback during the scanning process.

## Self-Contributions
Developed the code for 
- RFID card scanning
- User verification
- OLED display updates
- LED and buzzer indicators
- Wi-Fi connectivity
- Attendance logging through Google Sheets
- Assisted with hardware wiring and component connections

## Features

- RFID card scanning and UID identification
- Whitelist-based user verification
- Attendance logging through Google Sheets
- OLED display for system status and scan results
- LED indicators for access status
- Buzzer notifications for successful and rejected scans
- Wi-Fi connectivity through ESP32

## Hardware Components

- ESP32 Development Board
- MFRC522 RFID Reader
- RFID Cards or Tags
- 1.3-inch SH1106 OLED Display (128x64)
- Red LED
- Green LED
- Passive Buzzer
- Jumper Wires

## Software and Libraries

- Arduino IDE
- ESP32 Arduino Core
- WiFi
- HTTPClient
- WiFiClientSecure
- MFRC522
- Adafruit GFX Library
- Adafruit SH110X Library
- SPI
- Wire

## How It Works

1. The ESP32 initializes the RFID reader, OLED display, LEDs, and buzzer.
2. It connects to a configured Wi-Fi network.
3. A user scans an RFID card.
4. The ESP32 reads the card UID and checks whether it exists in the registered user list.
5. If the card is authorized, the system displays an access-granted message and sends the user's information to Google Sheets.
6. If the attendance request succeeds, the green LED and buzzer indicate successful logging.
7. If the card is not registered, access is denied and the red LED and buzzer provide an alert.
8. The system returns to standby mode and waits for another scan.

## Cloud Integration

Google Sheets is used to store attendance records. The ESP32 sends the scanned card UID and corresponding user information to a Google Apps Script web app using an HTTP GET request over a secure Wi-Fi connection.

## Project Files

- `src/` - Arduino source code
- `images/` - Project photos and hardware setup
- `README.md` - Project documentation
