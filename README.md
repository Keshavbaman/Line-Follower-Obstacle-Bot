# Arduino Autonomous & Bluetooth Robot 

## Overview
This repository contains the firmware for a multi-mode Arduino robot. It combines **Line Following** and **Obstacle Avoidance** behaviors with manual **Bluetooth Control**.

## Components Used
* **Controller:** Arduino Uno
* **Driver:** L298N Motor Driver
* **Sensors:** * 2x IR Sensors (Line Tracking)
  * HC-SR04 Ultrasonic Sensor (Distance Measurement)
* **Actuators:**
  * 2x DC Gear Motors
  * SG90 Servo Motor (for scanning)
* **Communication:** HC-05 Bluetooth Module

## Pin Configuration
| Component | Arduino Pin |
|-----------|-------------|
| **Motor A** (Left) | EnA=10, In1=9, In2=8 |
| **Motor B** (Right)| EnB=5, In3=7, In4=6 |
| **Left IR** | A0 |
| **Right IR** | A1 |
| **Ultrasonic** | Echo=A2, Trig=A3 |
| **Servo** | A5 |
| **Bluetooth** | RX=Pin 3, TX=Pin 2 |

## How to Use
1. **Auto Mode (Default):** The robot will autonomously follow black lines on the floor. If an obstacle appears within 15cm, it stops, scans left/right using the servo, and turns towards the clearer path.
2. **Bluetooth Mode:** Send the character `'X'` via Bluetooth to toggle Manual Mode.
   * **F:** Forward
   * **B:** Backward
   * **L:** Left
   * **R:** Right
   * **S:** Stop

## Important Implementation Note
This code uses a custom `servoPulse` function instead of the standard `<Servo.h>` library. This is necessary because the standard Servo library disables PWM capabilities on pins 9 and 10, which are required for the L298N motor driver in this wiring configuration.
