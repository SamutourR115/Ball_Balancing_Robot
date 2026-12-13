<div align="center">

# Hardware: Mechanics and Electronics

**Ball Balancing Robot · Stewart Platform · 3D Printing**

[← Back to the project](../README.md)

</div>

---

## Table of Contents

- [Mechanism](#mechanism)
- [Specifications](#specifications)
- [Design Choices](#design-choices)
- [Verification in CAD](#verification-in-cad)
- [Bill of Materials](#bill-of-materials)
- [Printing](#printing)
- [Assembly](#assembly)
- [Electronics](#electronics)
- [Files](#files)

---

## Mechanism

Each of the six legs is an **R–S–S chain**: the servo is a revolute joint (R), and the rod has a ball joint (S) at each end. A ball joint leaves three rotations free, so each leg removes exactly one degree of freedom from the plate: the distance between its two balls. Six legs therefore control the six degrees of freedom of the plate.

- The **base anchors** come in pairs, because neighbouring servos point their horns toward each other.
- The **top anchors** also come in pairs, rotated by 60° relative to the base pairs. This staggered layout avoids the singular configurations of aligned hexagons.
- At rest, each horn is raised by 30.25° so that the **rod is perpendicular to the horn**. This gives the best leverage and the most linear response around the neutral pose.

---

## Specifications

| Parameter | Value |
|---|---|
| Actuators | 6 × SG90 micro servos, at 60° intervals |
| Horn | 25 mm double horn, rest angle 30.25° |
| Rods (ball centre to ball centre) | 81.84 mm (legs 0, 2, 4) and 81.28 mm (legs 1, 3, 5) |
| Top anchors | Radius 90 mm, in pairs rotated 60° relative to the base pairs |
| Ball joints | Ø 10 mm ball, Ø 10.4 mm socket |
| Verified workspace | ±8° roll and ±8° pitch at the same time (11.3° diagonal) |
| Servo travel used | −35° to +47° around the rest position |
| Ball-joint misalignment | 22.3° maximum, about 30° available |
| Top plate | Ø 245 mm |

---

## Design Choices

| Choice | Reason |
|---|---|
| 25 mm horn, top anchors at r = 90 mm | With a 16 mm horn and anchors at 113 mm, the plate could not reach ±8°: its edge must move 15 to 23 mm vertically. Moving the anchors inward reduces the travel needed, at the cost of more ball-joint misalignment. |
| Printed ball joints (ball, socket, cap) | No bought ball links. The ball screws onto the horn or plate with one M3 screw. It drops into an open half-socket, and a printed cap closes it, so the fit is easy to test and adjust. |
| Rods printed flat | Both sockets of a rod share the same axis, so the rod prints flat without supports. The geometry keeps the resulting misalignment below 22.3°. |
| Pilot holes instead of inserts | M3 self-tapping screws go into Ø 2.5 holes (Ø 2.1 for M2.5), so no heat-set inserts are needed. |
| Servo ears screwed into the cradles | Each servo is held by its two ears, with bosses behind them and an access groove in front for the screwdriver. |

---

## Verification in CAD

For each test pose, the inverse kinematics gives the six servo angles. The horns, rods, caps and plate are then moved in Fusion 360, and a full interference analysis runs.

| Pose (roll / pitch) | Result |
|---|---|
| 0° / 0° | No collision |
| ±8° / 0° | No collision |
| 0° / ±8° | No collision |
| ±8° / ±8° (4 diagonals) | No collision |

In every pose, the balls stay centred in their caps.

---

## Bill of Materials

### Printed parts

| File | Qty | Printer | Material |
|---|---|---|---|
| `01_PlateMicroC` | 1 | Prusa XL | PLA |
| `02_PlateFront` | 1 | Prusa XL | PLA |
| `03_Plateau` | 1 | Prusa XL | PLA |
| `04_MotorJoin_Palonnier` | 6 | Bambu A1 mini | PLA |
| `05_Boule_Rotule` | 12 | Bambu A1 mini | PLA |
| `06_Bielle_A_81.84mm` | 3 | Bambu A1 mini | PETG |
| `07_Bielle_B_81.28mm` | 3 | Bambu A1 mini | PETG |
| `08_Capuchon_Rotule` | 12 | Bambu A1 mini | PETG |

### Bought parts

| Item | Qty | Use |
|---|---|---|
| SG90 servo | 6 | Actuators, supplied with their mounting and horn screws |
| Arduino Uno | 1 | Controller |
| PCA9685 board | 1 | Servo PWM driver |
| Camera | 1 | Ball tracking |
| 5 V power supply | 1 | Servo power, sized for six servos moving at once |
| M3 × 10 countersunk | 6 | Servo plate to pillars |
| M3 × 14 | 6 | Balls to horns |
| M3 × 16 | 6 | Balls to top-plate tabs |
| M3 × 8 | 4 | Arduino |
| M2.5 × 6 | 4 | PCA9685 |

---

## Printing

| Part | Orientation | Note |
|---|---|---|
| Base plate | Plate down, pillars up | Needs a bed of at least 220 × 200 mm |
| Servo plate | Flat face down | Needs a bed of at least 220 × 200 mm |
| Top plate | **Upside down**, tabs up | Needs a bed of at least 250 × 250 mm |
| Horn | Servo side down | The spline socket opens on the bed |
| Ball | Flat side down | The lower part of the sphere is rough, but the socket only touches the equator |
| Rods and caps | Flat | PETG, so that the cap can be pressed in |

The rods and caps are printed in PETG, which is tough and flexes slightly. The balls are printed in PLA, which is harder, and two different materials in contact rub less. Rods A and B differ by 0.56 mm, so label them after printing.

---

## Assembly

1. **Print a test leg first** on the small printer: one horn, two balls, one rod and two caps. Check that the horn grips the servo spline and that the cap holds the ball when you pull the rod along the ball axis.
2. Screw the Arduino and the PCA9685 onto the base plate.
3. Fix each servo in its cradle on the servo plate with its two M2 screws.
4. Centre all servos electrically, then fit each horn at the 30.25° rest angle on the nearest spline tooth. The remaining offset is corrected in software.
5. Screw the 12 balls onto the horns and the plate tabs.
6. Drop each ball into its rod socket and press the cap in. Add a drop of cyanoacrylate if a cap is loose.
7. Screw the servo plate onto the pillars.

---

## Electronics

> Planned wiring. It will be confirmed on the assembled prototype.

```
Arduino Uno                PCA9685
    5V  ───────────────►  VCC  (logic)
   GND  ───────────────►  GND
 A4 (SDA) ─────────────►  SDA
 A5 (SCL) ─────────────►  SCL

5 V supply  ───────────►  V+   (servo power, terminal block)
5 V supply GND ────────►  GND  (common ground with the Arduino)

PCA9685 channels 0–5  ──►  servos 0–5
```

- The servos are powered by their own 5 V supply through the PCA9685 terminal block, never through the Arduino.
- All grounds are connected together.
- The servo numbering matches the leg numbering used in the kinematics (servo k at 90° + 60°·k).

A custom PCB replacing the Arduino and the PCA9685 is planned once the prototype works.

---

## Files

| Folder | Contents |
|---|---|
| [`cad/fusion/`](cad/fusion) | `RobotPid.f3d`, the design source (Fusion 360 archive) |
| [`cad/stl/`](cad/stl) | The 8 print-ready parts. Each name gives the quantity, the printer and the material. `RobotPid_Assembly_Preview.stl` is the whole robot at rest, for viewing only, not for printing. |
| [`cad/step/`](cad/step) | The full assembly, readable by any CAD tool |
| [`cad/reference/`](cad/reference) | Third-party models used during design (SG90 servo) |
