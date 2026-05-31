# M–SQuad Soft-Sensor Obstacle Detection

<img width="550" height="415" alt="ozcan1-3141655-small" src="https://github.com/user-attachments/assets/d118679f-772f-4ce2-94dc-f1299f45fb3c" />

This repository contains selected hardware and control files for M–SQuad, a modular miniature soft C-legged quadruped robot that uses 3D-printed soft sensors for obstacle detection.

M–SQuad was developed as a modular soft quadruped platform where the body is divided into front, middle, and rear modules. The modules are connected using coil-spring-shaped conductive TPU sensors. These sensors act both as structural connectors and sensing elements. During locomotion, body deformation changes the sensor resistance, allowing the robot to detect obstacle interaction and distinguish between scalable and non-scalable obstacles.

This repository is intended as a research companion archive for the published work:

D. Özbek, T. B. Yılmaz, M. A. İ. Kalın, K. Şentürk, and O. Özcan, "Detecting Scalable Obstacles Using Soft Sensors in the Body of a Compliant Quadruped," IEEE Robotics and Automation Letters, vol. 7, no. 2, pp. 1745–1751, 2022.

## Repository Scope

This repository includes selected design and control resources related to the M–SQuad platform:

- ESP32-based robot control and gait synchronization code
- MATLAB serial reading script for sensor data
- Eagle PCB schematic and board files for the ESP32-based electronics board
- STEP files for the robot body and C-leg mold

The repository is not intended to be a complete commercial-ready robot package. Some files correspond to experimental research versions of the platform and may require adaptation before reuse.

## Repository Structure

- firmware/ESP32LQG/: ESP32/Arduino control code and MATLAB serial reading script
- pcb/: Eagle schematic and board files for the custom ESP32-based PCB
- cad/: STEP files for the M–SQuad body and C-leg mold
- docs/: Reserved for additional documentation
- README.md: Project documentation
- CITATION.cff: Citation metadata for the related publication

## System Overview

The M–SQuad platform combines a soft modular robot body, custom electronics, and sensor-based obstacle detection.

The robot includes:

- A modular PDMS body with front, middle, and rear sections
- Four 3D-printed conductive TPU coil-spring-shaped soft sensors
- ESP32-based electronics for motor control, sensor reading, and Bluetooth communication
- Wheatstone bridge and op-amp circuits for soft sensor signal conditioning
- C-shaped legs driven by DC motors
- Obstacle detection logic based on soft sensor saturation behavior

When the robot encounters an obstacle, deformation of the body compresses the soft sensors. If the rear sensor signals saturate simultaneously for longer than a defined time threshold, the robot interprets the obstacle as non-scalable, stops, reverses motor direction, and moves backward.

## Firmware

The firmware is located in:

firmware/ESP32LQG/

The main file is:

firmware/ESP32LQG/ESP32LQG.ino

Supporting files include gait synchronization, motor control, sensor filtering, debugging utilities, reference signal generation, and serial/MATLAB reading utilities.

## PCB Design

The PCB files are located in:

pcb/

The included files are Eagle design files:

- MSQuadESP32_V1.sch
- MSQuadESP32_V1.brd

The board is designed around an ESP32-based control architecture and includes circuitry for motor control and soft sensor signal conditioning.

## CAD Files

The CAD files are located in:

cad/

Included STEP files:

- M-SQuad.step
- C_leg_mold_V1.step

These files provide the robot body geometry and mold geometry used in the platform development.

## Notes

Before using the code or hardware files, check and update hardware-specific parameters such as pin assignments, sensor channels, motor directions, serial port settings, and Bluetooth configuration.

The MATLAB serial reading script may also require updating the serial port name depending on the operating system and connected device.

## Citation

If you use this repository or build on this work, please cite:

D. Özbek, T. B. Yılmaz, M. A. İ. Kalın, K. Şentürk, and O. Özcan, "Detecting Scalable Obstacles Using Soft Sensors in the Body of a Compliant Quadruped," IEEE Robotics and Automation Letters, vol. 7, no. 2, pp. 1745–1751, 2022.

## Author

Doga Ozbek
