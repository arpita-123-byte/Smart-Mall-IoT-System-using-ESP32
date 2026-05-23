# Smart Mall IoT System using ESP32

An IoT-based Smart Mall Automation System designed using ESP32 that automates entry management, occupancy monitoring, environmental sensing, and cloud-based data visualization.

The project uses sensors, actuators, LCD display, and ThingSpeak integration to create a smart and efficient mall monitoring system.

---

## Features

- Real-time visitor entry and exit counting
- Automatic gate control using Servo Motor
- Temperature monitoring using DHT22 sensor
- Occupancy detection using IR sensors
- LCD display for live status updates
- LED indicators for system alerts
- Cloud monitoring using ThingSpeak
- ESP32-based automation and control
- Wokwi simulation support

---

## Technologies Used

- ESP32
- Arduino IDE
- ThingSpeak Cloud
- Wokwi Simulator
- Embedded C / Arduino Programming

---

## Components Used

- ESP32 Development Board
- DHT22 Temperature Sensor
- IR Sensors
- Servo Motor
- LCD Display
- LEDs
- Jumper Wires

---

## System Workflow

1. IR sensors detect visitor entry and exit.
2. Visitor count is updated automatically.
3. Servo motor controls the gate mechanism.
4. DHT22 monitors environmental temperature.
5. Data is displayed on LCD screen.
6. Sensor readings are uploaded to ThingSpeak cloud platform.
7. LEDs indicate system status and alerts.

---

## Project Structure

```bash
├── sketch.ino
├── diagram.json
├── libraries.txt
├── README.md
└── screenshots/
