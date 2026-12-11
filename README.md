# 🔐 Smart Lock IoT (Arduino Uno + ESP8266)

An IoT-enabled smart door lock system featuring multi-factor authentication (Keypad PIN, Biometric Fingerprint, and RFID) alongside an embedded Wi-Fi Web Server for remote password management.

## ✨ Key Features
* **3-Factor Independent Authentication:**
  * **Keypad PIN (6 digits):** Entered via a 4x4 matrix keypad (`#` to submit, `*` to clear).
  * **Biometric Fingerprint:** Fast optical fingerprint scanning and matching.
  * **RFID Access:** 13.56 MHz contactless card authentication via MFRC522.
* **Web-Based Password Management:** ESP8266 hosts a local HTTP Web Server (Port `80`) providing endpoints (`/`, `/update`) to update access PINs via a web browser.
* **Security Intrusion Alarm:** Triggers a 3-second audible buzzer alarm after **5 consecutive failed** PIN or fingerprint attempts.
* **Real-Time Status Display:** 16x2 I2C LCD provides live feedback for PIN entry, authentication results, and door lock states.

---

## 🏗️ System Architecture & Hardware Pinout

The workload is distributed across two microcontrollers communicating over **UART Serial (9600 bps)**:

| Component | Microcontroller | Pinout / Interface | Function |
| :--- | :--- | :--- | :--- |
| **4x4 Matrix Keypad** | ESP8266 | Rows: `D1, D2, D3, D4` (`5, 4, 0, 2`)<br>Cols: `D5, D6, D7, D8` (`14, 12, 13, 15`) | 6-digit PIN input |
| **HTTP Web Server** | ESP8266 | Wi-Fi (Port `80`) | Password update interface |
| **RFID MFRC522** | Arduino Uno | `SS`: Pin `9`, `RST`: Pin `8` (SPI) | Contactless card reader |
| **Fingerprint Sensor** | Arduino Uno | `RX`: Pin `2`, `TX`: Pin `3` (`57600` bps) | Optical biometric matching |
| **16x2 I2C LCD** | Arduino Uno | `SDA`: `A4`, `SCL`: `A5` (Address `0x27`) | User feedback & system status |
| **Servo Motor** | Arduino Uno | Signal: Pin `10` | Deadbolt actuation (`0°` unlock, `90°`/`180°` lock) |
| **Active Buzzer** | Arduino Uno | Signal: Pin `6` | Audio feedback & intrusion alarm |
| **UART Bridge** | Uno ↔ ESP8266 | `RX/TX` (`9600` bps) | Transmits keypad input from ESP8266 to Uno |

---

## 📂 Repository Structure

```text
Smart-Lock-IoT/
├── esp8266/
│   └── esp8266.ino      # Wi-Fi connection, HTTP Web Server & 4x4 Keypad handler
├── Uno/
│   └── Uno.ino          # RFID, Fingerprint, LCD, Buzzer & Servo lock controller
└── README.md
