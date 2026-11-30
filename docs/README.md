# Project Documentation

This folder contains the technical documentation for the Vehicle Accident Alert System.

## System Overview

The Vehicle Accident Alert System is designed to detect potential vehicle accidents and send emergency notifications with the vehicle's location.

## Working Principle

1. The ADXL335 accelerometer detects changes in vehicle acceleration.
2. The Arduino Nano processes the sensor readings.
3. When the programmed accident detection condition is met, the system initiates an alert.
4. The NEO-6M GPS module provides the vehicle's location.
5. The SIM800L GSM module sends an emergency SMS containing the location information.

## Circuit Diagram

The following diagram illustrates the hardware connections between the Arduino Nano, ADXL335 accelerometer, GPS module, GSM module, buzzer, push button and power supply.

![Vehicle Accident Alert System Circuit Diagram](circuit-diagram.png)

## Documentation Status

- System overview: Added
- Working principle: Added
- Circuit diagram: Uploaded
- Hardware photographs: Uploaded
