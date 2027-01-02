# Building guide

**English** · [Deutsch](building.de.md) · [← Back to the overview](../README.md)

Read each step completely before you start it. Nothing here needs force: if something gets stuck, remove burrs with a file instead of pushing harder.

**Tools:** soldering iron (ideally with a tip for M8 inserts), saw and file for the threaded rod, 13 mm and 8 mm wrench, 2.5 mm hex key, a key or screwdriver for the M3 screws, ruler.

**Good to know:** the hinge end of the tracker is the north end, marked NORD.

![All main parts](images/tracker.png)

## Prepare the parts

1. **Clean and grease.** Remove burrs from all printed threads and put a little grease on them. Turn each screw in and out once.
2. **Metal threads for the two knobs.** Set the soldering iron to about 230 °C. **The metal gets very hot**, let it cool completely afterwards.
    - *Tilt knob:* place the M8 insert on the open side, not the side with the narrow collar. Push it in slowly and straight until it sits just below the surface.
    - *Turn knob (the one with the wide round pocket):* lay the 1/4" tee nut into the pocket, sleeve facing down. Heat it with the soldering iron and press it down straight until its prongs have melted in and the flange lies flat.

    **Never hammer tee nuts in**, the plastic can crack. Check that the screws turn in by hand.
3. **Cut the threaded rod** to 106 mm. File both ends smooth and check that the M5 nut runs along the whole rod by hand.

## Lower and upper arm

4. **Tripod thread.** Lay a 3/8" tee nut into the round pocket on top of the lower arm, sleeve facing down. Melt it in like the one in the knob. The pocket is shallow, so the flange sticks up about 1 mm, that's right. The sleeve must not stick out at the bottom. If it does, file it flush.
5. **Upper arm.** Melt the second 3/8" tee nut into the pocket on the **underside**, sleeve facing up. Here too the flange sticks out about 1 mm. This way every screw pulls it tighter into the arm. Then push one large bushing into the hinge from each side, to the stop.
6. **Hinge.** Put the arms together and push the long M8 screw through the hinge. Add two nuts. Turn the first until nothing wobbles but the arm still falls shut by itself. Tighten the second against the first.

## Drive

7. **Bearing block.** Push the rod bushing into the block from above, narrow neck first. The neck sticks out 2 mm at the bottom. Grease the hole lightly.
8. **Rod.** Hold the rod at one end with two spare M5 nuts tightened against each other, not with pliers on the thread. Turn an M5 lock nut onto the other end, plastic ring facing the end, until 2 to 3 mm of the rod stick out. Push the rod through the bushing from below. Put the washer on top and turn on the second lock nut, plastic ring facing up. Tighten it until nothing wobbles, then turn it back a little: the rod must turn easily with your fingers. Take the two spare nuts off again.
9. **Nut block.** Slide a normal M5 nut (not a lock nut, it would slow down the motor) flat into the side pocket until its hole lines up. No glue. Grease the rod and turn the block onto it from above, the thick side (6 mm) facing up. It must run easily with two fingers along the whole rod. A little play up and down is fine.
10. **End cap.** Turn it onto the top of the rod and fix it with super glue. It keeps the arms from opening too far.
11. **Coupler.** Push it onto the flat motor shaft, slot first, to the stop. No glue. If it is tight, widen the slot a little with a small file. Don't hit it, that damages the gears of the motor.
12. **Motor.** Push the two M3 nuts into the side pockets of the bearing block. Bring the motor up from below, its cable pointing away from the hinge. Turn the rod slowly with your fingers until its nut slides into the hexagon of the coupler. The motor then lies flat by itself. Fix it with the two M3 × 12 screws from below, hand-tight. If it does not lie flat, keep turning the rod. Don't pull it up with the screws.
13. **Put the drive into the arms.** Close the arms and push the drive through both slots from below. Turn in the four M5 set screws with the hex key until they are flush. They cut their own thread: start straight, use a little grease, and turn back briefly after each turn. If a set screw does not fit into a block, drill the hole in the block to 5.5 mm. Both blocks must still tilt freely.

    *Arms printed from an older version?* Their holes are for M8 × 16 set screws. Use those, together with the two blocks from the same version. Don't mix old and new parts here.

## Electronics

Put the [software](software.md) on the ESP32 before this step.

14. **Plug the six cables into the ESP32** as shown in the [wiring guide](wiring.md).
15. **Boards into the box.** ESP32 with the pins facing up: slide the USB edge under the two small noses, lay the other end onto the two pegs and press it into the hook. Slide the driver board upright into its slots, parts facing the ESP32, pins IN1 to IN4 at the top on the USB side. Slide the clear window into the guide in the side wall.
16. **Connect the driver board and the motor**, USB unplugged. Lay the motor cable past the side of the motor and leave a loop, because the motor tilts a little.
17. **Close the box.** Tuck the cables in, nothing may touch the motor. Hold the box under the lower arm so that its two short ridges sit in the front notches. The four small clips are all the same. Hook each one into the groove on top of the cover plate, then press its lower end with your thumb until the hook clicks into the slot. No cable may get caught behind a hook. To open the box later, hold it and pull the clips outwards at the tab on their lower end.

    *Already printed the older box with four tongues?* Or the box for the large clamp? Both still fit the new arm, but only with the large clamp. The small clips need the new box with its four slots. On the box with tongues, first remove the rest of the two rear tongues completely and cut off the front ones flush.

## Camera

![The camera platform from the front and from below](images/camera-platform.png)

18. **Camera bracket.** Turn the 3/8" side of the adapter into the upper arm until only the 1/4" thread sticks out. Place the bracket on it, choose the direction and tighten the turn knob by hand. To turn the camera later, just loosen this knob a little. The bracket must lie flat on the arm. If it rocks, your adapter has a collar: use one without.
19. **Camera platform.** Hold it against the bracket. Push an M8 × 30 screw through both from the inside, its head sits in the hexagonal pocket. Tighten the tilt knob by hand.
20. **Camera screw.** Push the 1/4" screw into the small knob and glue its head into the pocket. Let it dry.
21. **Attach the camera.** Push the screw through the long slot from below, put the camera on top and tighten by hand. The screw reaches about 4.5 mm into the camera. **Don't use a longer screw**, it can damage the camera. If the screw gets tight before the knob touches the platform, stop at once.
22. **Safety cord.** Pull it through the hole at the free end of the platform, tie it to the strap eyelet of the camera and to the tripod. Leave it long enough to turn the camera.

*Your camera sits on a dovetail rail? Use the [rail mount](rail-mount.md) instead of steps 19 to 21.*

## First start

Do this at home, not in the dark.

23. **Attach to the tripod.** Turn the 3/8" tripod screw into the lower arm from below and tighten it by hand. If your tripod has a 1/4" screw, first turn the reducer bushing into the arm until it is flush. The tripod head must not touch the box when you tilt it.
24. **Connect.** Plug in the power bank. The light blinks fast. Connect your phone to the Wi-Fi **StarTracker** and open `http://192.168.4.1`.
25. **Check the direction.** Tap **¼ turn open**. The upper arm must go up. If it goes down, tap **Reverse motor direction**.
26. **Set the start position.** Use **¼ turn open** and **¼ turn close** until the gap between the arms is 10 mm at the front. **5 turns** moves about 4 mm at the rod in 30 seconds, **Stop** ends it at once. Then tap **Set start position**. Keep your fingers out of the gap.
27. **Test it.** Tap **Track** and let it run for an hour, then **Rewind**. Afterwards feel the motor: warm is fine. If it's too hot to touch, unplug it and don't use it.

You only need to set the start position again if you reverse the motor or turn the rod by hand. If the power goes off, the tracker keeps its position, even while the motor is running.

## If something doesn't work

| Problem | Try this |
|---|---|
| No light at all | Check the USB cable, the power bank, and 5V and GND |
| The power bank switches itself off | It needs a model that stays on with small devices |
| The motor hums but doesn't turn | Check the order of the four cables IN1 to IN4 |
| "Track" does nothing | Set the start position first |
| The camera slowly sinks | Tighten both knobs again, by hand. Plastic gives way over time, so do this before every night |
| The arms get stuck | Stop, loosen the hinge nuts a little and grease the rod |

## Ball head instead of the printed holder

You can screw a ball head directly onto the upper arm, for up to about 700 g in total (camera, lens and head). Loosen the turn knob and take off the bracket.

- **Ball head with a 1/4" thread:** use the same adapter.
- **Ball head with a 3/8" thread:** use an adapter with 3/8" male on both sides.

The ball head must lie flat on the arm. If it gets tight before that, the adapter is too long.

## Parts from an older version

Older arms and brackets are made for M8 screws. Keep using them with the M8 parts. The old bracket doesn't fit the new upper arm, and the new one doesn't fit the old arm.
