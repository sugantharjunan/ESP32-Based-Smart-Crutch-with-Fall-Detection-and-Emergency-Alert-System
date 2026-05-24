# ESP32-Based Smart Crutch with Fall Detection and Emergency Alert System

## Overview

The **ESP32-Based Smart Crutch with Fall Detection and Emergency Alert System** is an assistive healthcare device designed for elderly and physically challenged individuals. The system improves user safety by detecting obstacles, monitoring sudden falls, sensing abnormal pressure on the crutch, and sending emergency SMS alerts using GSM communication.

This project combines multiple sensors with the ESP32 microcontroller to provide real-time monitoring and emergency assistance.

---

# Features

* Obstacle detection using Ultrasonic Sensor
* Fall detection using ADXL345 Accelerometer
* Pressure monitoring using FSR (Force Sensitive Resistor)
* Emergency alert button for instant help request
* GSM SMS alert system using SIM800L
* Vibration motor alert for nearby obstacles and abnormal pressure
* Real-time monitoring through Serial Monitor

---

# Components Used

| Component                   | Quantity    |
| --------------------------- | ----------- |
| ESP32 Development Board     | 1           |
| Ultrasonic Sensor (HC-SR04) | 1           |
| ADXL345 Accelerometer       | 1           |
| SIM800L GSM Module          | 1           |
| FSR Sensor                  | 1           |
| Vibration Motor             | 1           |
| Push Button                 | 1           |
| 100kΩ Resistor              | 1           |
| Jumper Wires                | As required |
| Power Supply                | 1           |

---

# Working Principle

## 1. Obstacle Detection

The ultrasonic sensor continuously measures the distance between the crutch and nearby objects. If an object is detected within 25 cm, the vibration motor activates for 3 seconds to alert the user.

---

## 2. Fall Detection

The ADXL345 accelerometer monitors sudden changes in movement and orientation. If the crutch remains tilted abnormally for more than 3 seconds, the system assumes a fall has occurred and sends an emergency SMS alert.

---

## 3. Pressure Monitoring

The FSR sensor detects pressure applied to the crutch. If unusually high pressure is detected, the system activates the vibration motor and sends an SMS notification.

---

## 4. Emergency Button

When the emergency push button is pressed, an instant emergency SMS is sent to the predefined mobile number.

---

# Pin Connections

| Component        | ESP32 Pin |
| ---------------- | --------- |
| Ultrasonic TRIG  | GPIO 27   |
| Ultrasonic ECHO  | GPIO 26   |
| Vibration Motor  | GPIO 25   |
| FSR Sensor       | GPIO 34   |
| Emergency Button | GPIO 32   |
| ADXL345 SDA      | GPIO 21   |
| ADXL345 SCL      | GPIO 22   |
| SIM800L TX       | GPIO 16   |
| SIM800L RX       | GPIO 17   |

---

# FSR Connection

```text
3.3V
 |
[ FSR ]
 |
 |-------> GPIO 34
 |
[100kΩ Resistor]
 |
GND
```

---

# Software Requirements

* Arduino IDE
* ESP32 Board Package
* Adafruit ADXL345 Library
* Adafruit Unified Sensor Library

---

# Arduino Libraries Required

Install the following libraries from Arduino Library Manager:

* Adafruit ADXL345
* Adafruit Unified Sensor

---

# How to Run

1. Connect all components correctly.
2. Install ESP32 board support in Arduino IDE.
3. Install required libraries.
4. Upload the code to ESP32.
5. Insert active SIM card into SIM800L module.
6. Open Serial Monitor at 115200 baud rate.
7. Test all sensors individually.

---

# Serial Monitor Output

The Serial Monitor displays:

* Ultrasonic distance
* ADXL345 X, Y, Z values
* Fall detection status
* FSR pressure values
* Button press status
* SMS sending status

---

# Applications

* Elderly assistance
* Rehabilitation support
* Disabled person safety
* Smart healthcare devices
* Emergency monitoring systems

---

# Future Improvements

* GPS location sharing
* Mobile app integration
* Cloud monitoring
* Rechargeable battery management
* Voice assistant support

---

# Advantages

* Improves user safety
* Real-time emergency response
* Portable and compact
* Low-cost healthcare solution
* Easy to use

---

# Conclusion

This project demonstrates a smart assistive crutch capable of detecting falls, obstacles, and emergency conditions using multiple sensors and GSM communication. The system enhances the safety and independence of elderly and disabled individuals through real-time monitoring and emergency alert features.

---
