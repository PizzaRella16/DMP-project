# Video Doorbell with Remote Door Latch

A visitor presses the bell, the camera takes a photo, and the door can be opened from a web page or from an indoor unit. Built for the *Design with Microprocessors* course.

> **Status:** in progress.

## Hardware

| Part | Role |
|---|---|
| Arduino UNO | Reads the bell button, moves the latch servo, shows the status on an LED |
| ESP32-CAM | Takes the photo and serves the web page with an "Open" button |
| HW-221 level shifter | Connects the 5 V UNO and the 3.3 V ESP32-CAM over UART |
| ESP32-C6 | Indoor unit: its LED signals a ring, its BOOT button opens the door |

## Logs
Tested the camera through wifi
Tested the servo and connected it to an actual door (a Lego door)
The door now opens when a button is pressed, then closes after a few seconds
Added a buzzer as the dorbell sound
The door now opens only when Arduino receives the command OPEN
