# For makers and developers

[← Back to the overview](../README.md)

## How it works

The tracker is a [barn door mount](https://en.wikipedia.org/wiki/Barn_door_tracker) of the **isosceles** type with a single driven arm: two arms with a hinge that points at the celestial pole. An M5 threaded rod (0.8 mm pitch) at a radius of 184.55 mm pushes them apart. About one turn per minute follows the rotation of the sky. The rod is held by a tilting block in each arm, both at the same distance from the hinge. Hinge and blocks therefore always form an isosceles triangle, and the rod is its base. With a constant motor speed the tracker would drift by about 0.1° over a full run, because the length of the base doesn't grow evenly with the angle. The firmware calculates the exact rod length for each moment and corrects this. One run lasts 59 turns, just under an hour (about 14.8°).

## Files

| Path | Content |
|---|---|
| `print/` | Print project with all plates and settings (Snapmaker Orca, Snapmaker U1) |
| `stl/` | The same parts as single files, already in print orientation |
| `step/startracker.step` | Full assembly with camera platform, for any CAD program |
| `step/startracker_rail_mount.step` | The same with the rail mount |
| `cad/` | Parametric source of the model. Needs the "3D Builds" editor in Claude |
| `firmware/startracker_esp32/` | Arduino program for the ESP32, including the phone page |
| `docs/` | Guides and pictures |

In `cad/`, `main.asm.txt` is the version with the 1/4" platform and `rail.asm.txt` the one with the rail mount. Both share all other parts. Names inside the model are German, the firmware is in English. The camera in the model is a neutral placeholder.

## Calculated load tests

Simulated for typical PETG prints, not measured. The safety factor says how many times the test load the part should hold.

| Part and load | Safety factor | Required |
|---|---|---|
| Camera platform, 34 N knock downwards at the edge of the camera | 8.6 | 3 |
| Camera platform, 30 N knock from the front | 8.9 | 3 |
| Upper arm, 30 N knock at camera height | 3.3 | 3 |
| Upper arm, 0.95 kg on a ball head, long term | 7.4 | 3 |
| Nut block, 100 N | 8.5 | 3 |
| Tripod connection, knock / tightened firmly | 4.2 / 1.9 | 3 / 1.5 |
| Camera thread in the upper arm, tightened firmly | 2.6 | 1.5 |
| Camera bracket, 30 N knock at camera height | 5.4 | 3 |
| Turn knob, tightened firmly | 2.5 | 1.5 |
| Tilt knob, tightened firmly | 2.7 | 1.5 |
| Clip of the box, 30 N knock on a corner of the box (one clip takes it all) | 5.8 | 3 |
| Clip of the box, bent while snapping it in | 9.1 | 1.5 |

## Known gaps

- Tracking accuracy under the sky has not been measured.
- The motor has not been tested under load in the assembled tracker.
- The camera platform, the bracket and the tee nut mounts are new and have not been printed yet. The arms fit 3/8" tee nuts up to 13 mm long with a 25 mm flange and a sleeve up to 12 mm thick. Sizes vary between makers, so measure yours before printing.
- The height of the ESP32 in the housing is estimated.
- The four small clips of the box are new and have not been printed yet. They replace one large clamp that worked well.
- The foot of the red dot finder has not been measured, so its holder is not ready to print.
