# Vehicle Accident Alert System

An Arduino-based vehicle accident detection and emergency alert system designed to detect potential accidents and communicate the vehicle's location to emergency contacts.

## Project Overview

The Vehicle Accident Alert System uses an accelerometer to monitor vehicle movement and detect sudden changes that may indicate an accident.

When the programmed accident detection condition is triggered, the system uses GPS to obtain the vehicle's location and GSM communication to send an emergency SMS.

## Key Features

- Accident detection using an ADXL335 accelerometer
- GPS-based vehicle location tracking
- GSM-based emergency SMS notification
- Arduino Nano as the main controller
- Buzzer for audio indication
- Manual push-button functionality

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino Nano | Main controller |
| ADXL335 | Accelerometer |
| NEO-6M GPS | Location tracking |
| SIM800L GSM | SMS communication |
| Buzzer | Audio alert |
| Push Button | Manual control |
| DC-DC Buck Converter | Voltage regulation |
| 12V DC Supply | Power source |

## System Architecture

**Accelerometer → Arduino Nano → GPS Module → GSM Module → Emergency Contact**

The accelerometer provides motion data to the Arduino. The GPS module provides location information, and the GSM module is used to transmit emergency notifications.

## Working Principle

1. The accelerometer continuously monitors vehicle movement.
2. The Arduino processes the sensor readings.
3. When the accident detection condition is met, the alert process is initiated.
4. The GPS module obtains the vehicle's coordinates.
5. The GSM module sends an SMS containing the location information.

## Repository Structure

```text
Vehicle-Accident-Alert-System/
├── src/
│   └── README.md
├── docs/
│   └── README.md
├── hardware/
│   └── README.md
├── media/
│   └── README.md
├── README.md
├── LICENSE
└── .gitignore
```

## Project Status

- Hardware assembly and testing: Completed
- Project documentation: In progress
- Source code upload: Pending
- Hardware photographs and demo video: Pending

## Future Improvements

- Improve accident detection accuracy
- Add an emergency contact management feature
- Improve GPS location reliability
- Develop a mobile application for monitoring

## Technologies Used

- Arduino
- Embedded C/C++
- GPS
- GSM
- Accelerometer-based sensing
- Embedded Systems

## Author

**Dhruv Kumar**

Electronics and Communication Engineering Student

GitHub: [dhruv0001utd](https://github.com/dhruv0001utd)
