# 🤖 GUIDO – Autonomous Mars Survival Robot

![Platform](https://img.shields.io/badge/Platform-Arduino%20Mega%202560-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C%2FC%2B%2B-green)
![Control](https://img.shields.io/badge/Control-PID-orange)
![Logic](https://img.shields.io/badge/Logic-FSM-purple)
![Motor Driver](https://img.shields.io/badge/Motor%20Driver-TB6612FNG-yellow)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)
![Project](https://img.shields.io/badge/Project-Autonomous%20Robot-red)

<p align="center">
  <img src="Images%20%26%20Videos/Robot%20Photo%20Front%20View.jpg" alt="GUIDO Autonomous Mars Survival Robot" width="650">
</p>

<p align="center">
  <b>Autonomous navigation, obstacle avoidance, ramp climbing, colour detection and object collection using Arduino Mega 2560.</b>
</p>

---

## 📌 Overview

**GUIDO** is an autonomous mobile robot developed for a simulated **Mars survival mission** as part of the **ET2223 – Microprocessors, Microcontrollers and Embedded Systems** module at **General Sir John Kotelawala Defence University**.

The robot was designed to complete several autonomous mission tasks, including:

* Following a predefined path
* Detecting and avoiding obstacles
* Climbing a ramp
* Identifying objects using colour sensors
* Collecting and placing simulated potato objects
* Controlling a robotic arm using servo motors
* Making decisions using sensor feedback

The system combines **Embedded C/C++**, **PID control**, **Finite State Machine logic**, motor control, multi-sensor integration and servo-based object manipulation.

**Project Duration:** July 2025 – November 2025

---

## 🎯 Project Objectives

* Design and develop an autonomous mobile robot.
* Implement reliable line-following navigation.
* Apply PID control to improve movement accuracy.
* Implement Finite State Machine-based decision-making.
* Detect and avoid obstacles autonomously.
* Integrate several sensors with one embedded controller.
* Detect coloured objects using the TCS34725 sensor.
* Monitor robot orientation using the MPU6050.
* Develop an autonomous ramp-climbing mechanism.
* Implement object picking and placing using a robotic arm.
* Improve practical embedded-system programming skills.

---

## 🪐 Mars Survival Mission Tasks

| Mission                     | Description                                          | Main Technologies                   |
| --------------------------- | ---------------------------------------------------- | ----------------------------------- |
| Task 1 – Potato Collection  | Detect, collect and place simulated potato objects   | TCS34725, servo motors, robotic arm |
| Task 2 – Obstacle Avoidance | Detect obstacles and choose a clear navigation path  | Ultrasonic sensor, motor control    |
| Task 3 – Ramp Climbing      | Drive the robot across an inclined surface           | DC motors, motor driver, MPU6050    |
| Line Following              | Follow a predefined track autonomously               | IR sensor array, PID control        |
| Object Identification       | Detect objects based on colour values                | TCS34725 colour sensor              |
| Pick and Place              | Pick up and release objects at the required location | Servo motors, gripper mechanism     |

---

## ✨ Main Features

### 🧭 Autonomous Navigation

GUIDO navigates without direct human control by processing real-time sensor readings and selecting the required movement action.

### 🛣️ Line Following

A five-channel IR sensor array is used to identify the position of the navigation line. Motor speeds are adjusted according to the detected line position.

### ⚙️ PID Motion Control

PID control is used to reduce navigation errors and provide smoother line-following movement.

The controller continuously calculates the difference between the required path position and the robot's current position.

```text
Error → PID Controller → Motor Speed Correction → Improved Navigation
```

### 🔄 Finite State Machine

Robot behaviour is divided into operational states using a **Finite State Machine**.

Example states include:

* System initialization
* Line following
* Obstacle detection
* Obstacle avoidance
* Ramp climbing
* Object detection
* Object picking
* Object transportation
* Object placement
* Mission completion

### 🚧 Obstacle Avoidance

An ultrasonic sensor measures the distance between the robot and nearby obstacles.

When an obstacle is detected, GUIDO:

1. Stops its motors.
2. Measures the obstacle distance.
3. Checks an alternative direction.
4. Selects a clear path.
5. Moves around the obstacle.
6. Continues the mission.

### 🎨 Colour Detection

The **TCS34725 colour sensor** measures red, green, blue and clear-light values.

Colour readings are used to:

* Identify mission objects
* Differentiate object categories
* Support potato-collection decisions
* Determine the correct object-placement action

### 📐 Orientation Monitoring

The **MPU6050** provides accelerometer and gyroscope readings.

It can be used to monitor:

* Robot orientation
* Movement stability
* Inclination
* Ramp-climbing behaviour
* Sudden motion changes

### 🦾 Pick-and-Place Mechanism

Servo motors control the robotic arm and gripper.

The mechanism performs:

1. Arm positioning
2. Gripper opening
3. Object collection
4. Object lifting
5. Object transportation
6. Object placement
7. Arm reset

### 📡 Multi-Sensor Integration

GUIDO combines information from different sensors to make autonomous decisions in real time.

---

## 🧠 System Architecture

```text
                 ┌─────────────────────────┐
                 │    Arduino Mega 2560    │
                 │   Main Control System   │
                 └────────────┬────────────┘
                              │
          ┌───────────────────┼───────────────────┐
          │                   │                   │
          ▼                   ▼                   ▼
   IR Sensor Array      Ultrasonic Sensor      MPU6050
    Line Detection      Obstacle Detection     Orientation
          │                   │               and Inclination
          │                   │                   │
          └───────────────────┼───────────────────┘
                              │
                              ▼
                     Sensor Data Processing
                              │
                              ▼
                  Finite State Machine Logic
                              │
                ┌─────────────┴─────────────┐
                │                           │
                ▼                           ▼
          PID Controller             Object Detection
                │                     TCS34725 Sensor
                ▼                           │
          Motor Commands                    ▼
                │                    Servo Arm Control
                ▼                           │
            TB6612FNG                       ▼
           Motor Driver              Pick-and-Place
                │
         ┌──────┴──────┐
         ▼             ▼
     Left Motor    Right Motor
```

---

## 🔄 Basic Operating Flow

```text
Start
  │
  ▼
Initialize Arduino, Motors and Sensors
  │
  ▼
Read IR, Ultrasonic, Colour and Motion Sensors
  │
  ▼
Determine Current Mission State
  │
  ├── Line Detected ─────────► Follow Navigation Path
  │
  ├── Obstacle Detected ─────► Stop and Avoid Obstacle
  │
  ├── Ramp Detected ─────────► Increase Motor Power
  │
  ├── Object Detected ───────► Check Object Colour
  │
  └── Target Object Found ───► Activate Robotic Arm
                                      │
                                      ▼
                                  Pick Object
                                      │
                                      ▼
                               Continue Navigation
                                      │
                                      ▼
                              Reach Placement Area
                                      │
                                      ▼
                                  Place Object
                                      │
                                      ▼
                               Mission Completed
```

---

## 🛠️ Hardware Components

| Component                    | Purpose                                    |
| ---------------------------- | ------------------------------------------ |
| Arduino Mega 2560            | Main embedded controller                   |
| TB6612FNG                    | Controls the left and right DC motors      |
| Five-Channel IR Sensor Array | Line detection and navigation              |
| Ultrasonic Sensor            | Obstacle-distance measurement              |
| MPU6050                      | Accelerometer and gyroscope sensing        |
| TCS34725                     | Colour detection and object identification |
| DC Gear Motors               | Robot movement                             |
| Servo Motors                 | Robotic arm and gripper control            |
| Robotic Arm                  | Object picking and placing                 |
| Wheels and Chassis           | Mechanical robot platform                  |
| Battery and Power System     | Supplies power to the robot                |
| Wires and Connectors         | Electrical connections between modules     |

---

## 💻 Technologies Used

### Hardware

* Arduino Mega 2560
* TB6612FNG motor driver
* MPU6050 accelerometer and gyroscope
* TCS34725 colour sensor
* IR sensor array
* Ultrasonic sensor
* DC gear motors
* Servo motors
* Robotic arm
* Custom robot chassis

### Software and Control

* Embedded C/C++
* Arduino IDE
* PID control
* Finite State Machine
* Sensor integration
* Motor speed control
* Servo control
* Autonomous navigation
* Obstacle-avoidance algorithms
* Real-time embedded decision-making

---

## 📂 Repository Structure

```text
GUIDO-Autonomous-Mars-Survival-Robot/
│
├── Arduino_Code/
│   │
│   ├── Line_Following/
│   │   └── Line_Following.ino
│   │
│   ├── Task_1_Potato_Collection/
│   │   └── Task_1_Potato_Collection.ino
│   │
│   ├── Task_2_Obstacle_Avoidance/
│   │   └── Task_2_Obstacle_Avoidance.ino
│   │
│   └── Task_3_Ramp_Climbing/
│       └── Ramp_Climbing_Test.ino
│
├── Documentation/
│   └── GUIDO REPORT.pdf
│
├── Images & Videos/
│   ├── Box Working Checking.mp4
│   ├── Color Sensor Checking.mp4
│   ├── IR Array Checking.mp4
│   ├── Power Checking.mp4
│   ├── Robot Arm.jpg
│   ├── Robot Photo Front View.jpg
│   ├── Robot Running Checking.mp4
│   ├── Robot Side View.jpg
│   └── Robot Wiring.jpg
│
├── Motor_Testing/
│   └── Motor_Driver_Test/
│       └── Motor_Driver_Test.ino
│
├── PID_Control/
│   └── PID_Test/
│       └── PID_Test.ino
│
├── Sensor_Testing/
│   ├── IR_Sensor_Test/
│   │   └── IR_Sensor_Test.ino
│   │
│   ├── MPU6050_Test/
│   │   └── MPU6050_Test.ino
│   │
│   └── TCS34725_Test/
│       └── TCS34725_Test.ino
│
├── Servo_Testing/
│   └── Servo_Test/
│       └── Servo_Test.ino
│
├── README.md
├── LICENSE
└── .gitignore
```

---

## 💾 Main Arduino Programs

### 🛣️ Line Following

Controls the robot using readings from the five-channel IR sensor array.

[View Line-Following Code](Arduino_Code/Line_Following/Line_Following.ino)

### 🥔 Task 1 – Potato Collection

Controls colour identification, robotic-arm movement and object collection.

[View Potato-Collection Code](Arduino_Code/Task_1_Potato_Collection/Task_1_Potato_Collection.ino)

### 🚧 Task 2 – Obstacle Avoidance

Uses distance measurements to identify obstacles and select an alternative path.

[View Obstacle-Avoidance Code](Arduino_Code/Task_2_Obstacle_Avoidance/Task_2_Obstacle_Avoidance.ino)

### 🏔️ Task 3 – Ramp Climbing

Tests motor power and movement while the robot travels across an inclined surface.

[View Ramp-Climbing Code](Arduino_Code/Task_3_Ramp_Climbing/Ramp_Climbing_Test.ino)

---

## 🧪 Component Testing Programs

Separate test programs were developed before integrating the complete robot.

| Test Program      | Purpose                                         |
| ----------------- | ----------------------------------------------- |
| Motor Driver Test | Tests forward, reverse, left and right movement |
| PID Test          | Tests PID-based motor-speed correction          |
| IR Sensor Test    | Displays readings from the IR sensor array      |
| MPU6050 Test      | Displays acceleration and gyroscope values      |
| TCS34725 Test     | Displays raw RGB and clear-light values         |
| Servo Test        | Tests servo positions and movement range        |

---

## 🎥 Project Demonstrations

### Robot Operation

* [Robot Running Test](Images%20%26%20Videos/Robot%20Running%20Checking.mp4)
* [Robotic Box Test](Images%20%26%20Videos/Box%20Working%20Checking.mp4)
* [Power System Test](Images%20%26%20Videos/Power%20Checking.mp4)

### Sensor Tests

* [IR Sensor Array Test](Images%20%26%20Videos/IR%20Array%20Checking.mp4)
* [Colour Sensor Test](Images%20%26%20Videos/Color%20Sensor%20Checking.mp4)

> GitHub normally displays MP4 files as downloadable or playable project files after opening the link.

---

## 📸 Project Gallery

### Front View

<p align="center">
  <img src="Images%20%26%20Videos/Robot%20Photo%20Front%20View.jpg" alt="GUIDO Front View" width="600">
</p>

### Side View

<p align="center">
  <img src="Images%20%26%20Videos/Robot%20Side%20View.jpg" alt="GUIDO Side View" width="600">
</p>

### Robotic Arm

<p align="center">
  <img src="Images%20%26%20Videos/Robot%20Arm.jpg" alt="GUIDO Robotic Arm" width="600">
</p>

### Robot Wiring

<p align="center">
  <img src="Images%20%26%20Videos/Robot%20Wiring.jpg" alt="GUIDO Robot Wiring" width="600">
</p>

---

## 👨‍💻 My Contribution

### Pasindu Harsha

My main contribution focused on the robot's **embedded programming and autonomous control system**.

Key contributions included:

* Embedded C/C++ programming
* Arduino Mega 2560 development
* PID controller implementation
* Finite State Machine implementation
* Line-following algorithm development
* Motor-driver control
* Multi-sensor integration
* Obstacle-avoidance programming
* Colour-sensor integration
* Servo-based robotic-arm control
* Object picking and placing
* Sensor testing and calibration
* Hardware and software integration
* Troubleshooting and debugging
* Robot performance testing

---

## 🎓 Academic Information

| Information          | Details                                                         |
| -------------------- | --------------------------------------------------------------- |
| Module               | ET2223 – Microprocessors, Microcontrollers and Embedded Systems |
| Institution          | General Sir John Kotelawala Defence University                  |
| Project Name         | GUIDO – Autonomous Mars Survival Robot                          |
| Project Period       | July 2025 – November 2025                                       |
| Project Type         | Autonomous Mobile Robotics System                               |
| Main Controller      | Arduino Mega 2560                                               |
| Programming Language | Embedded C/C++                                                  |

---

## 📄 Project Documentation

The complete academic project report is available in the Documentation folder.

[View GUIDO Project Report](Documentation/GUIDO%20REPORT.pdf)

---

## 🚀 Skills Developed

This project strengthened practical knowledge in:

* Embedded systems
* Autonomous robotics
* Arduino programming
* Microcontroller interfacing
* PID control
* Finite State Machines
* Sensor integration
* Motor control
* Servo control
* Robotic-arm development
* Real-time decision-making
* Hardware-software integration
* Algorithm development
* Testing and debugging
* Team collaboration

---

## 🔮 Future Improvements

Possible future developments include:

* Computer vision-based object recognition
* Camera integration
* AI-based potato-object classification
* SLAM-based autonomous navigation
* LiDAR integration
* Wireless monitoring and control
* Mobile application connectivity
* Real-time telemetry dashboard
* Improved path-planning algorithms
* Wheel-encoder feedback
* Automatic PID tuning
* Battery-level monitoring
* GPS-based outdoor navigation
* More advanced robotic-arm control
* Machine learning-based mission decisions

---

## 📜 License

This project is intended primarily for **educational, academic and research purposes**.

See the [LICENSE](LICENSE) file for additional information.

---

## ⭐ GUIDO

**GUIDO – Autonomous Mars Survival Robot** demonstrates the integration of embedded programming, autonomous navigation, sensor processing, motor control, PID control and robotic object manipulation within a complete mobile robotics platform.

<p align="center">
  <b>Developed at General Sir John Kotelawala Defence University</b>
</p>

<p align="center">
  ⭐ Star this repository if you find the project useful.
</p>
