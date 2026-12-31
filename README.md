<div align="center">

<img src="docs/images/banner.png" width="100%" alt="Electric Mini Excavator">

<p>
<a href="#structure">Structure</a> &nbsp;•&nbsp;
<a href="#printing">Printing</a> &nbsp;•&nbsp;
<a href="#electronics">Electronics</a> &nbsp;•&nbsp;
<a href="#firmware">Firmware</a> &nbsp;•&nbsp;
<a href="docs/ASSEMBLY.md">Assembly steps</a> &nbsp;•&nbsp;
<a href="docs/DESIGN.md">Design notes</a>
</p>

<p>
<img src="https://img.shields.io/badge/status-design%20stage%20%C2%B7%20not%20built-e8590c?style=flat-square" alt="status">
<img src="https://img.shields.io/badge/printer-Bambu%20Lab%20P1S-00ae42?style=flat-square" alt="printer">
<img src="https://img.shields.io/badge/MCU-ESP32-1c7ed6?style=flat-square" alt="mcu">
<img src="https://img.shields.io/badge/actuators-8%20%C3%97%20N20-495057?style=flat-square" alt="actuators">
<img src="https://img.shields.io/badge/license-MIT-212529?style=flat-square" alt="license">
</p>

<img src="docs/images/demo.gif" width="720" alt="One dig cycle (Try it simulation view)">

<p><sub>One dig cycle. This is the Try it simulation view in Claude 3D Builds, not footage of a real machine. The real actuators are much slower than this.</sub></p>

<table>
<tr>
<td align="center"><b>8</b><br><sub>driven axes</sub></td>
<td align="center"><b>424 mm</b><br><sub>max reach</sub></td>
<td align="center"><b>~1.6 kg</b><br><sub>mass (model value)</sub></td>
<td align="center"><b>100 g</b><br><sub>design bucket load</sub></td>
<td align="center"><b>6</b><br><sub>print plates</sub></td>
<td align="center"><b>0</b><br><sub>hydraulic parts</sub></td>
</tr>
</table>

</div>

> [!WARNING]
> **This is design-stage material. Nothing here has been printed or assembled to verify it.**
> Every "pass" below is an estimate from the 3D model and from calculation. Have a qualified person review the design before you build it.

## Overview

A miniature that keeps the joint layout of a real mini excavator (slew, boom swing, boom, arm, bucket linkage, blade, left and right travel) and replaces the whole hydraulic system with electric drives.

| Real excavator | This design |
|---|---|
| Engine, pump, tanks, hoses | 2-cell battery, 4 motor drivers (the engine parts are empty covers) |
| 5 hydraulic cylinders | 5 linear actuators: N20 lead-screw motor + M4 nut |
| Control valve, joysticks | ESP32 + smartphone browser |
| Slew motor, ring gear | N20 motor + 12-tooth pinion + 96-tooth ring gear |
| Swivel joint | 6-wire slip ring |
| Travel motors, reduction hubs | 2 direct-drive N20 gearmotors |

## Specifications

| Item | Value |
|---|---|
| Body size (without the digging arm) | 266 × 190 × 295 mm |
| Folded size | 490 × 190 × 325 mm |
| Max reach (from the boom foot pin) | 424 mm forward |
| Mass (model value) | about 1.6 kg |
| Driven axes | 8 (travel × 2, slew, boom swing, boom, arm, bucket, blade) |
| Design bucket load | 100 g |
| Actuator stroke | boom 40, arm 30, bucket 30, boom swing 30, blade 20 mm |
| Actuator speed | about 1.75 mm/s (no load, vendor data) |
| Printing | 6 plates, about 1,151 g PETG + about 104 g PLA (supports excluded) |
| Printer | Bambu Lab P1S (256 × 256 × 256 mm) |

## Structure

<div align="center">
<img src="docs/images/section.png" width="820" alt="Centre section">
<p><sub>Centre section. Each cylinder-shaped housing holds a lead-screw actuator; the slew bearing and slip ring sit under the body.</sub></p>
</div>

<table>
<tr>
<td width="50%"><img src="docs/images/inside.png" alt="Inside with the covers removed"></td>
<td width="50%"><img src="docs/images/reach.png" alt="Fully extended pose"></td>
</tr>
<tr>
<td align="center"><sub>Covers removed: ESP32, 4 drivers, swing actuator</sub></td>
<td align="center"><sub>Fully extended pose</sub></td>
</tr>
<tr>
<td><img src="docs/images/hero.png" alt="Overall view"></td>
<td><img src="docs/images/views.png" alt="Front, top, side and bottom views"></td>
</tr>
<tr>
<td align="center"><sub>Overall view</sub></td>
<td align="center"><sub>Front, top, side, bottom</sub></td>
</tr>
</table>

The machine was designed as 7 functional modules and assembled at the end.

| Module | Contents |
|---|---|
| M1 Travel | Track frame, 2 motors, 12-sided sprockets, idlers, rollers, linked tracks (40 links per side), bolt-type tensioner |
| M2 Blade | Blade, pivot pins, actuator |
| M3 Slew | Bearing with 56 steel balls, ring gear, pinion, motor, slip ring |
| M4 Upper body | Frame, battery, ESP32, 4 drivers, covers, canopy |
| M5 Boom swing | Post, vertical pin, actuator |
| M6 Digging arm | Boom, arm (145 mm), bucket, 4 link plates |
| M7 Linear actuator | Shared by 5 joints. 100 mm closed, up to 140 mm extended |

Details are in [docs/DESIGN.md](docs/DESIGN.md) (in Korean).

## Repository layout

```
cad/          3D Builds (Partdown) design source: part files, assembly file, assembly steps
print/        Print files: 6 plates, each as 3MF and STL
electronics/  KiCad schematic and its generator script
firmware/     ESP32 Arduino sketch
docs/         Design notes, assembly steps, images
```

## Printing

The 3MF files in `print/` are arranged for the P1S bed.

| Plate | Material | Height | Parts with supports enabled |
|---|---|---|---|
| 1 | PETG | 52 mm | Track rollers, upper frame |
| 2 | PETG | 51 mm | Track rollers, seat, rods, track frame |
| 3 | PETG | 26 mm | Track rollers, rods, boom, arm |
| 4 | PETG | 84 mm | Rods, track rollers, idlers, right cover, bucket |
| 5 | PETG | 208 mm | Left cover, idlers, rods, swing post |
| 6 | PLA | 21 mm | Upper ring |

The STL files use the same arrangement but carry no print settings or support assignments.

## Purchased parts

<details>
<summary>Show the parts list</summary>


| Part | Qty | Use |
|---|---|---|
| N20 motor with integrated lead screw, 6 V 100:1, M4 × 55 | 5 | Linear actuators |
| M4 brass nut | 5 | Linear actuators |
| N20 gearmotor, 6 V 380:1 | 2 | Travel |
| N20 gearmotor, 6 V 298:1 | 1 | Slew |
| Slip ring, 6 wires, 12 mm diameter | 1 | Slew wiring |
| DRV8833 dual motor driver board | 4 | Motor drive |
| ESP32-DevKitC V4 (WROOM module) | 1 | Control |
| 2-cell lithium battery, 7.4 V, with protection circuit | 1 | Power |
| 5 V step-down module | 1 | ESP32 power |
| 4 mm steel ball | 56 | Slew bearing |
| M2 and M3 screws and nuts, steel pins Ø3 / Ø4 / Ø5 | several | Fastening and joints |
| 2-pin connectors, wire, cable ties, heat-shrink tubing | several | Wiring |

The dimensions of the battery holder, ESP32, drivers and step-down module are assumptions made before purchase. If the real parts differ, their mounting pockets must be changed.

</details>

## Electronics

<div align="center"><img src="docs/images/wiring.png" width="820" alt="Wiring schematic"></div>

| Motor | Driver | IN1 | IN2 | Slip ring |
|---|---|---|---|---|
| Left travel | U1 A | GPIO32 | GPIO33 | 1, 2 |
| Right travel | U1 B | GPIO25 | GPIO26 | 3, 4 |
| Blade | U2 A | GPIO27 | GPIO14 | 5, 6 |
| Slew | U2 B | GPIO13 | GPIO4 | |
| Boom swing | U3 A | GPIO16 | GPIO17 | |
| Boom | U3 B | GPIO18 | GPIO19 | |
| Arm | U4 A | GPIO21 | GPIO22 | |
| Bucket | U4 B | GPIO23 | GPIO5 | |

- The battery connects directly to the VIN of all 4 drivers and to the step-down module.
- The motors are rated for 6 V, so the firmware limits the duty cycle to about 71 % (6 V ÷ 8.4 V).
- The circuit has no power switch or fuse yet.

## Firmware

`firmware/excavator_firmware/excavator_firmware.ino` (Arduino-ESP32 core 3.x, no extra libraries)

- The ESP32 opens its own Wi-Fi network; you drive the machine from a smartphone browser at `http://192.168.4.1`.
- A motor runs only while its button is held, and all motors stop if no command arrives for 0.4 s.
- Change `AP_PASS` to a password of 8 or more characters before uploading.

## Verification status


| Item | Method | Result |
|---|---|---|
| Part-to-part interference | Precise check in the default pose; 16 joints moved through 13 steps each | Estimated pass |
| Folded bucket vs. undercarriage | Grid of 1,368 poses | No overlap (estimated) |
| Continuous full-range interference check | | **Not run** |
| Boom thrust (100 g) | Calculation | 29 N needed, 56 N rated |
| Tipping (fully extended, 100 g) | Centre-of-mass calculation | Restoring / tipping ratio about 1.4 |
| Tool access to screws and pins | Straight-line path check, 70 fasteners | 69 estimated pass, 1 doubtful |
| Circuit connections | Schematic read back and compared with the intended 92 connections | Match |
| KiCad ERC | | **Not run** |
| Firmware logic | Tested on a PC with stub headers | Pass |
| Firmware compiled for ESP32, real board | | **Not done** |
| Strength (stress analysis) | | **Not done** |
| Real print and assembly | | **Not done** |

## Known limitations

- The actuators have no position sensors, so a motor keeps pushing after it reaches its end stop.
- The actuators are slow. Moving the boom from end to end takes 23 s or more.
- With the boom fully lowered, the bucket goes below ground level.
- The ball clearance in the slew bearing and the gear backlash are about 0.1 mm, the same size as FDM print error.
- The track pins are not in the model. Cut 80 pieces of 1.75 mm filament instead.
- The digging-arm wires have to cross over the swing post, and the wires themselves are not modelled.

## Safety

- An actuator can push with about 445 N at stall. Keep hands out of the joints, tracks and gears while power is on.
- Use a lithium battery with a protection circuit, and keep it from short-circuiting.
- The steel balls and small parts are small enough to swallow.
- Fully extended, the machine tips over at a bucket load of about 160 to 210 g (calculated).

## How it was made

The mechanisms follow the video [How a Mini Excavator Works [3D]](https://youtu.be/miTBoBJVIjs) by Machines Inside 3D. Modelling and checks were done in Claude 3D Builds. The schematic is in KiCad format.

## License

[MIT](LICENSE)
