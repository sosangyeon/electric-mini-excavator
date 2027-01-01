# Design notes

The figures in this document come from the 3D model and from calculation. None of them has been verified on real hardware.

## Coordinates

- Front: −Y, up: +Z, slew axis: X0 Y0, ground: Z0, top of deck: Z62 mm
- +X is the operator's left.

## Interfaces between modules

| No. | Connection | Mechanical joint | Electrical connection |
|---|---|---|---|
| I1 | M1 ↔ M3 lower | 6 M3 screws on an 80 mm diameter circle. Centre hole Ø25. Threads in the lower ring, tightened upward from under the deck | None |
| I2 | M3 upper ↔ M4 | 6 M3 screws on a 60 mm diameter circle. Motor opening 14 × 15 mm (54 mm from the slew centre). The slew ring is rotated 15° under the body | 6-wire slip ring |
| I3 | M1 ↔ M2 | 2 blade pivot pins Ø3, 100 mm apart. Actuator anchor pin on the centreline, 22 mm in front of the slew centre, 36 mm above ground | None |
| I4 | M4 ↔ M5 | Vertical pin Ø5, supports 40 mm apart. Swing pin 100 mm in front of the slew centre | None |
| I5 | M5 ↔ M6 | Horizontal boom foot pin Ø4, support width 20 mm | None |
| I6 | M7 ↔ M2, M5, M6 | Ø3 pins at both ends, eye width 6 mm. Motor section 14 × 16 mm box, barrel Ø16, front ring Ø19 | 2 wires per motor |
| I7 | M4 ↔ digging arm | 8 mm wide open slot at the outer end of the front wall, with a cable tie point | 6 wires for boom, arm and bucket |

## Linear actuator (M7)

- An N20 motor with an integrated lead screw (6 V, 100:1, M4 × 55) pushes and pulls an M4 nut inside the rod.
- Ribs on the rod run in grooves in the housing to stop rotation, and the ends of the grooves act as end stops.
- Vendor data: 1.75 mm/s no-load, rated torque 0.3 kg·cm, stall torque 2.4 kg·cm.
- Calculated: rated thrust about 56 N, stall thrust about 445 N (M4 × 0.7, friction coefficient assumed 0.2).
- Mass 31.6 g (including the 16 g motor).

## Range of motion (calculated)

| Joint | Range |
|---|---|
| Boom | −19.3° to +45.4° from horizontal |
| Arm | 62.8° (stroke limited to 30 mm) |
| Bucket | 145.5° |
| Boom swing | 49.7° right to 47.9° left |
| Blade | +29.6° to −8.6° |
| Slew | Unlimited rotation |

- Why the arm stroke was cut from 40 mm to 30 mm: at 40 mm the folded bucket overlapped the blade and tracks.
- The boom swing linkage locks at 36.7 mm, so the 30 mm end stop is required.

## Thrust and balance (calculated)

| Item | Value |
|---|---|
| Boom thrust needed (100 g, worst pose) | 29.2 N (rated 56 N) |
| Arm thrust needed | 14.0 N |
| Bucket thrust needed | 11.0 N |
| Slew pinion torque | About 24 % of stall torque |
| Travel motor torque (1.5 kg total mass assumed) | About 26 % of stall torque |
| Tipping margin, extended forward with 100 g | 1.44 (tips at about 209 g) |
| Tipping margin, extended sideways with 100 g | 1.42 (tips at about 202 g) |

The tipping margin was not recalculated after the changes to the arm stroke and the driver slots.

## Assembly access check

Assumed tools: a screwdriver shaft 3 mm in diameter and 60 mm long, a 5.5 mm wrench, a 16 mm finger, 4 mm tweezers.

- 52 screws: all estimated pass. For some screws in steps 9, 22 and 35 a thick handle touches the frame, so a long, thin screwdriver is needed.
- 18 pins: 17 estimated pass, 1 doubtful (the blade actuator anchor pin in step 14, 32.7 mm clear on both sides).
- Driver boards: the first layout left 1.9 mm between boards. Turning the boards by 90° raised this to 5.0 mm.
- Could not be judged: tightness of press fits, the 56 steel balls, the 80 track links, wire routing, and room to turn tools.

## Not verified

- Stress analysis and strength
- Fits and support removal on real prints
- Real dimensions of purchased parts (motor length, slip ring, boards, battery holder)
- Continuous full-range interference check
- Location of the "thin wall or gap" notice on the upper frame
