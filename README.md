# AgriBot: Smart Remote-Controlled Irrigation Car

AgriBot is an IoT-enabled, remote-controlled smart agricultural vehicle built using the ESP8266 platform. It combines mobility, motorized sensor deployment, and on-demand irrigation control via an integrated local web server, offering a targeted solution for modern precision farming.

---

## Project Overview

AgriBot provides a mobile platform designed to monitor soil conditions and deliver water precisely where needed. By hosting its own interactive web panel, the vehicle can be steered remotely through a field. Once in position, a servo-mechanism dips the soil moisture sensor into the ground to read real-time moisture levels. Depending on the readings, users can trigger the on-board water pump to irrigate the crops, ensuring efficient water management.

---

## Problem Statement

Traditional agricultural practices frequently struggle with inefficient water management:
* **Over-watering or Under-watering**: Irregular watering practices lead to soil degradation, high water bills, or crop death.
* **Labor-Intensive Monitoring**: Manually taking soil samples or moisture measurements across large agricultural fields is time-consuming and labor-intensive.
* **Lack of Targeted Irrigation**: Conventional sprinklers irrigate broad areas indiscriminately, regardless of localized soil dryness.

**AgriBot** addresses these issues by offering a mobile, targeted, and easy-to-use irrigation and soil monitoring system.

---

## Features

* **Remote Driving Interface**: Drive the vehicle forward, backward, left, right, and perform diagonal steering adjustments directly from a browser-based dashboard.
* **Motorized Soil Sampling**: Features a servo-driven robotic arm that lowers (dips) the soil moisture sensor into the soil and raises it after measurement.
* **Live Soil Moisture Streaming**: Sends live analog soil moisture data back to the dashboard every 2 seconds.
* **Wireless Water Pump Control**: Toggles a 5V relay to activate or deactivate the irrigation pump on command.
* **Dual WiFi Modes**:
  * **Station Mode (STA)**: Attempts to connect to an existing local WiFi network.
  * **Access Point Mode (AP)**: Falls back to hosting its own WiFi network named `IrrigationCar` if no external WiFi is detected.
* **Over-The-Air (OTA) Updates**: Wirelessly upload firmware changes without requiring a physical USB connection.

---

## Hardware Components

* **Microcontroller**: ESP8266 Board (NodeMCU or similar)
* **Motor Driver**: L298N Dual H-Bridge Motor Driver
* **Chassis Motors**: 4 x DC Gear Motors (differential tank steering configuration)
* **Soil Sensor**: Analog Soil Moisture Sensor
* **Arm Actuator**: Servo Motor (for sensor dipping)
* **Irrigation Relay**: 5V Single-Channel Relay Module
* **Irrigation Pump**: 5V Submersible Water Pump & silicone tubing
* **Status LEDs**: WiFi status and pump activity indicator
* **Power Source**: Li-ion Rechargeable Battery Pack

---

## Software Used

* **Arduino IDE**: For developing and uploading the firmware.
* **ESP8266 Arduino Core**: Support package for running Arduino code on ESP8266.
* **Embedded UI**: HTML5, CSS3, and JavaScript embedded directly inside the firmware code.
* **Libraries**:
  * `<ESP8266WiFi.h>` (WiFi connectivity)
  * `<ESP8266WebServer.h>` (Local Web Server routing)
  * `<ArduinoOTA.h>` (Over-The-Air updates)
  * `<Servo.h>` (Servo motor control)

---

## Folder Structure

```text
Agribot/
├── README.md               # Project documentation (this file)
├── LICENSE                 # MIT License terms
├── .gitignore              # Excluded build files and private directories
├── firmware/
│   └── esp8266/
│       └── esp8266.ino     # Arduino firmware sketch
├── images/                 # Directory for storing project gallery photographs
└── private_assets/         # (Excluded) Local folder containing documentation and report files
```

---

## Installation & Upload Instructions

### 1. Board Package Configuration
1. Open the **Arduino IDE**.
2. Go to **File** > **Preferences**.
3. In **Additional Boards Manager URLs**, paste:
   ```text
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
4. Go to **Tools** > **Board** > **Boards Manager**, search for `esp8266`, and click **Install**.

### 2. Prepare the Code
1. Open the project firmware at `firmware/esp8266/esp8266.ino`.
2. Locate the following lines and configure your WiFi credentials:
   ```cpp
   String sta_ssid = "YOUR_WIFI_SSID";          // Replace with your WiFi SSID
   String sta_password = "YOUR_WIFI_PASSWORD";  // Replace with your WiFi Password
   ```

### 3. Uploading
1. Connect your ESP8266 board to the computer using a micro-USB cable.
2. Go to **Tools** > **Board** and select your board (e.g., `NodeMCU 1.0 (ESP-12E Module)`).
3. Go to **Tools** > **Port** and select the active COM port.
4. Click the **Upload** button.

---

## Usage

1. **Powering On**: Turn on the power supply to the ESP8266 and the motor drivers.
2. **Accessing the Dashboard**:
   * **If local WiFi is connected**: Open the Serial Monitor at `115200` baud rate to check the IP address assigned by your router (e.g. `192.168.1.105`). Open a web browser on any device connected to the same network and navigate to `http://<IP_ADDRESS>`.
   * **If local WiFi is unavailable**: Connect your device's WiFi to the Access Point named `IrrigationCar`. Once connected, open your browser and go to `http://192.168.4.1`.
3. **Driving**: Tap or click **Forward**, **Left**, **Right**, **Backward**, or **Stop** buttons to control vehicle navigation.
4. **Soil Sampling**: Position the car over soil and click **Dip Sensor**. The servo will rotate 90 degrees to push the sensor into the ground, wait for readings, and retract.
5. **Watering**: Read the **Soil Moisture** value on the panel. If it indicates dry soil, click **Start Watering** to run the pump. Click **Stop Watering** when finished.

---

## Project Gallery

Here is the physical hardware implementation, electronics layout, and active testing of AgriBot:

### 1. Overall Vehicle Setup
![Overall Vehicle Setup](images/overall_vehicle_setup.png)

### 2. Electronics & Wiring Configuration
![Electronics and Wiring Configuration](images/electronics_wiring_config.png)

### 3. AgriBot in Action / Field Testing
![AgriBot in Action / Field Testing](images/agribot_in_action.png)

---

## Future Improvements

* **Fully Automated Watering**: Program moisture-threshold triggers where the robot monitors moisture levels at scheduled intervals and automatically runs the water pump if the value falls below a certain limit.
* **Obstacle Avoidance**: Integrate ultrasonic sensors or infrared distance sensors to prevent crashes during manual driving.
* **Cloud Logging (IoT)**: Integrate with cloud platforms (e.g., Blynk, ThingSpeak, or Adafruit IO) to log soil moisture history and control the robot from anywhere in the world.
* **Solar-Assisted Power**: Incorporate a solar panel on the chassis to charge the batteries during daytime operations.
