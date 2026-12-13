<div align="center">

# Software: Firmware and Vision

**Ball Balancing Robot · Arduino · Control**

[← Back to the project](../README.md)

</div>

---

## Table of Contents

- [Architecture](#architecture)
- [Current Status](#current-status)
- [Firmware](#firmware)
- [Vision](#vision)
- [Open Design Questions](#open-design-questions)
- [Roadmap](#roadmap)

---

## Architecture

The control loop has four stages:

```
 camera ──► ball position ──► PID ──► plate tilt ──► inverse kinematics ──► 6 servo angles ──► PCA9685
          (vision)               (roll, pitch)                                                   (I²C)
```

1. **Vision** measures the position of the ball on the plate.
2. A **PID controller** turns the position error into a target tilt of the plate (roll and pitch).
3. **Inverse kinematics** turns that tilt into the six servo angles.
4. The **PCA9685** generates the six PWM signals.

---

## Current Status

| Module | State | What it contains |
|---|---|---|
| Firmware project | Started | PlatformIO project for the Arduino Uno, libraries installed |
| Servo driver | Not started | PCA9685 setup, per-servo calibration (offset, direction) |
| Inverse kinematics | Not started | Plate tilt to six servo angles |
| PID | Not started | Ball position to plate tilt |
| Vision | Not started | Ball detection |

---

## Firmware

### Requirements

- [PlatformIO](https://platformio.org) (VS Code extension or CLI)
- An Arduino Uno connected over USB

Dependencies are declared in [`platformio.ini`](firmware/platformio.ini) and downloaded automatically:

- `adafruit/Adafruit PWM Servo Driver Library`: PCA9685 driver
- `arduino-libraries/Servo`

### Build and upload

```bash
cd software/firmware
pio run                  # build
pio run -t upload        # upload to the Arduino Uno
pio device monitor       # serial monitor
```

### Structure

```
firmware/
├── platformio.ini       # board, framework, libraries
├── src/
│   └── main.cpp         # entry point
├── include/             # headers
├── lib/                 # project-specific libraries
└── test/                # unit tests
```

---

## Vision

*Not started.* The vision code will go in `software/vision/`.

---

## Open Design Questions

| Question | Why it matters |
|---|---|
| Where does the vision run? | The Arduino Uno has 2 KB of RAM: it cannot process camera images. The detection must run on another device, which then sends the ball position to the Arduino. |
| How is the ball position sent? | The link (serial, I²C, other) and its rate set the latency of the whole control loop. |
| Where does the inverse kinematics run? | On the Arduino, the computation must fit in the loop period. On the vision device, the Arduino only receives angles. |

---

## Roadmap

☐ to do · ◐ in progress · ☑ done

| # | Milestone | Validation | Status |
|---|---|---|:---:|
| 1 | **PlatformIO project** | Builds and uploads to the Arduino Uno | ◐ |
| 2 | **Servo driver** and calibration | Each servo reaches its commanded angle; plate level at rest | ☐ |
| 3 | **Inverse kinematics** | Commanded tilt matches the measured tilt within ±1° | ☐ |
| 4 | **Ball detection** | Ball position measured at a fixed rate with known noise | ☐ |
| 5 | **PID loop** | Ball returns to the centre after a push | ☐ |
