Car Accident Detection & Alert System

Project Overview
The Car Accident Detection System is an IoT-based safety solution that detects vehicle accidents using sensor data and automatically triggers alerts. The system uses vibration and motion detection to identify sudden impacts and sends real-time alerts through a connected mobile application.
This project integrates Arduino, ESP32, and Firebase to create a smart emergency response mechanism.

 Objectives
Detect sudden vehicle impact using sensors
Capture accident image using ESP32-CAM
Upload data and image to Firebase
Notify users through a mobile application
Improve emergency response time

 Hardware Components
Arduino UNO
NodeMCU
ESP32-CAM
MPU6050 (Accelerometer & Gyroscope)
Vibration Sensor
Motor Driver IC
Servo Motor
DC Motor & Wheels
Power Supply
Connecting Wires & Resistors

 Software Used
Arduino IDE
Firebase
MIT App Inventor (Android App UI)

 Working Principle
The MPU6050 and vibration sensor continuously monitor motion and impact.
If sudden acceleration or vibration exceeds a threshold, the system detects an accident.
Arduino triggers LED and alert signals.
ESP32-CAM captures an image.
The image is uploaded to Firebase.
The mobile app displays accident alert information.

 Application Features
Real-time accident alert
Image display from accident location
Firebase database integration
Simple Android UI

 System Architecture
The system consists of:
Sensor Layer (MPU6050, Vibration Sensor)
Processing Layer (Arduino + ESP32)
Cloud Layer (Firebase)
Application Layer (Android App)

 Future Enhancements
GPS location tracking
SMS alert using GSM module
Automatic emergency contact system
Live accident monitoring dashboard

 Developed By

Dasari Harshitha
ECE Student | Embedded Systems & IoT Enthusiast
