<div align="center">

<img src="docs/images/robotpid_render.png" alt="Six-servo Stewart platform designed in Fusion 360" width="100%">

# Ball Balancing Robot: A 3D-Printed Stewart Platform

**Robotics · Mechanism Design · Control**

![Fusion 360](https://img.shields.io/badge/CAD-Fusion%20360-FF6B00?logo=autodesk&logoColor=white)
![Arduino](https://img.shields.io/badge/MCU-Arduino%20Uno-00878F?logo=arduino&logoColor=white)
![PlatformIO](https://img.shields.io/badge/Build-PlatformIO-F5822A?logo=platformio&logoColor=white)
![Field](https://img.shields.io/badge/Field-Parallel%20Robotics-0A7EA4)
![3D Design](https://img.shields.io/badge/3D%20Design-Complete-2EA44F)
![Status](https://img.shields.io/badge/Status-In%20Progress-FFA500)

*A six-servo Stewart platform that will keep a ball centred on its top plate. Every mechanical part is 3D-printed, and only screws are bought.*

</div>

---

## Table of Contents

- [About](#about)
- [Explore the 3D Model](#explore-the-3d-model)
- [Motivation](#motivation)
- [Current Status](#current-status)
- [Roadmap](#roadmap)
- [Documentation](#documentation)
- [Repository Structure](#repository-structure)
- [AI Use](#ai-use)
- [Author](#author)

---

## About

The robot is a **rotary Stewart platform**. Six SG90 servos tilt a plate through six rods, and a camera will measure the position of a ball so that a PID loop can keep it centred.

The project covers the whole chain: mechanism design, inverse kinematics, fabrication, firmware and control. **The 3D design is complete**: every part is modelled, assembled and verified in CAD, and all print files are ready. The firmware and the vision pipeline come next. See [Current Status](#current-status).

### Learning objectives

Through this project, I aim to:

1. Design a **parallel mechanism** and understand why its joints must leave exactly the right degrees of freedom
2. Derive and implement the **inverse kinematics** of a Stewart platform with rotary actuators
3. Size the geometry (horn length, anchor radii) from a **design-space study**, not by trial and error
4. Verify a mechanism in CAD by **posing it through its workspace** and checking for collisions
5. Design for **3D printing under constraints**: tolerances, print orientation, printed ball joints
6. Close a **vision-based control loop** on a microcontroller

---

## Explore the 3D Model

GitHub displays STL files in an interactive viewer: click a file below, then rotate, zoom and pan the part in your browser. No software needed.

| Part | What you see |
|---|---|
| [**Full assembly**](hardware/cad/stl/RobotPid_Assembly_Preview.stl) | The complete platform at rest: base, servos, horns, rods, ball joints and top plate |
| [Base plate](hardware/cad/stl/01_PlateMicroC_x1_PrusaXL_PLA.stl) | Electronics plate with its six pillars |
| [Servo plate](hardware/cad/stl/02_PlateFront_x1_PrusaXL_PLA.stl) | The six servo cradles |
| [Top plate](hardware/cad/stl/03_Plateau_x1_PrusaXL_PLA.stl) | Plate with its six ball-joint tabs |
| [Horn](hardware/cad/stl/04_MotorJoin_Palonnier_x6_A1mini_PLA.stl) | 25 mm double horn with the SG90 spline socket |
| [Ball](hardware/cad/stl/05_Boule_Rotule_x12_A1mini_PLA.stl) · [Cap](hardware/cad/stl/08_Capuchon_Rotule_x12_A1mini_PETG.stl) | The printed ball joint |
| [Rod A](hardware/cad/stl/06_Bielle_A_81.84mm_x3_A1mini_PETG.stl) · [Rod B](hardware/cad/stl/07_Bielle_B_81.28mm_x3_A1mini_PETG.stl) | Rods with their open half-sockets |

The design source is the [Fusion 360 archive](hardware/cad/fusion/RobotPid.f3d), and the full assembly is also available as a [STEP file](hardware/cad/step/RobotPid_Assemblage.step) for any CAD tool.

---

## Motivation

This platform is the first hardware project of my portfolio and the base for the ones that follow:

| # | Step | Role |
|---|---|---|
| 1 | **Mechanics and kinematics** | A printable 6-DOF platform with a verified workspace (this repository, done) |
| 2 | **Closed-loop control** | Camera tracking of the ball and a PID loop (this repository, next) |
| 3 | **Custom PCB** | Replace the Arduino and PCA9685 stack with my own board |

The goal is to master every layer of a real robot myself, rather than assembling a kit.

---

## Current Status

> **3D design complete.** All parts are modelled in Fusion 360, the assembly is verified over the whole workspace, and the STL files are ready to print.

| Module | State | What it contains |
|---|---|---|
| Mechanical design | Done | Full assembly in Fusion 360: base, servo plate, top plate, horns, rods, printed ball joints |
| Kinematic study | Done | Design-space sweep of horn length and anchor radii, inverse kinematics over the workspace |
| CAD verification | Done | 9 poses over ±8° roll and pitch, full interference analysis at each pose, no collision |
| Printed parts | Ready, not printed | 8 STL files, with print orientation and material for each |
| Test print | Next | One horn, two balls, one rod and two caps, to check the spline fit and cap retention |
| Firmware | Started | PlatformIO project for the Arduino Uno with the PCA9685 library, no logic yet |
| Vision and PID | Not started | Ball detection and the control loop |

### Key specifications

| Parameter | Value |
|---|---|
| Actuators | 6 × SG90 micro servos, at 60° intervals |
| Servo driver and controller | PCA9685 (16-channel PWM, I²C) and Arduino Uno |
| Verified workspace | ±8° roll and ±8° pitch at the same time (11.3° diagonal) |
| Servo travel used | −35° to +47° around the rest position |
| Top plate | Ø 245 mm |

The full mechanical specifications are in the [hardware documentation](hardware/README.md).

---

## Roadmap

Each milestone counts as done only when it has a passing test or a reproducible measurement.

☐ to do · ◐ in progress · ☑ done

| # | Milestone | Validation | Status |
|---|---|---|:---:|
| 1 | **Mechanism design** and geometry study | Inverse kinematics solvable over ±8° roll and pitch | ☑ |
| 2 | **CAD verification** | No collision over 9 poses covering the workspace | ☑ |
| 3 | **Test print** of one leg | Spline fit holds the horn, the cap retains the ball under a pull test | ◐ |
| 4 | **Full assembly** and servo calibration | Plate level at rest within ±1° | ☐ |
| 5 | **Inverse kinematics** on the microcontroller | Commanded tilt matches the measured tilt within ±1° | ☐ |
| 6 | **Ball tracking** with the camera | Ball position measured at a fixed rate with known noise | ☐ |
| 7 | **PID ball centring** | Ball returns to the centre after a push | ☐ |
| 8 | **Custom PCB** | Replaces the Arduino and PCA9685 stack | ☐ |

---

## Documentation

| Document | Contents |
|---|---|
| [**Hardware**](hardware/README.md) | Mechanism, design choices, CAD verification, bill of materials, printing, assembly, wiring |
| [**Software**](software/README.md) | Control architecture, firmware, vision, build and upload |

---

## Repository Structure

```
.
├── README.md                    # this file: project overview
├── docs/
│   └── images/                  # renders, then photos and GIFs
├── hardware/                    # mechanics and electronics
│   ├── README.md
│   └── cad/
│       ├── fusion/              # RobotPid.f3d, the design source
│       ├── step/                # full assembly (STEP)
│       ├── stl/                 # 8 print-ready parts + assembly preview
│       └── reference/           # third-party models (SG90)
└── software/                    # everything that runs
    ├── README.md
    └── firmware/                # Arduino Uno, PlatformIO project
```

---

## AI Use

As a computer science student learning mechanics, I used Claude (Anthropic) as an engineering assistant: it helped with the linkage design, the kinematic study, the CAD verification and the documentation. I set the requirements, reviewed every design decision and will validate the result on the printed prototype.

---

## Author

**Sam**, BSc student in Computer Science (Intelligent Systems), University of Liège
[GitHub](https://github.com/SamutourR115) · [LinkedIn](https://www.linkedin.com/in/samuel-mastroscianni-395b6126b)
