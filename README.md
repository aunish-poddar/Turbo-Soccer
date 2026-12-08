# TurboSoccer

**A manually controlled 4-wheel-drive soccer robot built for the National Aero-Genius Competition 2026 Soccer Bot Challenge.**

<p align="center">
  **Team Axiom**
</p>

---

## 1. Project Overview

**TurboSoccer** is a manually controlled, four-wheel-drive (4WD) soccer robot developed by **Team Axiom** for the National Aero-Genius Competition 2026 Soccer Bot Challenge. The robot is designed to deliver responsive movement, high torque, and effective maneuverability in a competitive soccer arena while remaining within the competition's weight and dimensional restrictions. The system uses an ESP32 microcontroller for motor control, BTS7960 motor drivers for high-current motor operation, and a FlySky FS-i6X radio control system for wireless manual operation.
This repository documents the robot's design, hardware architecture, firmware, and development process for future reference, improvements, and replication.

---

## 2. Key Specifications

| Parameter | Specification |
|---|---|
| Robot Name | TurboSoccer |
| Team | Axiom |
| Competition | National Aero-Genius Competition 2026 |
| Challenge | Soccer Bot |
| Control System | Manual Wireless Control |
| Drive Configuration | 4-Wheel Drive (4WD) |
| Chassis Material | stainless steel |
| Chassis Footprint | 200 mm × 250 mm |
| Maximum Envelope | 25 cm × 25 cm × 20 cm |
| Weight Limit | Under 3 kg |
| Microcontroller | ESP32 DevKit V1 |
| Drive Motors | 37GB 550 DC Motor 500 RPM |
| Motor Drivers | BTS7960 |
| Battery | 12V 2200mAh 3S LiPo |
| Transmitter | FlySky FS-i6X |
| Receiver | FlySky FS-i6B |

---

## 3. Hardware Architecture

TurboSoccer follows a modular hardware architecture consisting of four primary subsystems:

1. Mechanical structure
2. Motor actuation and power distribution
3. Embedded control system
4. Wireless radio control

### 3.1 Chassis and Mechanical Structure

The robot uses a compact stainless steel sheet chassis designed to support the four-wheel-drive system and electronic components.

**Mechanical components:**
- Stainless sheet chassis.
- Four motor mounting assemblies.
- 65 mm plastic wheels with rubber grip.
- Motor mounting brackets and fasteners.
- Electronic component mounting arrangements.

The chassis is designed around a nominal 200 mm × 250 mm footprint while keeping the complete robot within the competition envelope.

### 3.2 Actuation and Power System

The drivetrain consists of four 12V, 500 RPM DC motors. Each motor provides mechanical torque to its respective wheel. The four-wheel configuration improves traction and allows the robot to maneuver effectively during matches.

**Motor specifications:**
- Quantity: 4
- Operating voltage: 12V
- Rated speed: 500 RPM
- Type: DC metal gear motor

**Motor drivers:**
BTS7960 motor driver modules are used to control motor direction and speed through PWM signals.

The driver architecture supports:
- Forward rotation.
- Reverse rotation.
- PWM-based speed regulation.
- Independent directional control.

Four individual driver modules are intended for independent motor control. The final wiring should be checked against the actual driver modules and motor current requirements.

### 3.3 Battery and Power Distribution
The robot is powered by a 3S Lithium Polymer (LiPo) battery.

| Parameter | Specification |
|---|---|
| Battery Type | LiPo |
| Configuration | 3S |
| Nominal Voltage | 11.4V |
| Fully Charged Voltage | 12.6V |
| Capacity | 2200mAh |
| Primary Application | Motor power supply |

The battery supplies power to the motor drivers. The ESP32 and receiver require appropriately regulated power.

**Important power considerations:**
- Use a suitable voltage regulator for the ESP32 and receiver.
- Maintain a common ground between the ESP32, receiver, and motor drivers.
- Ensure wiring and connectors can safely handle motor current.
- Never connect the battery directly to the ESP32 3.3V or 5V pins without appropriate regulation.

### 3.4 Controller and Radio System
The embedded control system uses an ESP32 DevKit V1. The FlySky FS-i6X transmitter communicates with its paired receiver, which provides control signals to the ESP32. The ESP32 processes the received commands and generates the required motor-driver signals.

**Control architecture:**

```text
FlySky FS-i6X Transmitter
           |
           | Wireless Communication
           |
     FlySky Receiver
           |
           | iBus / RC Signals
           |
      ESP32 DevKit V1
           |
           | Motor Control Signals
           |
     BTS7960 Drivers
           |
           |
      Four DC Motors
           |
           |
       4WD Robot
```

---

## 4. Bill of Materials (BOM)

The following table summarizes the primary components required to build TurboStriker.

| Category | Component | Quantity | Specification |
|---|---|---:|---|
| Chassis | stainless steel Sheet | 4 | Custom-cut |
| Mechanical | Motor Mounts | 4 | Compatible with motors |
| Mechanical | Wheels | 4 | Compatible with motor shafts |
| Actuation | DC Metal Gear Motor | 4 | 12V, 500 RPM |
| Motor Control | BTS7960 Driver | 4 | H-Bridge motor driver |
| Controller | ESP32 DevKit V1 | 1 | Microcontroller |
| Radio Control | FlySky FS-i6X | 1 | Transmitter |
| Radio Control | FlySky Receiver | 1 | Compatible receiver |
| Power | 3S LiPo Battery | 1 | 2200mAh, 12.6V maximum |
| Power | Buck Converter | 1 | Regulated 12V-5V fixed output |
| Wiring | Connectors and Cables | As required | Regular Electrical wire |
| Mechanical | Fasteners | As required | Chassis assembly |

Additional guards, ball-contact mechanisms, and mounting accessories can be included depending on the final mechanical configuration.

---

## 5. Wiring and Pinout
TurboSoccer uses an ESP32 DevKit V1 as its main controller. The FlySky receiver communicates with the ESP32 through the iBUS serial protocol. The ESP32 processes the received channel data and generates PWM signals to control the left and right motor groups through BTS7960 motor drivers.

### 5.1 FlySky Receiver to ESP32 (iBUS)

The FlySky FS-i6X transmitter communicates wirelessly with its paired receiver. The receiver sends digital control data to the ESP32 using the iBUS protocol. The project uses the `IBusBM` library to receive and decode the iBUS data.

| Connection | ESP32 Pin |
|---|---|
| iBUS Signal (RX) | GPIO 16 |
| Receiver GND | Common GND |
| Receiver VCC | Compatible regulated supply(5V) |

The firmware initializes the communication interface using:

```cpp
IBus.begin(Serial2, IBUSBM_NOTIMER, 16, 22);
```

### 5.2 ESP32 to BTS7960 Motor Drivers
The ESP32 uses four PWM output pins to control two motor groups.

| Motor Group | RPWM | LPWM |
|---|---|---|
| Left Motor | GPIO 19 | GPIO 21 |
| Right Motor | GPIO 17 | GPIO 26 |

The `motorDrive` class handles motor direction and speed control.

- Positive speed values command forward rotation.
- Negative speed values command reverse rotation.
- Zero speed stops the motor.

The BTS7960 enable-pin connections are not explicitly configured in the supplied firmware and depend on the actual hardware module configuration.

### 5.3 Power Distribution

| Component | Power Source |
|---|---|
| DC Motors | Battery through BTS7960 drivers |
| BTS7960 Motor Supply | 3S LiPo Battery |
| ESP32 | Regulated power supply |
| FlySky Receiver | Compatible regulated supply |

All control-system grounds must share a common reference. Appropriate fusing, voltage regulation, and current-rated wiring should be used.

---

## 6. Control Logic and Firmware
TurboSoccer uses a manually controlled differential-drive system implemented on the ESP32. The firmware receives commands from the FlySky receiver through iBUS, processes the transmitter channels, and generates PWM outputs for the motor drivers.

### 6.1 iBUS Communication

The project uses the Arduino `IBusBM` library to decode serial data from the FlySky receiver.

The firmware reads three transmitter channels:

| iBUS Channel Index | Function |
|---|---|
| Channel 0 | Steering |
| Channel 1 | Throttle |
| Channel 2 | Speed Multiplier |

Channel values are interpreted using the following calibration constants:

| Parameter | Value |
|---|---:|
| Minimum RC Value | 1000 |
| Maximum RC Value | 2000 |
| Neutral Position | 1500 |
| Deadzone | ±40 |

### 6.2 Differential / Arcade Drive

TurboSoccer uses arcade drive mixing to combine throttle and steering commands.

The mixing equations are:

\[
L=T+S
\]

\[
R=T-S
\]

Where:

- \(L\) = Left motor command
- \(R\) = Right motor command
- \(T\) = Throttle input
- \(S\) = Steering input

This allows the robot to move forward, reverse, turn, and perform differential steering.

### 6.3 Speed Multiplier

The third iBUS channel controls the speed multiplier.

The transmitter value is mapped from 1000–2000 to a multiplier range of 50%–150%.

This allows the operator to adjust the overall motor response without changing the steering and throttle mixing logic.

### 6.4 PWM Motor Control
The firmware uses the `motorDrive` class to simplify motor operation. Motor output is restricted to a range of -255 to +255.

| Motor Command | Operation |
|---|---|
| Positive | Forward |
| Negative | Reverse |
| Zero | Stop |
| Higher absolute value | Higher PWM duty cycle |

The BTS7960 driver receives PWM signals through its RPWM and LPWM inputs.

### 6.5 Deadzone Implementation
A deadzone of ±40 around the neutral RC value (1500) prevents small transmitter fluctuations from unintentionally moving the robot. If the input remains within this range, the corresponding throttle or steering command is treated as zero.

### 6.6 Signal-Loss Protection
The firmware includes a basic failsafe mechanism. If either the steering or throttle channel falls below 900, the ESP32:

1. Sets both motor groups to zero.
2. Turns off the built-in LED.
3. Prints a signal-loss message to the Serial Monitor.
4. Waits briefly before checking the receiver again.

This prevents continued motor operation when valid steering or throttle data is no longer available.

---

## 7. Firmware Development Environment

### Development Platform

- Arduino IDE
- ESP32 Arduino Core
- C/C++ programming language

### Required Libraries

| Library | Purpose |
|---|---|
| Arduino.h | ESP32 Arduino programming interface |
| IBusBM | FlySky iBUS communication and channel decoding |

### Firmware Files

| File | Description |
|---|---|
| `BTS7960.ino` | Initial motor driver testing program |
| `BTS7960.h` | Motor control class implementation |
| `Brain_Code.ino` | Main robot control firmware |

### Uploading the Firmware

1. Install Arduino IDE.
2. Install ESP32 board support.
3. Install the `IBusBM` library.
4. Connect the ESP32 DevKit V1 through USB.
5. Open the main firmware from the `Brain_Code` folder.
6. Verify the receiver and motor driver connections.
7. Select the appropriate ESP32 board and COM port.
8. Compile and upload the firmware.
9. Test radio communication through the Serial Monitor.
10. Test motor direction and speed with the wheels lifted safely off the ground before arena operation.

---

## 8. Testing and Arena Performance

Testing is an essential part of developing a competitive soccer robot.

TurboSoccer's evaluation should cover mechanical stability, drivetrain performance, radio responsiveness, and reliability under match conditions.

### 8.1 Testing Areas

| Test | Objective |
|---|---|
| Forward / Reverse | Verify directional control |
| Steering | Evaluate turning response |
| Acceleration | Evaluate motor responsiveness |
| Traction | Evaluate wheel-ground interaction |
| Radio Range | Verify reliable wireless operation |
| Battery Test | Monitor voltage under load |
| Thermal Test | Monitor motor driver and motor temperature |
| Endurance Test | Evaluate performance over extended operation |
| Structural Test | Inspect chassis and mounting stability |

### 8.2 Potential Bottlenecks

The following are important areas to inspect during testing and future development:

- **Motor Driver Heating:** High motor current and prolonged operation may increase BTS7960 temperatures.
- **Battery Voltage Sag:** Voltage can drop under high-load acceleration and simultaneous motor operation.
- **Wiring Strain:** Repeated turning and impacts may loosen connectors or damage wires.
- **Chassis Flex:** Mechanical impacts may cause deformation of the stainless steel structure.
- **Motor Synchronization:** Differences in motor speed can affect straight-line movement.
- **Radio Interference:** Electrical noise from motors may affect receiver performance if wiring and power distribution are poorly arranged.

### 8.3 Future Improvements — Version 2

Potential improvements include:

1. Stronger chassis reinforcement.
2. Improved motor-driver cooling.
3. Better cable management and protected connectors.
4. Improved battery mounting and power distribution.
5. Individual motor speed calibration.
6. More advanced control algorithms.
7. Improved ball-contact mechanism.
8. Optional sensor integration for future autonomous capabilities.

---

## 9. Team and Credits

**Project Team:** Axiom

**Robot:** TurboSoccer
**Credits:**
Team Lead: Jyotirmay Arnab
Electronics and Power System: Jyotirmay Arnab and Taohid Alam Rafi
Firmware: Aunish Poddar and Maisha Tahia
Documentation: Maisha Tahia
Manufacturing: Jyotirmay Arnab and Abdur Rahman Siyam
Logistics: Jyotirmay Arnab and Aunish Poddar

### Acknowledgements

- National Aero-Genius Competition organizers for providing the competition platform.
- Team Axiom's members.
- Open-source hardware and software communities whose resources support robotics development.

Competition names and event references are included for project attribution. This project is an independent team development and is not an official product of the competition organizers.

---

## 10. Project Summary

TurboSoccer is an initial robotics project developed by **Team Axiom**, consisting of first-year students from **Aviation and Aerospace University, Bangladesh (AAUB)**. Built primarily for practical learning and engineering experience, the project allowed team members to apply theoretical knowledge through hands-on robotics development.

Despite limited resources and technical constraints, TurboStriker represents the team's first step toward building their engineering journey through experimentation, collaboration, and practical achievements.




