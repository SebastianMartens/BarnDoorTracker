# BarnDoorTracker

A small, light and very cheap star tracker (barn door mount) for astrophotography with a small camera.
Almost everything is 3D printed; the rest is a handful of ordinary screws, an ESP32 and a 28BYJ-48 stepper motor.

![Stepper version](images/stepper.png)

> **Status: prototype.** The stepper version is being built. Motor and electronics have been bench tested;
> tracking accuracy under the sky has not been measured yet. All load figures come from calculations, not from
> physical tests. Have someone qualified check the design before you trust it with expensive equipment, and
> always use the safety cord on the camera.

## Two versions

| | Stepper (`stepper/`) | Manual (`manual/`) |
|---|---|---|
| Drive | 28BYJ-48 + ULN2003 + ESP32 | Hand wheel, one click per second |
| Control | Phone via Wi-Fi, or one button on the housing | Clock or metronome |
| Camera mount | Dovetail rail clamp, camera stays on its rail | Plate screwed to the camera |
| State | Being built | Design only, never printed |

## How it works

Two hinged arms are pushed apart by an M5 threaded rod (0.8 mm pitch) at a radius of 184.55 mm.
One turn per minute follows the rotation of the sky. The firmware corrects the tangent error of the straight rod.
One run lasts 59 turns, just under an hour (about 14.8°), then the arms are rewound in about 6 minutes.

The model is drawn for an IDS uEye UI-306xCP-M with a Basler C125-2522-5M lens. An optional insert for a
1/4" ball head (camera, lens and head up to about 700 g) is included.

## Repository layout

| Path | Content |
|---|---|
| `firmware/startracker_esp32/` | Arduino sketch for the ESP32, with the web page for the phone |
| `stepper/print/` | Print project with all plates and settings (Snapmaker Orca, Snapmaker U1) |
| `stepper/stl/` | The same parts as single STL files, already in print orientation |
| `stepper/step/`, `manual/step/` | Full assembly as STEP for any CAD program |
| `stepper/cad/`, `manual/cad/` | Parametric source of the model, with load tests (needs the "3D Builds" editor in Claude) |
| `stepper/BUILD.de.md`, `manual/BUILD.de.md` | Step-by-step assembly guide (German) |

## Shopping list (stepper version)

| Qty | Part | Used for |
|---|---|---|
| 1 | 28BYJ-48 stepper motor, 5 V, with ULN2003 driver board | Drive |
| 1 | ESP32 NodeMCU, USB-C, 38 pins | Control |
| 6 | Jumper wires female-female, 10 cm | Wiring |
| 1 | M5 threaded rod, straight, cut to 106 mm | Drive |
| 1 | M5 hex nut, DIN 934 or ISO 4032 | Nut block |
| 4 | M8 × 30 hex screw, fully threaded, DIN 933 / ISO 4017 | Pan, tilt, rail clamp, tripod |
| 2 | M8 hex nut, DIN 934 / ISO 4032 | Tripod, rail holder |
| 1 | M8 large washer 8.4 × 24 × 2 mm, DIN 9021 | Tripod |
| 2 | M8 heat-set insert, brass, 12.7 mm long | Star knobs |
| | Silicone or PTFE grease, super glue, 2 m strong cord (max. 4 mm) | Threads, fixing, safety cord |
| | USB-C data cable, 5 V power bank, tripod with tilting head | |

The tripod is attached with an M8 screw, so the tripod plate needs an 8 mm hole (drawn for a 10 mm thick plate).
The two rod lock nuts and all bushings are printed. The hinge needs an M8 × 100 screw with two nuts: print it
(plate 7) or, better, buy it in metal.

## Printing

Open `stepper/print/StarTracker_all_plates.3mf`. Layer height, walls and infill are set per part.

| Plate | Content | Material |
|---|---|---|
| 1 | Upper arm, camera bracket, star knobs | PLA or PETG |
| 2 | Bushings, pivot pins, nuts, end cap | PLA or PETG |
| 3 | Rail holder, clamp bar, clamp knob, nut block | PETG |
| 4 | Lower arm | PETG |
| 5 | Housing, bearing block, coupler | PETG |
| 6 | Red dot finder holder. **Do not print yet:** the finder foot size is only estimated | – |
| 7 | Hinge screw with nuts (only if you don't use a metal one), optional ball head insert | PETG |
| 8 | Status LED window | Transparent PLA |
| 9 | Nut keeper for the tripod nut | PETG |

Keep the orientation of the parts. The nut block in particular must lie on its side with the nut pocket facing up.

## Wiring

| ESP32 | ULN2003 |
|---|---|
| 5V | + |
| GND | − |
| GPIO 33 | IN1 |
| GPIO 25 | IN2 |
| GPIO 26 | IN3 |
| GPIO 27 | IN4 |

On this board the pin next to 5V is labelled CMD. It is **not** GND.

## Firmware

1. Install the `esp32` board package by Espressif in the Arduino IDE.
2. Open `firmware/startracker_esp32/startracker_esp32.ino` and set your own `WLAN_PASSWORT` (at least 8 characters). Don't commit it.
3. Choose the board "ESP32 Dev Module" and upload.
4. Connect the phone to the Wi-Fi `StarTracker` and open `http://192.168.4.1`.
5. Check the direction, close the arms to a 10 mm gap at the front and press "Null setzen".

BOOT button: short press starts or stops tracking, holding it for 2 seconds rewinds. While the motor runs, any press stops it.

Status LEDs (on the driver board, visible through the window): short flash every 3 s = ready, fast blinking = zero not set,
steady = motor running.

**Keep your fingers out of the gap between the arms.** The motor does not stop when it meets resistance.

## Known gaps

- Red dot finder holder: foot dimensions not measured.
- Height of the ESP32 board in the housing is estimated.
- Motor not yet tested under load in the assembled tracker.
- The housing is not waterproof.

## Manual version

![Manual version](images/manual.png)

The hand wheel has 60 clicks per turn: one click per second. Bought parts and steps are in
[`manual/BUILD.de.md`](manual/BUILD.de.md) and in the STEP file.

## License

[Apache License 2.0](LICENSE)
