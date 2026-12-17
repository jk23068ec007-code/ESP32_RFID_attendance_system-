# ESP32_RFID_attendance_system-RFID-Based Attendance System Using ESP32 with Google Sheets and SMS Alert via GSM

📌 Project Overview

The RFID-Based Attendance System is an automated attendance management project developed using ESP32. It uses RFID technology to identify students and automatically records their attendance in Google Sheets through Wi-Fi. The system also sends SMS notifications using a SIM800L GSM module.

The project reduces manual attendance work and provides digital attendance records with date and time.

🎯 Objectives

- Automate student attendance using RFID technology.
- Store attendance records in Google Sheets.
- Record attendance date and time automatically.
- Send SMS notifications through GSM.
- Display student information and attendance status on an LCD.

🔧 Hardware Components

Component| Purpose
ESP32 DevKit V1| Main controller
RC522 RFID Module| RFID card identification
RFID Cards| Student identification
16×2 I2C LCD| Display information
SIM800L GSM Module| SMS notifications
Buzzer| Audio indication
LM2596 Buck Converter| Voltage regulation
Power Supply| Power management

💻 Software and Technologies

- Arduino IDE
- Embedded C/C++
- ESP32 Programming
- Google Apps Script
- Google Sheets
- Wi-Fi Communication
- GSM Communication
- NTP Time Synchronization

⚙️ Working Principle

1. The student scans their RFID card using the RC522 reader.
2. ESP32 reads the unique identification number (UID).
3. The corresponding student information is identified.
4. The system obtains the current date and time using an NTP server.
5. Attendance details are transmitted to Google Sheets through Wi-Fi.
6. The SIM800L GSM module sends an SMS notification.
7. The LCD displays the student information and attendance status.
8. The buzzer provides an audio indication after scanning.

⭐ Key Features

- Automatic RFID-based student identification.
- Google Sheets attendance storage.
- Automatic date and time recording.
- GSM-based SMS notification.
- LCD-based information display.
- Buzzer indication.
- Wireless communication using ESP32.

📊 Applications

- Colleges and universities.
- Schools and educational institutions.
- Student attendance management.
- Smart classroom systems.

🔌 Hardware Pin Connections

RC522 RFID Module

RC522| ESP32
SDA / SS| GPIO 5
SCK| GPIO 18
MOSI| GPIO 23
MISO| GPIO 19
RST| GPIO 4

I2C LCD

LCD| ESP32
SDA| GPIO 21
SCL| GPIO 22

Other Connections

Component| ESP32
Buzzer| GPIO 25
SIM800L TXD| GPIO 16 (RX2)
SIM800L RXD| GPIO 17 (TX2)

📁 Project Structure

ESP32-RFID-Attendance-System/
│
├── ESP32_RFID_Attendance.ino
├── README.md
└── Project_Images/

🚀 Project Status

Completed – Hardware implementation and working demonstration.

👨‍💻 Project Domain

Electronics and Communication Engineering (ECE)

Technologies: Embedded Systems | IoT | RFID | GSM | Cloud Data Storage

⚠️ Important Note

Configure Wi-Fi credentials, Google Apps Script URL and GSM phone number before uploading the program. Do not publish private credentials or student personal information.
