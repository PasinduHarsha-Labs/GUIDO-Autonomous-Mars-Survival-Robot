# 🤖  GUIDO-Autonomous-Mars-Survival-Robot


![Platform](https://img.shields.io/badge/Platform-Arduino%20Mega%202560-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C%2FC%2B%2B-green)
![Control](https://img.shields.io/badge/Control-PID-orange)
![Architecture](https://img.shields.io/badge/Logic-FSM-purple)
![Project](https://img.shields.io/badge/Project-Autonomous%20Robot-red)

## 📌 Overview

**GUIDO** is an autonomous mobile robotics system designed and developed as part of the **ET2223 – Microprocessors, Microcontrollers and Embedded Systems** module at **General Sir John Kotelawala Defence University (KDU)**.

The robot was developed to perform autonomous navigation using multiple sensors and embedded control techniques. The system integrates **PID control**, a **Finite State Machine (FSM)**, motor control, obstacle detection, colour sensing, orientation sensing, and servo-based object manipulation.

The project was developed from **July 2025 to November 2025**.

---

## 🎯 Project Objectives

* Develop an autonomous mobile robotic platform.
* Implement reliable autonomous navigation.
* Apply PID control for accurate robot movement.
* Implement FSM-based behavioural control.
* Detect and avoid obstacles.
* Integrate multiple sensors into a single embedded system.
* Detect environmental and object information.
* Implement object picking and placing using servo motors.
* Improve real-time embedded programming and robotics skills.

---

## ✨ Main Features

### 🧭 Autonomous Navigation

GUIDO navigates its environment autonomously using sensor feedback and predefined decision-making logic.

### ⚙️ PID Motion Control

PID control is used to improve movement accuracy and maintain stable robot navigation.

### 🔄 Finite State Machine

The robot behaviour is organized using a **Finite State Machine (FSM)** with different operational states such as:

* Initialization
* Navigation
* Obstacle Detection
* Object Detection
* Object Picking
* Object Placement
* Task Completion

### 🚧 Obstacle Avoidance

IR-based sensing allows the robot to identify obstacles and make navigation decisions without direct human control.

### 🎨 Colour Detection

The **TCS34725 colour sensor** is used to identify colours during autonomous operation.

### 📐 Orientation Detection

The **MPU6050** provides accelerometer and gyroscope data for motion and orientation monitoring.

### 🦾 Pick-and-Place Mechanism

Servo motors control the robotic mechanism used for object picking and placement.

### 📡 Multi-Sensor Integration

Multiple sensors operate together to provide environmental information to the Arduino Mega 2560 for real-time decision-making.

---

## 🧠 System Architecture

```text
               ┌─────────────────────┐
               │  Arduino Mega 2560  │
               └──────────┬──────────┘
                          │
         ┌────────────────┼────────────────┐
         │                │                │
         ▼                ▼                ▼
   IR Sensor Array     MPU6050        TCS34725
         │           Accelerometer      Colour
         │           + Gyroscope        Sensor
         │                │                │
         └────────────────┼────────────────┘
                          │
                          ▼
                  Sensor Processing
                          │
                          ▼
                Finite State Machine
                          │
                    ┌─────┴─────┐
                    │ PID Control│
                    └─────┬─────┘
                          │
                          ▼
                    TB6612FNG
                    Motor Driver
                          │
                   ┌──────┴──────┐
                   ▼             ▼
               Left Motor    Right Motor

                          +
                          │
                          ▼
                    Servo Motors
                          │
                          ▼
                 Pick & Place System
```

---

## 🛠️ Hardware Components

| Component         | Purpose                                 |
| ----------------- | --------------------------------------- |
| Arduino Mega 2560 | Main embedded controller                |
| TB6612FNG         | DC motor driver                         |
| MPU6050           | Accelerometer and gyroscope sensing     |
| TCS34725          | Colour detection                        |
| IR Sensor Array   | Navigation and obstacle sensing         |
| DC Motors         | Robot movement                          |
| Servo Motors      | Object picking and placing              |
| Robot Chassis     | Mechanical platform                     |
| Power Supply      | Powers the electronic and motor systems |

---

## 💻 Technologies Used

* Arduino Mega 2560
* Embedded C/C++
* Arduino IDE
* PID Control
* Finite State Machine (FSM)
* Multi-Sensor Integration
* Motor Control
* Servo Control
* Autonomous Navigation
* Robotics

---

## 🔄 Basic Operating Flow

```text
Start
  │
  ▼
Initialize Hardware
  │
  ▼
Read Sensors
  │
  ▼
Evaluate Current FSM State
  │
  ▼
Navigation / Object Detection
  │
  ├── Obstacle Detected ──► Avoid Obstacle
  │
  ├── Object Detected ────► Identify Object
  │
  └── Path Clear ─────────► Continue Navigation
                                 │
                                 ▼
                           Reach Target
                                 │
                                 ▼
                           Pick Object
                                 │
                                 ▼
                           Navigate to
                          Placement Area
                                 │
                                 ▼
                           Place Object
                                 │
                                 ▼
                               End
```

---

## 📂 Suggested Repository Structure

```text
GUIDO-Autonomous-Robotics-System/
│
├── Arduino_Code/
│   └── GUIDO_Main.ino
│
├── PID_Control/
│   └── PID_Test.ino
│
├── Sensor_Testing/
│   ├── IR_Sensor_Test.ino
│   ├── MPU6050_Test.ino
│   └── TCS34725_Test.ino
│
├── Servo_Testing/
│   └── Servo_Test.ino
│
├── Motor_Testing/
│   └── Motor_Driver_Test.ino
│
├── Images/
│   ├── GUIDO_Robot.jpg
│   └── System_Diagram.jpg
│
├── Documentation/
│   └── GUIDO_Project_Report.pdf
│
├── README.md
│
└── LICENSE
```

---

## 👨‍💻 My Contribution

My main contribution to the project focused on the **embedded programming and autonomous control system**.

Key contributions included:

* Embedded C/C++ programming
* Arduino Mega 2560 development
* PID controller implementation
* Finite State Machine implementation
* Multi-sensor integration
* Motor driver control
* Autonomous navigation logic
* Obstacle avoidance
* Sensor testing and calibration
* Servo-based object picking and placing
* System integration and debugging

---

## 🎓 Academic Information

**Module:** ET2223 – Microprocessors, Microcontrollers and Embedded Systems
**Institution:** General Sir John Kotelawala Defence University
**Project Period:** July 2025 – November 2025
**Project Type:** Autonomous Mobile Robotics System

---

## 🚀 Skills Developed

This project strengthened practical knowledge in:

* Embedded Systems
* Autonomous Robotics
* Microcontroller Programming
* PID Control
* Finite State Machines
* Sensor Fusion
* Real-Time Decision Making
* Motor Control
* Hardware–Software Integration
* Debugging and Testing

---

## 🔮 Future Improvements

Possible future developments include:

* Computer vision-based object recognition
* SLAM-based autonomous navigation
* LiDAR integration
* Wireless monitoring
* Mobile application control
* Real-time telemetry dashboard
* Improved path-planning algorithms
* Machine learning-based object classification

---

## 📸 Project Preview

Add your final robot image here:

```markdown
![GUIDO Autonomous Robot](Images/GUIDO_Robot.jpg)
```

---

## 📜 License

This repository is intended primarily for **educational and academic purposes**.

---

## ⭐ GUIDO

**GUIDO – Autonomous Robotics System** demonstrates the integration of embedded programming, control algorithms, sensing, motor control, and autonomous decision-making into a complete mobile robotics platform.
