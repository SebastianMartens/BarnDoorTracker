# Software-Anleitung

[English](software.md) · **Deutsch** · [← Zur Übersicht](../README.de.md)

Das machst du nur einmal. Du brauchst einen Computer und ein USB-C-Kabel, das Daten übertragen kann, nicht nur Strom.

1. Installiere die kostenlose [Arduino IDE](https://www.arduino.cc/en/software).
2. Öffne in der Arduino IDE **Werkzeuge → Board → Boardverwalter**, suche nach `esp32` und installiere das Paket von **Espressif Systems**.
3. Lade dieses Projekt herunter (grüne Taste **Code** auf GitHub, dann **Download ZIP**) und entpacke es.
4. Öffne die Datei `firmware/startracker_esp32/startracker_esp32.ino`.
5. Suche weit oben die Zeile mit `WIFI_PASSWORD` und ersetze `bitte-aendern` durch ein eigenes Passwort. Es braucht mindestens 8 Zeichen. Du gibst es später am Handy ein.
6. Schließe den ESP32 an den Computer an.
7. Wähle **Werkzeuge → Board → ESP32 Dev Module** und unter **Werkzeuge → Port** den Anschluss, der beim Einstecken dazugekommen ist.
8. Drücke die Pfeiltaste **Hochladen** und warte, bis das Programm fertig meldet.

## Wenn es nicht klappt

- **Kein neuer Anschluss:** Probiere zuerst ein anderes Kabel, viele können nur laden. Sonst fehlt der Treiber für den USB-Chip auf der Platine (oft CP210x oder CH340).
- **Hochladen bleibt bei „Connecting…“ stehen:** Halte die BOOT-Taste auf der Platine gedrückt, bis das Hochladen beginnt.
- **Das WLAN „StarTracker“ erscheint nicht:** Prüfe, ob das Passwort mindestens 8 Zeichen hat.
- **Das Handy meldet „kein Internet“:** Das ist normal. Bleib verbunden.

Wenn du deine Kopie des Projekts weitergibst, veröffentliche dein Passwort nicht mit.

Weiter: [Bauanleitung](building.de.md)
