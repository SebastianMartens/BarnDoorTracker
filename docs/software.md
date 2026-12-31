# Software guide

**English** · [Deutsch](software.de.md) · [← Back to the overview](../README.md)

You do this once. You need a computer and a USB-C cable that can carry data, not only power.

1. Install the free [Arduino IDE](https://www.arduino.cc/en/software).
2. In the Arduino IDE open **Tools → Board → Boards Manager**, search for `esp32` and install the package by **Espressif Systems**.
3. Download this project (green **Code** button on GitHub, then **Download ZIP**) and unpack it.
4. Open the file `firmware/startracker_esp32/startracker_esp32.ino`.
5. Near the top, find the line with `WLAN_PASSWORT` and replace `bitte-aendern` with your own password. It needs at least 8 characters. You will type it into your phone later.
6. Connect the ESP32 to the computer.
7. Choose **Tools → Board → ESP32 Dev Module**, and under **Tools → Port** the port that appeared when you plugged it in.
8. Press the arrow button **Upload** and wait until it says that it is done.

## If it doesn't work

- **No new port appears:** try another cable first. Many cables only charge. Otherwise the driver for the USB chip on the board is missing (often CP210x or CH340).
- **Upload stops at "Connecting…":** hold the BOOT button on the board until the upload starts.
- **The Wi-Fi "StarTracker" doesn't show up:** check that the password has at least 8 characters.
- **The phone says "no internet":** that's normal. Stay connected.

If you share your copy of this project, don't publish your password with it.

Next: [Building guide](building.md)
