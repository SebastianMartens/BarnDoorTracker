# Wiring guide

**English** · [Deutsch](wiring.de.md) · [← Back to the overview](../README.md) · [Building guide](building.md)

**Unplug the USB cable before you connect or change any cable.**

![Six cables from the ESP32 to the motor driver](images/wiring.svg)

You only need one row of pins on the ESP32: the row that starts with **5V**. Look at the side with the chips, USB socket at the top. The row is then on the right. Count from the USB socket.

| Pin, counted from the USB socket | Label on the ESP32 | Connect to the driver board |
|---|---|---|
| 1 | 5V | + |
| 6 | GND | − |
| 9 | 27 | IN4 |
| 10 | 26 | IN3 |
| 11 | 25 | IN2 |
| 12 | 33 | IN1 |

Last, push the white plug of the motor into the white socket on the driver board. It only fits one way.

## Check before you switch on

- 5V goes to **+** and GND goes to **−**. Swapping them can destroy the boards.
- The pin right next to 5V is labelled **CMD**. It is **not** GND.
- Labels can differ between ESP32 boards. Trust the label printed on your board more than the position.
- No bare metal touches anything else.
