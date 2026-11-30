# Project 04: IoT Motion Detector with Email Alert

## Objective
Detect motion using a PIR sensor connected to an ESP32 microcontroller (simulated on Wokwi) and trigger an IFTTT Webhook to send an automated email notification with a 30-second cooldown timer to prevent email flooding.

## Components Used (Wokwi Simulation)
* ESP32 DevKit V1
* PIR Motion Sensor (HC-SR501)
* LED + 220Ω Resistor
* Jumper Wires

## Pin Connections
| Component Pin | ESP32 Pin |
| :--- | :--- |
| PIR VCC | 5V |
| PIR GND | GND |
| PIR OUT | D4 (GPIO 4) |
| LED Anode (+) via 220Ω Resistor | D5 (GPIO 5) |
| LED Cathode (-) | GND |

## How to Run
1. Create an IFTTT Applet with **Webhooks** (`motion_detected`) as the trigger and **Email** as the action.
2. Open the project in Wokwi using `sketch.ino` and `diagram.json`.
3. Paste your IFTTT Webhooks API key into `sketch.ino`.
4. Start the simulation, click the PIR sensor, and press **Simulate Motion**.

## Simulation & Email Output
### Wokwi Circuit & Serial Monitor
https://chiyaa5.github.io/IoT-Motion-Detector-with-E-Mail-Alert/

### Email Alert Received
![Email Alert](email_alert.png)
