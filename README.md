# BarnDoorTracker

**English** · [Deutsch](README.de.md)

**Take sharp photos of the night sky with a small camera and a tripod you already own.**

The Earth turns, so stars become short lines in long exposures. This little device slowly turns your camera along with the sky, so the stars stay points. You 3D print most of it, add a few screws and a small motor, and control it with your phone.

![The star tracker with all its main parts labelled, and the control button on the underside of the box](docs/images/tracker.png)

> **This is a prototype.** Motor, electronics and phone page have been tested on the bench. The complete tracker has not been tested under the night sky yet, and the camera platform has not been printed yet. How much it can carry is calculated, not measured. Please have someone with technical experience check the design before you use it, and always tie your camera to the tripod with the safety cord.

## Is this for me?

You need:

- a **3D printer**, or someone who prints for you (print bed of at least 25 × 25 cm)
- a **small camera** up to about 400 g with a normal tripod thread and manual exposure
- a **tripod** with a head that tilts, and a USB **power bank**
- a **weekend**: about 14 hours of printing (it runs on its own), plus time to put it together

You don't need to know electronics. Six cables are plugged in, not soldered. The only hot tool is a soldering iron, used to press two metal threads into plastic.

## What to buy

| Qty | Part | What it is for |
|---|---|---|
| 1 | Motor **28BYJ-48, 5 V**, with driver board **ULN2003** (usually sold together) | Moves the tracker |
| 1 | **ESP32 NodeMCU** board, USB-C, 38 pins | The small computer |
| 6 | Jumper wires, female to female, 10 cm | Connect the two boards |
| 1 | M5 threaded rod, straight, cut to 106 mm | Opens the arms |
| 3 | M5 hex nuts | One runs on the rod, two only help during assembly |
| 2 | M5 lock nuts with plastic ring | Below and above the bearing block |
| 1 | M5 washer, 10 mm wide | Under the upper lock nut |
| 4 | M5 × 16 set screws with a 2.5 mm hex socket (no head) | The two blocks of the drive tilt on them |
| 2 | M3 × 12 screws, head at most 6 mm wide, with 2 M3 nuts | Hold the motor |
| 3 | M8 × 30 hex screw, threaded all the way | Tripod, turn knob, tilt knob |
| 1 | M8 hex nut | Tripod |
| 1 | M8 large washer, 24 mm wide, 2 mm thick | Tripod |
| 1 | M8 × 100 screw with 2 nuts | Hinge (can also be printed, metal is better) |
| 2 | M8 heat-set insert, brass, 12.7 mm long | Threads in the two star knobs |
| 1 | Hex screw **1/4"-20 × 3/4"** (19 mm long) | Holds the camera |
| | About 480 g of PETG filament and a scrap of transparent PLA | Printed parts |
| | Silicone or PTFE grease, super glue, 2 m strong cord | Threads, fixing, safety cord |
| | USB-C **data** cable | Power and programming |

The tracker is held on the tripod by an M8 screw, not by the usual camera screw. Your tripod plate therefore needs an **8 mm hole** and should be about 10 mm thick. Check this first.

## Build it in five steps

1. **Print the parts.** Open [the print file](print/StarTracker_all_plates.3mf) and print plates 1 to 6. → [Printing guide](docs/printing.md)
2. **Put the software on the ESP32.** Connect it to a computer and press one button. → [Software guide](docs/software.md)
3. **Put it together.** Every step is described, with the tools you need. → [Building guide](docs/building.md)
4. **Plug in the six cables.** → [Wiring guide](docs/wiring.md)
5. **Set the start position once.** → [First start](docs/building.md#first-start)

## Use it at night

<img src="docs/images/phone.png" alt="The control page on the phone, with buttons for tracking, stop and rewind" width="280" align="right">

1. Put the tracker on the tripod and plug in the power bank. Tie a loop of the USB cable to the tripod, so the plug can't be pulled out.
2. Point the arrow marked **NORD** (north) to the north. Look through the small tube at the hinge and move the tripod head until the **North Star** is in the middle.
3. Point your camera at whatever you like and tighten both knobs.
4. Connect your phone to the Wi-Fi **StarTracker** and open `http://192.168.4.1`.
5. Tap **Track**, wait a few seconds and take your photo. Try 30 seconds first.

It runs for almost an hour. Then tap **Rewind**, which takes about 6 minutes, and start again.

The page is dark red so it doesn't spoil your night vision.

| Button | Meaning |
|---|---|
| Track | Start following the sky |
| Stop | Stop the motor |
| Rewind | Go back to the start |
| ¼ turn close / open | Close / open the arms a little |
| 5 turns close / open | Move the arms further, about 30 seconds |
| Set start position | Save the current position as the start |
| Reverse motor direction | Make the motor turn the other way |

**No phone at hand?** Use the control button on the bottom of the box, shown in the [main picture](docs/images/tracker.png). Press it briefly to start or stop, hold it for 2 seconds to rewind (the lettering "ZURÜCK" is German for "back").

**What the light says:** a short flash every 3 seconds means ready, fast blinking means the start position is missing, steady means the motor is running.

**Power gone while running?** Plug the cable back in. The tracker remembers its position, the motor stays off until you start it. Check that the North Star is still in the middle, then tap **Track** or **Rewind**.

<br clear="right">

## Please be careful

- **Keep fingers out of the gap between the arms.** The motor is slow but does not stop by itself when something is in the way.
- **Always use the safety cord** between camera and tripod.
- Tighten the knobs by hand only, never with a tool.
- The box is not waterproof. Pack up when it rains or gets very damp.

## Common questions

**Does it work in the southern hemisphere?** Not as it is. It is designed for the North Star.

**Can I use a bigger camera?** The camera platform is meant for small cameras up to about 400 g. There is an optional insert for a ball head that you buy separately, for camera, lens and ball head up to about 700 g in total.

**My camera sits on a dovetail rail, as many astronomy cameras do.** There is a second mount for that: [Rail mount](docs/rail-mount.md).

**What is still unfinished?** The holder for a red dot finder (print plate 10), and tests of the whole tracker outdoors.

## For makers and developers

[How it works, files in this repository and how to change the design](docs/repository.md)

## License

[Apache License 2.0](LICENSE)
