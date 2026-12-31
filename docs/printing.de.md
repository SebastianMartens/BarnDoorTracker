# Druckanleitung

[English](printing.md) · **Deutsch** · [← Zur Übersicht](../README.de.md)

Öffne [`print/StarTracker_all_plates.3mf`](../print/StarTracker_all_plates.3mf) in deinem Slicer. Die Datei ist mit Snapmaker Orca für den Snapmaker U1 erstellt. Bei einem anderen Drucker wählst du dein eigenes Druckerprofil und prüfst, ob die Einstellungen unten erhalten bleiben. Du kannst auch die Einzelteile aus [`stl/`](../stl) laden.

**Lass die Teile so liegen, wie sie sind.** So laufen die Schichten in der stabilen Richtung. Stützen sind nicht nötig. Die Namen in der Druckdatei sind englisch.

| Platte | Teile | Material | Zeit |
|---|---|---|---|
| 1 | Oberer Arm, Kamerahalter, 2 Sterngriffe | PETG oder PLA | 4 h 20 min |
| 2 | Kleinteile: Buchsen, Drehzapfen, Stellmuttern, Endkappe | PETG oder PLA | 1 h 5 min |
| 3 | Kameraplattform, Griff für die Kameraschraube, Mutternblock, Mutternhalter | PETG | 1 h 55 min |
| 4 | Unterer Arm | PETG | 3 h 35 min |
| 5 | Gehäuse für die Elektronik, Lagerblock, Kupplung | PETG | 2 h 40 min |
| 6 | Klares Fenster für das Statuslicht (eins als Ersatz) | Transparentes PLA | 3 min |
| 7 | Scharnierschraube mit 2 Muttern. Nur, wenn du keine aus Metall nimmst | PETG | 30 min |
| 8 | *Optional:* [Schienenhalterung](rail-mount.de.md) für Astrokameras | PETG | 3 h 15 min |
| 9 | *Optional:* Einsatz für einen 1/4-Zoll-Kugelkopf | PETG | 10 min |
| 10 | **Noch nicht drucken:** Halter für einen Leuchtpunktsucher. Seine Größe ist nur geschätzt | – | – |

Die Zeiten sind Schätzungen des Slicers für den Snapmaker U1.

## Einstellungen

In der Druckdatei ist alles schon eingestellt. Diese Tabelle brauchst du nur für die STL-Dateien.

| Teil | Schicht | Wände | Füllung |
|---|---|---|---|
| Oberer Arm | 0,24 mm | 6 | 40 % |
| Unterer Arm | 0,24 mm | 5 | 40 % |
| Kamerahalter, Sterngriffe | 0,24 mm | 4 | 40 % |
| Kameraplattform | 0,20 mm | 6 | 100 % |
| Griff für die Kameraschraube | 0,16 mm | 5 | 100 % |
| Mutternblock | 0,16 mm | 4 | 60 % |
| Mutternhalter | 0,20 mm | 4 | 100 % |
| Lagerblock | 0,20 mm | 4 | 60 % |
| Kupplung | 0,20 mm | 4 | 100 % |
| Gehäuse | 0,24 mm | 3 | 15 % |
| Fenster | 0,20 mm | 2 | 100 % |
| Buchsen, Stellmuttern, Endkappe, Scharniermuttern, Kugelkopf-Einsatz | 0,12 mm | 5 | 100 % |
| Drehzapfen, Scharnierschraube | 0,12 mm | 6 | 100 % |

Stückzahlen: 2 Sterngriffe, 2 große und 2 kleine Buchsen, 4 Drehzapfen (6 drucken, dann hast du Ersatz), 2 Stellmuttern (3 drucken), sonst je ein Teil.

Weiter: [Software-Anleitung](software.de.md)
