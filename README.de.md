# BarnDoorTracker

[English](README.md) · **Deutsch**

**Scharfe Fotos vom Nachthimmel, mit einer kleinen Kamera und dem Stativ, das du schon hast.**

Die Erde dreht sich. Deshalb werden Sterne auf lang belichteten Fotos zu kurzen Strichen. Dieses kleine Gerät dreht deine Kamera langsam mit dem Himmel mit, und die Sterne bleiben Punkte. Das meiste kommt aus dem 3D-Drucker, dazu ein paar Schrauben und ein kleiner Motor. Gesteuert wird mit dem Handy.

![Der Star Tracker mit allen beschrifteten Hauptteilen und der Bedientaste an der Unterseite des Gehäuses](docs/images/tracker.de.png)

> **Das ist ein Prototyp.** Motor, Elektronik und Handyseite sind auf dem Tisch getestet. Der ganze Tracker war noch nicht unter dem Nachthimmel im Einsatz, und der Kamerahalter mit seinen Gewinden wurde noch nicht gedruckt. Wie viel er trägt, ist berechnet, nicht gemessen. Lass den Entwurf vor dem Einsatz von jemandem mit technischer Erfahrung prüfen und sichere die Kamera immer mit der Fangschnur am Stativ.

## Ist das etwas für mich?

Du brauchst:

- einen **3D-Drucker** oder jemanden, der für dich druckt (Druckfläche mindestens 25 × 25 cm)
- eine **kleine Kamera** bis etwa 400 g mit normalem Stativgewinde und manueller Belichtung
- ein **Stativ** mit neigbarem Kopf und eine USB-**Powerbank**
- ein **Wochenende**: etwa 14 Stunden Druckzeit (läuft von allein), dazu der Zusammenbau

Elektronikwissen brauchst du nicht. Sechs Kabel werden gesteckt, nicht gelötet. Den Lötkolben brauchst du nur, um vier Metallgewinde in den Kunststoff zu drücken.

## Einkaufsliste

| Anzahl | Teil | Wofür |
|---|---|---|
| 1 | Motor **28BYJ-48, 5 V**, mit Treiberplatine **ULN2003** (meist zusammen verkauft) | Bewegt den Tracker |
| 1 | **ESP32 NodeMCU**, USB-C, 38 Stifte | Der kleine Computer |
| 6 | Jumper-Kabel, Buchse auf Buchse, 10 cm | Verbinden die beiden Platinen |
| 1 | Gewindestange M5, gerade, auf 106 mm gekürzt | Öffnet die Arme |
| 3 | Sechskantmuttern M5 | Eine läuft auf der Stange, zwei helfen nur beim Zusammenbau |
| 2 | Sicherungsmuttern M5 mit Kunststoffring | Unter und über dem Lagerblock |
| 1 | Unterlegscheibe M5, 10 mm breit | Unter der oberen Sicherungsmutter |
| 4 | Gewindestifte M5 × 16 mit Innensechskant 2,5 mm (ohne Kopf) | Auf ihnen kippen die zwei Blöcke des Antriebs |
| 2 | Schrauben M3 × 12, Kopf höchstens 6 mm breit, mit 2 Muttern M3 | Halten den Motor |
| 2 | **Einschlagmutter 3/8 Zoll-16 UNC**, Flansch 25 mm, Hülse etwa 11 mm lang | Stativgewinde im unteren Arm, Kameragewinde im oberen Arm |
| 1 | **Einschlagmutter 1/4 Zoll-20 UNC**, Flansch 19 mm, Hülse 8 bis 9 mm lang | Drehgriff des Kamerahalters |
| 1 | **Stativ-Gewindeadapter 3/8 Zoll außen auf 1/4 Zoll außen**, ohne Bund, 1/4-Zoll-Seite 8 bis 14 mm lang | Verbindet Kamerahalter oder Kugelkopf mit dem oberen Arm |
| 1 | *Nur wenn dein Stativ eine 1/4-Zoll-Schraube hat:* Reduzierstück, außen 3/8 Zoll, innen 1/4 Zoll | Stativ |
| 1 | Sechskantschraube M8 × 30, Gewinde bis zum Kopf | Neigegriff |
| 1 | Schraube M8 × 100 mit 2 Muttern | Scharnier (geht auch gedruckt, Metall ist besser) |
| 1 | Einschmelzhülse M8, Messing, 12,7 mm lang | Gewinde im Neigegriff |
| 1 | Sechskantschraube **1/4 Zoll-20 × 3/4 Zoll** (19 mm lang) | Hält die Kamera |
| | Etwa 500 g PETG-Filament und ein Rest transparentes PLA | Druckteile |
| | Silikon- oder PTFE-Fett, Sekundenkleber, 2 m reißfeste Schnur | Gewinde, Sichern, Fangschnur |
| | USB-C-Kabel **mit Datenleitung** | Strom und Programmieren |

Der Tracker passt auf normale Stative mit **3/8-Zoll-Schraube**, mit einem kleinen Reduzierstück auch auf solche mit **1/4 Zoll**. Die Schraube sollte mindestens 6 mm herausragen. Achte beim Kauf der Muttern auf **UNC**: Es gibt ein ähnliches Zollgewinde, das nicht richtig passt.

## In fünf Schritten gebaut

1. **Teile drucken.** Öffne [die Druckdatei](print/StarTracker_all_plates.3mf) und drucke die Platten 1 bis 6. → [Druckanleitung](docs/printing.de.md)
2. **Programm auf den ESP32 laden.** An den Computer anschließen und hochladen. → [Software-Anleitung](docs/software.de.md)
3. **Zusammenbauen.** Jeder Schritt ist beschrieben, mit dem nötigen Werkzeug. → [Bauanleitung](docs/building.de.md)
4. **Sechs Kabel stecken.** → [Verkabelung](docs/wiring.de.md)
5. **Einmal die Startposition einstellen.** → [Erster Start](docs/building.de.md#erster-start)

## Nachts benutzen

<img src="docs/images/phone.png" alt="Die Steuerseite auf dem Handy mit Tasten zum Nachführen, Anhalten und Zurückspulen" width="280" align="right">

1. Tracker auf das Stativ setzen und die Powerbank anstecken. Das USB-Kabel mit einer Schlaufe am Stativ festbinden, damit der Stecker nicht herausrutscht.
2. Den Pfeil **NORD** nach Norden richten. Durch das kleine Rohr am Scharnier schauen und den Stativkopf bewegen, bis der **Polarstern** in der Mitte steht.
3. Kamera auf dein Motiv richten und beide Griffe festdrehen.
4. Handy mit dem WLAN **StarTracker** verbinden und `http://192.168.4.1` öffnen.
5. Auf **Track** (nachführen) tippen, ein paar Sekunden warten und fotografieren. Beginne mit 30 Sekunden.

Der Tracker läuft knapp eine Stunde. Danach auf **Rewind** (zurückspulen) tippen, das dauert etwa 6 Minuten, und von vorn beginnen.

Die Seite ist auf Englisch und dunkelrot, damit deine Augen an die Dunkelheit gewöhnt bleiben.

| Taste | Bedeutung |
|---|---|
| Track | Nachführen: dem Himmel folgen |
| Stop | Anhalten |
| Rewind | Zurückspulen zum Anfang |
| ¼ turn close / open | Arme ein wenig schließen / öffnen |
| 5 turns close / open | Arme ein größeres Stück schließen / öffnen, etwa 30 Sekunden |
| Set start position | Startposition speichern |
| Reverse motor direction | Motor andersherum laufen lassen |

**Kein Handy dabei?** Nimm die Bedientaste unten am Gehäuse, zu sehen im [Hauptbild](docs/images/tracker.de.png). Kurz drücken startet oder stoppt, 2 Sekunden halten spult zurück.

**Was das Licht sagt:** Ein kurzer Blitz alle 3 Sekunden heißt bereit, schnelles Blinken heißt, die Startposition fehlt, Dauerlicht heißt, der Motor läuft.

**Strom weg im Betrieb?** Kabel wieder anstecken. Der Tracker merkt sich seine Position, der Motor bleibt aus, bis du ihn startest. Prüfe, ob der Polarstern noch in der Mitte steht, und tippe dann auf **Track** oder **Rewind**.

<br clear="right">

## Bitte vorsichtig sein

- **Finger aus dem Spalt zwischen den Armen.** Der Motor ist langsam, bleibt aber nicht von selbst stehen, wenn etwas im Weg ist.
- **Immer die Fangschnur** zwischen Kamera und Stativ benutzen.
- Griffe nur von Hand festdrehen, nie mit Werkzeug.
- Das Gehäuse ist nicht wasserdicht. Bei Regen oder starkem Tau abbauen.

## Häufige Fragen

**Funktioniert das auf der Südhalbkugel?** So nicht. Der Tracker ist für den Polarstern gebaut.

**Kann ich eine größere Kamera nehmen?** Die Plattform ist für kleine Kameras bis etwa 400 g gedacht. Für mehr kaufst du einen Kugelkopf und schraubst ihn statt des gedruckten Halters auf den oberen Arm. Kamera, Objektiv und Kugelkopf dürfen zusammen etwa 700 g wiegen. → [Kugelkopf](docs/building.de.md#kugelkopf-statt-des-gedruckten-halters)

**Meine Kamera sitzt auf einer Prismenschiene, wie viele Astrokameras.** Dafür gibt es eine zweite Halterung: [Schienenhalterung](docs/rail-mount.de.md).

**Was ist noch nicht fertig?** Der Halter für einen Leuchtpunktsucher (Druckplatte 9) und Tests des ganzen Trackers im Freien.

## Für Bastler und Entwickler

[Funktionsweise, Dateien und Änderungen am Entwurf](docs/repository.md) (auf Englisch)

## Lizenz

[Apache License 2.0](LICENSE)
