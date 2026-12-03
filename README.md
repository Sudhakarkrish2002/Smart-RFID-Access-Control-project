# Smart RFID Access Control System Using NodeMCU ESP8266, RC522 & KiwisIoT

## 1. Project Overview

The **Smart RFID Access Control System** is an IoT-based security project that uses an RFID RC522 reader and NodeMCU ESP8266 to control access based on RFID card authentication.

When a user scans an RFID card, the NodeMCU reads its unique ID (UID) and checks whether it is registered as an authorized card.

- **Authorized card:** Green LED turns ON and the buzzer gives one short beep.
- **Unauthorized card:** Red LED turns ON and the buzzer gives two short beeps.

The system also sends access information to the **KiwisIoT cloud platform**, where users can monitor access status and scan statistics through a live dashboard.

## 2. Project Objectives

- Develop an RFID-based access control system.
- Authenticate users using unique RFID card IDs.
- Provide visual and audio feedback for access results.
- Monitor access activity through the KiwisIoT platform.
- Count total, authorized, and unauthorized scans.
- Demonstrate IoT-based security monitoring.

## 3. Required Components

| S.No | Component | Quantity |
|---|---|---:|
| 1 | NodeMCU ESP8266 Development Board | 1 |
| 2 | RFID RC522 Reader Module | 1 |
| 3 | RFID Cards / Tags | 2–5 |
| 4 | Green LED | 1 |
| 5 | Red LED | 1 |
| 6 | Active Buzzer Module | 1 |
| 7 | 220Ω Resistors | 2 |
| 8 | Jumper Wires | 1 Set |
| 9 | Micro USB Cable | 1 |

## 4. Hardware Description

### NodeMCU ESP8266
The NodeMCU ESP8266 is the main controller. It processes RFID information, controls the LEDs and buzzer, and communicates with the KiwisIoT cloud platform over Wi-Fi.

### RFID RC522 Reader
The RC522 is an RFID reader module that communicates with RFID cards or tags using a 13.56 MHz radio frequency. It reads the unique identifier (UID) of a scanned card.

### RFID Cards / Tags
Each RFID card contains a unique UID. The system compares the scanned UID with the authorized UID list stored in the program.

### Green LED
Indicates that access has been granted.

### Red LED
Indicates that access has been denied.

### Active Buzzer Module
Provides audio feedback when an RFID card is scanned.

## 5. Circuit Connections

### RFID RC522 to NodeMCU

| RC522 Pin | NodeMCU Pin |
|---|---|
| SDA / SS | D2 |
| SCK | D5 |
| MOSI | D7 |
| MISO | D6 |
| RST | D1 |
| 3.3V | 3V3 |
| GND | GND |

### LED Connections

| Component | NodeMCU Connection |
|---|---|
| Green LED Anode | D0 through 220Ω resistor |
| Green LED Cathode | GND |
| Red LED Anode | D3 through 220Ω resistor |
| Red LED Cathode | GND |

### Buzzer Connections

| Buzzer Pin | NodeMCU Connection |
|---|---|
| Signal / IN | D4 |
| VCC | According to module voltage rating |
| GND | GND |

**Important:** The RC522 module must be powered using 3.3V, not 5V. D3 and D4 are boot-sensitive ESP8266 pins, so check that connected circuits do not interfere with startup. Use a suitable driver if the buzzer draws more current than the GPIO can safely provide.

## 6. Software Requirements

| Software / Library | Purpose |
|---|---|
| Arduino IDE | Programming the NodeMCU |
| ESP8266 Board Package | NodeMCU board support |
| ESP8266WiFi Library | Wi-Fi connectivity |
| SPI Library | Communication with RC522 |
| MFRC522 Library | RFID card reading |
| KiwisIoT Library | Cloud communication |

## 7. KiwisIoT Platform Configuration

Create a device and dashboard in the KiwisIoT platform. Configure the following four channels.

| Channel Number | Widget Name | Widget Type | Data |
|---|---|---|---|
| 1 | Access Status | LED Indicator / Status | 1 = Authorized, 0 = Unauthorized |
| 2 | Total Scans | Value / Counter | Total RFID scans |
| 3 | Authorized Access | Value / Counter | Successful scans |
| 4 | Unauthorized Access | Value / Counter | Rejected scans |

### Dashboard Monitoring

The dashboard displays:

- Current access status.
- Total number of RFID scans.
- Number of authorized accesses.
- Number of unauthorized accesses.

## 8. Programming the NodeMCU

Install the required libraries in Arduino IDE and select the appropriate ESP8266 NodeMCU board.

Update the following details in the source code:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

const char* topic = "YOUR_KIWISIOT_TOPIC_ID";
```

Replace the sample authorized UIDs with the UIDs of your actual RFID cards.

```cpp
const String authorizedUIDs[] = {
  "YOUR_AUTHORIZED_UID_1",
  "YOUR_AUTHORIZED_UID_2"
};
```

Upload the program to the NodeMCU and open the Serial Monitor at 115200 baud to view scanned card UIDs and access results.

## 9. Project Working Procedure

1. Power ON the NodeMCU ESP8266.
2. The NodeMCU initializes the RFID reader and connects to Wi-Fi.
3. The user scans an RFID card near the RC522 reader.
4. The RC522 reads the card's unique UID.
5. The NodeMCU compares the UID with the authorized UID list.
6. If the UID matches, access is granted.
7. If the UID does not match, access is denied.
8. The appropriate LED and buzzer indicate the result.
9. Scan statistics and access status are sent to KiwisIoT.
10. The dashboard displays the updated information.

## 10. Access Indication

| Scan Result | Green LED | Red LED | Buzzer |
|---|---|---|---|
| Authorized Card | ON | OFF | One short beep |
| Unauthorized Card | OFF | ON | Two short beeps |

The LED indication remains active briefly and then turns OFF.

## 11. KiwisIoT Data Configuration

The NodeMCU sends the following values to the cloud dashboard:

| Channel | Data Sent |
|---|---|
| 1 | Access status |
| 2 | Total scans |
| 3 | Authorized scans |
| 4 | Unauthorized scans |

The access status uses the following values:

- `1` – Authorized access.
- `0` – Unauthorized access.

## 12. Testing and Expected Results

| Test Case | Input | Expected Result |
|---|---|---|
| 1 | Authorized RFID card | Access granted |
| 2 | Unauthorized RFID card | Access denied |
| 3 | Authorized card scan | Green LED and one beep |
| 4 | Unauthorized card scan | Red LED and two beeps |
| 5 | Multiple card scans | Scan counters increase |
| 6 | Wi-Fi connection | Device connects to KiwisIoT |
| 7 | Dashboard monitoring | Updated values displayed |

## 13. Applications

- Smart door access control.
- Office entry management.
- Laboratory access control.
- College and school security systems.
- Restricted-area access monitoring.
- Smart building security.

## 14. Future Enhancements

- Add an electronic door lock using a relay.
- Maintain a cloud-based access history.
- Add user registration through an admin dashboard.
- Send notifications for unauthorized access.
- Add multiple access levels for different users.
- Generate daily and monthly access reports.

## 15. Conclusion

The Smart RFID Access Control System provides a simple and effective approach to RFID-based authentication using NodeMCU ESP8266 and RC522. It uses LEDs and a buzzer to indicate access results and integrates with KiwisIoT for cloud-based monitoring.

This project demonstrates how embedded systems, RFID technology, Wi-Fi connectivity, and IoT dashboards can be combined to develop a smart security solution.


Hackster url : https://www.hackster.io/sudhakarnatarajan501/smart-rfid-access-control-with-nodemcu-kiwisiot-81a39b
