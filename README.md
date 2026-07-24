# 🏠 IoT Based Home Automation Solution

An IoT-based Home Automation System developed using **Arduino**, **PICSimLab**, and the **Blynk IoT Platform** to simulate and control various household appliances remotely. The project demonstrates real-time monitoring, automation, and remote device control through a mobile application.

---

## 📌 Project Overview

This project simulates a smart home environment where users can monitor and control different home appliances using the **Blynk IoT mobile application**. The system communicates with an Arduino-based controller running in the **PICSimLab simulator**, enabling real-time control of lighting, temperature, and water tank management. :contentReference[oaicite:2]{index=2}

---

## 🚀 Features

### 💡 Smart Garden Lighting
- Automatic brightness control using an **LDR sensor**
- Adjusts lighting based on surrounding light intensity

### 🌡 Temperature Monitoring & Control
- Real-time temperature monitoring using **LM35**
- Displays temperature on both **CLCD** and **Blynk Gauge Widget**
- Remote Heater ON/OFF control
- Remote Cooler ON/OFF control

### 🚰 Smart Water Tank Management
- Monitor water level in real-time
- Control inlet and outlet valves remotely
- Automatic water level management
- Water level notifications

### ⚡ Safety Automation
- Automatically turns OFF heater when temperature exceeds **35°C**
- Automatically disables water inflow when the tank becomes full
- Sends notifications to the Blynk mobile application
- Displays alerts on CLCD

---

## 🛠 Hardware & Software

### Hardware
- Arduino UNO
- LM35 Temperature Sensor
- LDR Sensor
- CLCD Display
- LEDs
- Water Tank (Simulation)
- Heater & Cooler (Simulation)

### Software
- Embedded C
- Arduino IDE
- PICSimLab
- Blynk IoT Platform

---

## 📱 Blynk Mobile Dashboard

The mobile application provides:

- 🌡 Temperature Monitoring
- 💧 Water Level Monitoring
- 💡 Garden Light Automation
- 🔥 Heater Control
- ❄ Cooler Control
- 🚰 Inlet Valve Control
- 🚿 Outlet Valve Control
- 🔔 Real-time Notifications

---

## ⚙ System Workflow

```text
           Blynk Mobile App
                  │
        WiFi / IoT Communication
                  │
             Arduino UNO
        ┌─────────┼─────────┐
        │         │         │
      LDR       LM35     Water Tank
        │         │         │
   Garden      Heater/    Inlet &
    Lights      Cooler   Outlet Valve
                  │
               CLCD Display
```

---

## 📖 Project Modules

### 🌞 Garden Light Control
Automatically adjusts the brightness of garden lights based on ambient light intensity using an LDR sensor.

### 🌡 Temperature Control System
- Read temperature from LM35
- Display temperature on CLCD
- Display temperature on Blynk Gauge
- Heater/Cooler control through Blynk

### 🚰 Water Tank Automation
- Monitor water volume
- Control inlet valve
- Control outlet valve
- Automatic refill and overflow protection

---

## 💻 Technologies Used

- Embedded C
- Arduino Programming
- IoT
- Blynk Cloud
- PICSimLab
- Sensor Interfacing
- Serial Communication

---

## 🎥 Project Demonstration

📺 YouTube Demo

https://youtu.be/Ayh4dkbNwjA?si=iR9ZCn2Dw17_-NLF

---

## 📸 Project Highlights

✔ IoT Based Remote Monitoring

✔ Smart Home Automation

✔ Real-Time Sensor Monitoring

✔ Mobile Application Integration

✔ Automatic Threshold Control

✔ Embedded Systems Programming

✔ Simulation using PICSimLab

---

## 📚 Learning Outcomes

Through this project, I gained practical experience in:

- Embedded Systems Programming
- Sensor Interfacing
- IoT Application Development
- Arduino Programming
- Mobile Application Integration
- Real-time Monitoring
- Automation Logic Design
- Serial Communication
- PICSimLab Simulation

---

## 👨‍💻 Author

**Siddharth Kamble**

Electronics & Telecommunication Engineering

Embedded Systems | IoT | Firmware Development

---

⭐ If you found this project useful, don't forget to **Star** this repository.
