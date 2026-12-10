# Live Security Camera + Alarm
 
Design with Microprocessors project
 
A small store-security system. An **ESP32-CAM** streams live video to a PC at all times. An **Arduino Uno** watches a proximity sensor and, when the store is **closed**, triggers an alarm (buzzer + LED) if motion is detected. The two boards talk over a serial link, and the ESP32 tells the Arduino whether the store is open or closed.
 
> Status: planning / design phase. No code yet.
 
---
 
## Main idea
 
| Store state | Camera | Proximity sensor | Alarm (buzzer + LED) |
|-------------|--------|------------------|----------------------|
| **OPEN**    | Streaming to PC | Ignored | Off |
| **CLOSED**  | Streaming to PC | Monitored | **ON** when motion is detected |
 
The camera streams in both states. Only the alarm logic depends on open/closed.
 
---
 
## Components
 
| Component | Role | Connected to |
|-----------|------|--------------|
| ESP32-CAM | Live video stream over WiFi, holds the open/closed state, WiFi/network side of the system | Level shifter (UART) |
| Arduino Uno | Alarm logic: reads the sensor, drives the buzzer and LED | Sensor, buzzer, LED, level shifter |
| Proximity sensor | Detects presence or motion (exact type TBD: ultrasonic, IR or PIR) | Arduino |
| Buzzer | Audible alarm | Arduino |
| LED | Visual alarm | Arduino |
| Level shifter | Converts between the 3.3 V (ESP32) and 5 V (Arduino) UART logic levels | Between ESP32-CAM and Arduino |
 
---
 
## Architecture
 
```
                    WiFi
 ┌──────────────┐ ───────────►  ┌──────┐
 │  ESP32-CAM   │  video stream │  PC  │  (viewer, optional controls)
 │   (3.3 V)    │ ◄───────────  └──────┘
 └──────┬───────┘   state cmd
        │ UART (TX/RX)
 ┌──────┴───────┐
 │ Level shifter│
 └──────┬───────┘
        │ UART (TX/RX)
 ┌──────┴───────┐      ┌──────────────────┐
 │ Arduino Uno  │◄─────│ Proximity sensor │
 │    (5 V)     │      └──────────────────┘
 │              │─────► Buzzer
 │              │─────► LED
 └──────────────┘
```
 
### Who sends what to whom?
 
The ESP32 is the one with WiFi, so it is the natural place to decide or receive the open/closed state. The Arduino has no network, so it is the one that reacts.
 
- **ESP32 → Arduino (main direction):** the current store state (`OPEN` / `CLOSED`), sent whenever it changes and optionally repeated periodically as a heartbeat.
- **Arduino → ESP32 (optional):** alarm events (`ALARM_ON` / `ALARM_OFF`), so the ESP32 can show them on the PC next to the video stream.
 
How the ESP32 learns the state is still open. Two options:
1. **Manual toggle** from a web page served by the ESP32 or from the PC. This is the simplest to demo.
2. **Schedule** based on time from NTP over WiFi, for example open 09:00–18:00.
 
Both can be supported, with the manual toggle overriding the schedule.
 
### Why a level shifter?
 
The ESP32 runs at 3.3 V and the Arduino Uno at 5 V. The Arduino's 5 V TX line can damage the ESP32 RX pin, so the UART lines go through the level shifter.
 
---
 
## Behavior (state machine)
 
```
            state = OPEN                     state = CLOSED
 ┌───────────────────────────┐        ┌───────────────────────────┐
 │ Sensor ignored            │ ─────► │ Sensor armed              │
 │ Alarm off                 │        │ Alarm off                 │
 └───────────────────────────┘ ◄───── └─────────────┬─────────────┘
                                                    │ motion detected
                                                    ▼
                                      ┌───────────────────────────┐
                                      │ ALARM: buzzer + LED on    │
                                      └───────────────────────────┘
                                         state = OPEN → alarm off
```
 
Ideas to settle during implementation:
- A short **debounce** or confirmation time on the sensor to avoid false alarms.
- How the alarm is **reset** (when the store opens, after a timeout, or from the PC).
- What the Arduino does if the ESP32 stops talking (**fail-safe**: assume `CLOSED`, or keep the last state).
 
---
 
## Course concepts used
 
Mapped to the lab topics at [Proiectare cu Microprocesoare](https://users.utcluj.ro/~rdanescu/teaching_pmp.html):
 
- **Digital I/O:** LED, buzzer and digital proximity sensor.
- **Interrupts:** wake the alarm logic on a sensor event instead of constantly polling.
- **Timers:** sensor timing, alarm blink/beep pattern, heartbeat and timeouts without `delay()`.
- **Communication interfaces (UART):** ESP32 ↔ Arduino link, through the level shifter.
- **Digital/analog sensors:** the proximity sensor (and the ADC if an analog sensor is used).
- **ESP32 and WiFi:** the camera stream and the ESP32 acting as a server or client (labs on ESP32 WiFi / ESP32 as client).
 
---
 
## Roadmap
 
- [ ] Choose the exact proximity sensor and verify its logic levels
- [ ] Draw the wiring schematic (Arduino, level shifter, ESP32-CAM, sensor, buzzer, LED)
- [ ] ESP32-CAM: get the live stream working on the PC
- [ ] Arduino: sensor + buzzer + LED alarm, tested on its own
- [ ] UART link between the boards through the level shifter
- [ ] Open/closed state: ESP32 sends it, Arduino reacts
- [ ] Optional: alarm events back to the ESP32 and shown on the PC
- [ ] Testing, tuning (false alarms, range) and final demo
- [ ] Project report
 
---
## Author
 
Istrate Oana Georgia Cristiana
group 30432/1 of academic year 2026/2027
Design with Microprocessors
 
 
