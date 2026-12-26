
# 🔥 IoT-Based LPG Gas Monitoring & Safety System

## 📝 Overview

A smart IoT-based LPG gas monitoring system designed for **safety and convenience**. It monitors gas levels, detects leaks, and automates safety measures to help prevent accidents.

The system integrates multiple sensors, actuators, and IoT connectivity to provide real-time monitoring, automated safety responses, and remote alerts.

---

## 🚀 Features

- **⚠️ Gas Leakage Detection:** MQ-2 sensor detects gas leakage and triggers buzzer alerts.
- **🔒 Automatic Valve Shutoff:** Servo motor operates the gas knob mechanism when a leak is detected.
- **📊 Gas Level Monitoring:** Load cell and HX711 measure cylinder weight in real time.
- **🖥️ Display:** Shows gas levels and system status on an LCD/OLED screen.
- **🌡️ Environmental Monitoring:** Monitors temperature and humidity using DHT11/DHT22.
- **📡 Remote Monitoring:** IoT dashboard provides real-time system status.
- **📱 Alerts:** Sends notifications through an app or SMS.
- **📅 Gas Usage Tracking:** Estimates the next refill date using cylinder weight consumption trends.

---

## 🏗️ System Architecture

The ESP32 acts as the central controller. It collects sensor readings, processes the data, controls safety actuators, updates the display, and communicates with the IoT dashboard.

```mermaid id="lpg001"
flowchart TD
    A[MQ-2 Gas Sensor] --> E[ESP32 Controller]
    B[Load Cell + HX711] --> E
    C[DHT11 / DHT22] --> E

    E --> F[Gas Leakage Detection]
    E --> G[Gas Weight Calculation]
    E --> H[Temperature and Humidity Monitoring]

    F --> I[Buzzer and LED Alert]
    F --> J[Servo Motor - Valve Mechanism]

    G --> K[LCD / OLED Display]
    H --> K

    E <--> L[Wi-Fi Connectivity]
    L <--> M[IoT Cloud Dashboard]
    M --> N[Mobile App / SMS Notifications]
```

---

## 🔄 How It Works

### 1. Gas Leakage Detection

The MQ-2 sensor continuously monitors the surrounding air for combustible gases. The ESP32 reads the sensor output and checks it against a configured detection threshold.

If a potential gas leak is detected, the system activates an audible and visual alert.

```mermaid id="lpg002"
flowchart TD
    A[Start System] --> B[Read MQ-2 Sensor]
    B --> C[Process Sensor Reading]
    C --> D{Gas Level Above Threshold?}

    D -->|No| E[Normal Monitoring]
    E --> B

    D -->|Yes| F[Potential Gas Leak Detected]
    F --> G[Activate Buzzer]
    F --> H[Turn ON Warning LED]
    F --> I[Trigger Safety Response]
    I --> J[Send Remote Alert]
```

### 2. Automatic Valve Shutoff

When a potential gas leak is detected, the ESP32 sends a control signal to the servo motor to operate the valve or gas knob mechanism.

```mermaid id="lpg003"
flowchart TD
    A[Gas Leak Detected] --> B[ESP32 Processes Alert]
    B --> C[Send Servo Control Signal]
    C --> D[Servo Motor Operates Valve Mechanism]
    D --> E[Gas Supply Shutoff Attempt]
    E --> F[Activate Buzzer and LED]
    F --> G[Notify User]
```

### 3. Gas Level Monitoring

A load cell measures the weight of the LPG cylinder. The HX711 module amplifies and converts the load cell signal into digital readings that can be processed by the ESP32.

```mermaid id="lpg004"
flowchart TD
    A[LPG Cylinder] --> B[Load Cell]
    B --> C[HX711 Amplifier and ADC]
    C --> D[ESP32]
    D --> E[Calculate Cylinder Weight]
    E --> F[Update LCD / OLED]
    E --> G[Send Data to IoT Dashboard]
    G --> H[Track Gas Consumption]
    H --> I[Estimate Refill Date]
```

### 4. Environmental Monitoring

The DHT11/DHT22 sensor measures surrounding temperature and humidity. The ESP32 processes these readings and displays or uploads the information.

```mermaid id="lpg005"
flowchart TD
    A[DHT11 / DHT22 Sensor] --> B[Temperature and Humidity Readings]
    B --> C[ESP32]
    C --> D[Process Environmental Data]
    D --> E[LCD / OLED Display]
    D --> F[IoT Dashboard]
```

### 5. Remote Monitoring and Alerts

The ESP32 uses Wi-Fi connectivity to send sensor readings and system status to an IoT dashboard. Users can monitor the system remotely and receive notifications when an abnormal condition is detected.

```mermaid id="lpg006"
flowchart TD
    A[ESP32] --> B[Wi-Fi Connection]
    B --> C[IoT Cloud Platform]
    C --> D[Real-Time Dashboard]
    C --> E[Mobile App]
    C --> F[SMS / Push Notifications]

    G[Gas Leak Event] --> A
    A --> H[Send Emergency Status]
    H --> B
```

---

## 🛠️ Components

| Category | Components |
|---|---|
| Microcontroller | ESP32 |
| Gas Sensor | MQ-2 Gas Sensor |
| Environmental Sensor | DHT11 / DHT22 |
| Weight Measurement | Load Cell + HX711 |
| Actuators | SG90 Servo Motor, Buzzer, LEDs |
| Display | 0.96" I2C OLED / LCD |
| Connectivity | Wi-Fi |
| Other Components | Jumper Wires, Connectors, Enclosure, Mounting Plate / Weighing Platform |
| IoT & Cloud | Dashboard and Real-Time Alert Service |
| Power | Suitable regulated power source |

---

## 🔌 Overall System Workflow

```mermaid id="lpg007"
flowchart TD
    A[Power ON] --> B[Initialize ESP32 and Modules]
    B --> C[Read All Sensors]

    C --> D[MQ-2 Gas Reading]
    C --> E[Load Cell Reading]
    C --> F[Temperature and Humidity]

    D --> G{Potential Gas Leak?}

    G -->|Yes| H[Activate Safety Alerts]
    H --> I[Operate Servo Mechanism]
    H --> J[Send Remote Notification]

    G -->|No| K[Continue Normal Monitoring]

    E --> L[Calculate Gas Weight]
    F --> M[Process Environmental Data]

    K --> N[Update Display and Dashboard]
    L --> N
    M --> N

    N --> C
```

---

## 🔮 Future Improvements

- 📱 **Mobile App Integration:** Dedicated Android/iOS application for monitoring and alerts.
- ☁️ **Cloud Analytics:** Analyze gas consumption trends and generate predictive alerts.
- 🤖 **Smart Home Integration:** Integration with smart home and automation systems.
- 📈 **Improved Consumption Prediction:** More accurate refill-date estimation using historical weight data.
- 🔋 **Power Optimization:** Low-power operation and backup power support.
- 📊 **Historical Data Logging:** Store sensor readings and events for analysis.

---

## ⚠️ Safety Considerations

- This project is an educational prototype and must not be treated as a certified LPG safety device.
- MQ-2 readings are affected by calibration, temperature, humidity, and other gases. A sensor threshold alone cannot guarantee leak detection.
- A hobby servo motor and improvised gas-knob mechanism are not certified gas shutoff equipment. Use a professionally rated, fail-safe gas shutoff valve for any real installation.
- Do not test gas leakage using an actual LPG leak. Follow appropriate laboratory safety procedures.
- Keep electronics and potential ignition sources away from areas where flammable gas may accumulate.
- Real-world deployment requires professional design, testing, and applicable safety certification.

---

## 👥 Project

**IoT-Based LPG Gas Monitoring & Safety System**

An IoT-enabled safety and monitoring solution combining gas detection, cylinder weight measurement, automated response, and remote notifications.

---
