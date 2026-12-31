# Verkabelung

[English](wiring.md) · **Deutsch** · [← Zur Übersicht](../README.de.md) · [Bauanleitung](building.de.md)

**Zieh das USB-Kabel ab, bevor du ein Kabel steckst oder änderst.**

![Sechs Kabel vom ESP32 zum Motortreiber](images/wiring.de.svg)

Am ESP32 brauchst du nur eine Stiftreihe: die, die mit **5V** beginnt. Schau auf die Seite mit den Chips, die USB-Buchse zeigt nach oben. Die Reihe liegt dann rechts. Zähle von der USB-Buchse aus.

| Stift, von der USB-Buchse gezählt | Aufdruck am ESP32 | Anschluss an der Treiberplatine |
|---|---|---|
| 1 | 5V | + |
| 6 | GND | − |
| 9 | 27 | IN4 |
| 10 | 26 | IN3 |
| 11 | 25 | IN2 |
| 12 | 33 | IN1 |

Zum Schluss kommt der weiße Stecker des Motors in die weiße Buchse der Treiberplatine. Er passt nur in einer Richtung.

## Vor dem Einschalten prüfen

- 5V geht an **+** und GND an **−**. Vertauschen kann die Platinen zerstören.
- Der Stift direkt neben 5V heißt **CMD**. Er ist **nicht** GND.
- Der Aufdruck kann je nach ESP32-Platine anders sein. Verlass dich mehr auf den Aufdruck deiner Platine als auf die Position.
- Kein blankes Metall berührt etwas anderes.
