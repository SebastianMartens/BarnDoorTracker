# Bauanleitung

[English](building.md) · **Deutsch** · [← Zur Übersicht](../README.de.md)

Lies jeden Schritt ganz, bevor du anfängst. Nichts braucht hier Gewalt: Wenn etwas klemmt, feile Grate ab, statt fester zu drücken.

**Werkzeug:** Lötkolben (am besten mit Spitze für M8-Hülsen), Säge und Feile für die Gewindestange, Schraubenschlüssel 13 mm und 8 mm, Innensechskantschlüssel 2,5 mm, Schlüssel oder Schraubendreher für die M3-Schrauben, Lineal.

**Gut zu wissen:** Das Ende mit dem Scharnier ist das Nordende, dort steht NORD.

![Alle Hauptteile](images/tracker.de.png)

## Teile vorbereiten

1. **Säubern und fetten.** Grate an allen gedruckten Gewinden entfernen und etwas Fett auftragen. Jede Schraube einmal ein- und ausdrehen.
2. **Metallgewinde für die zwei Griffe.** Lötkolben auf etwa 230 °C stellen. **Das Metall wird sehr heiß**, danach ganz abkühlen lassen.
    - *Neigegriff:* M8-Hülse auf die offene Seite setzen, nicht auf die Seite mit dem schmalen Bund. Langsam und gerade hineindrücken, bis sie knapp unter der Oberfläche sitzt.
    - *Drehgriff (der mit der breiten runden Tasche):* 1/4-Zoll-Einschlagmutter in die Tasche legen, Hülse nach unten. Mit dem Lötkolben erwärmen und gerade eindrücken, bis ihre Zacken eingeschmolzen sind und der Flansch flach aufliegt.

    **Einschlagmuttern nie einschlagen**, der Kunststoff kann reißen. Prüfen, ob sich die Schrauben von Hand eindrehen lassen.
3. **Gewindestange kürzen** auf 106 mm. Beide Enden glatt feilen und prüfen, ob die M5-Mutter von Hand über die ganze Stange läuft.

## Unterer und oberer Arm

4. **Stativgewinde.** Eine 3/8-Zoll-Einschlagmutter oben in die runde Tasche im unteren Arm legen, Hülse nach unten. Einschmelzen wie die Mutter im Griff. Die Tasche ist flach, der Flansch steht etwa 1 mm über, das ist richtig. Die Hülse darf unten nicht herausragen. Steht sie vor, bündig feilen.
5. **Oberer Arm.** Die zweite 3/8-Zoll-Einschlagmutter in die Tasche an der **Unterseite** einschmelzen, Hülse nach oben. Auch hier steht der Flansch etwa 1 mm über. So zieht jede Schraube sie fester in den Arm. Dann von beiden Seiten je eine große Buchse bis zum Anschlag ins Scharnier drücken.
6. **Scharnier.** Arme zusammensetzen und die lange M8-Schraube durch das Scharnier stecken. Zwei Muttern aufdrehen. Die erste so weit, dass nichts wackelt und der Arm trotzdem von selbst zufällt. Die zweite fest gegen die erste drehen.

## Antrieb

7. **Lagerblock.** Die Stangenbuchse von oben in den Block drücken, den schmalen Hals voran. Er schaut unten 2 mm heraus. Bohrung leicht fetten.
8. **Stange.** Die Stange an einem Ende mit zwei gegeneinander gedrehten M5-Muttern festhalten, nicht mit der Zange am Gewinde. Am anderen Ende eine M5-Sicherungsmutter aufdrehen, Kunststoffring zum Stangenende, bis 2 bis 3 mm Stange herausschauen. Stange von unten durch die Buchse stecken. Oben die Scheibe auflegen und die zweite Sicherungsmutter aufdrehen, Kunststoffring nach oben. Anziehen, bis nichts mehr wackelt, dann ein kleines Stück zurück: Die Stange muss sich leicht mit den Fingern drehen. Die zwei Hilfsmuttern wieder abnehmen.
9. **Mutternblock.** Eine normale M5-Mutter (keine Sicherungsmutter, sie würde den Motor bremsen) flach in die seitliche Tasche schieben, bis ihr Loch mittig steht. Kein Kleber. Stange fetten und den Block von oben aufdrehen, die dicke Seite (6 mm) nach oben. Er muss mit zwei Fingern leicht über die ganze Stange laufen. Etwas Spiel nach oben und unten ist in Ordnung.
10. **Endkappe.** Oben auf die Stange drehen und mit Sekundenkleber sichern. Sie verhindert, dass die Arme zu weit aufgehen.
11. **Kupplung.** Mit dem Schlitz voran bis zum Anschlag auf die flache Motorwelle stecken. Kein Kleber. Geht es schwer, den Schlitz mit einer kleinen Feile etwas weiten. Nicht daraufschlagen, das schadet dem Getriebe im Motor.
12. **Motor.** Die zwei M3-Muttern in die seitlichen Taschen des Lagerblocks schieben. Motor von unten heranführen, das Kabel zeigt vom Scharnier weg. Stange langsam mit den Fingern drehen, bis ihre Mutter in den Sechskant der Kupplung rutscht. Dann liegt der Motor von selbst flach an. Mit den zwei Schrauben M3 × 12 von unten handfest anschrauben. Liegt er nicht flach an, die Stange weiterdrehen und ihn nicht mit den Schrauben heranziehen.
13. **Antrieb in die Arme setzen.** Arme schließen und den Antrieb von unten durch beide Schlitze schieben. Die vier M5-Gewindestifte mit dem Innensechskantschlüssel eindrehen, bis sie bündig sind. Sie schneiden ihr Gewinde selbst: gerade ansetzen, etwas Fett, nach jeder Umdrehung kurz zurück. Passt ein Stift nicht in einen Block, dessen Loch mit 5,5 mm aufbohren. Beide Blöcke müssen noch frei kippen.

    *Arme aus einer älteren Version gedruckt?* Deren Löcher sind für Gewindestifte M8 × 16 gemacht. Nimm diese, zusammen mit den zwei Blöcken aus derselben Version. Alte und neue Teile hier nicht mischen.

## Elektronik

Lade vorher das [Programm](software.de.md) auf den ESP32.

14. **Sechs Kabel am ESP32 anstecken**, wie in der [Verkabelung](wiring.de.md) gezeigt.
15. **Platinen ins Gehäuse.** ESP32 mit den Stiften nach oben: USB-Kante unter die zwei kleinen Nasen schieben, das andere Ende auf die zwei Zapfen legen und in den Haken drücken. Treiberplatine senkrecht in die Nuten schieben, Bauteile zum ESP32, Stifte IN1 bis IN4 oben auf der USB-Seite. Klares Fenster in die Führung an der Seitenwand schieben.
16. **Treiberplatine und Motor anschließen**, USB-Kabel abgezogen. Das Motorkabel seitlich am Motor vorbeilegen und eine Schlaufe lassen, denn der Motor kippt etwas mit.
17. **Gehäuse schließen.** Kabel nach innen legen, nichts darf den Motor berühren. Das Gehäuse so unter den unteren Arm halten, dass seine zwei kurzen Stege in den vorderen Aussparungen sitzen. Die vier kleinen Klipse sind alle gleich. Jeden oben in die Rille der Deckplatte einhängen und unten mit dem Daumen andrücken, bis der Haken im Schlitz klickt. Kein Kabel darf hinter einem Haken klemmen. Zum Öffnen das Gehäuse festhalten und die Klipse unten an der Lasche nach außen ziehen.

    *Schon das ältere Gehäuse mit vier Zungen gedruckt?* Oder das Gehäuse für die große Klammer? Beide passen weiterhin an den neuen Arm, aber nur mit der großen Klammer. Die kleinen Klipse brauchen das neue Gehäuse mit den vier Schlitzen. Beim Gehäuse mit Zungen vorher die Reste der zwei hinteren Zungen ganz entfernen und die vorderen bündig abschneiden.

## Kamera

![Die Kameraplattform von vorn und von unten](images/camera-platform.png)

18. **Kamerahalter.** Die 3/8-Zoll-Seite des Adapters in den oberen Arm drehen, bis nur noch das 1/4-Zoll-Gewinde herausschaut. Halter daraufsetzen, Richtung wählen und den Drehgriff von Hand festdrehen. Zum Schwenken später nur diesen Griff etwas lösen. Der Halter muss flach auf dem Arm liegen. Kippelt er, hat dein Adapter einen Bund: Nimm einen ohne.
19. **Kameraplattform.** An den Halter halten. Eine M8 × 30 von innen durch beide stecken, der Kopf sitzt in der Sechskant-Tasche. Den Neigegriff von Hand festdrehen.
20. **Kameraschraube.** 1/4-Zoll-Schraube in den kleinen Griff stecken und den Kopf in der Tasche festkleben. Trocknen lassen.
21. **Kamera befestigen.** Schraube von unten durch das Langloch stecken, Kamera aufsetzen und von Hand festdrehen. Die Schraube ragt etwa 4,5 mm in die Kamera. **Nimm keine längere Schraube**, sie kann die Kamera beschädigen. Wird die Schraube fest, bevor der Griff die Plattform berührt, hör sofort auf.
22. **Fangschnur.** Durch das Loch am freien Ende der Plattform ziehen, an die Trageöse der Kamera und an das Stativ binden. Lang genug lassen, damit sich die Kamera drehen kann.

*Deine Kamera sitzt auf einer Prismenschiene? Nimm statt der Schritte 19 bis 21 die [Schienenhalterung](rail-mount.de.md).*

## Erster Start

Mach das zu Hause, nicht im Dunkeln.

23. **Am Stativ befestigen.** Die 3/8-Zoll-Schraube des Stativs von unten in den unteren Arm drehen und von Hand festziehen. Hat dein Stativ eine 1/4-Zoll-Schraube, vorher das Reduzierstück bündig in den Arm drehen. Der Stativkopf darf beim Neigen das Gehäuse nicht berühren.
24. **Verbinden.** Powerbank anstecken. Das Licht blinkt schnell. Handy mit dem WLAN **StarTracker** verbinden und `http://192.168.4.1` öffnen.
25. **Richtung prüfen.** Auf **¼ turn open** (öffnen) tippen. Der obere Arm muss sich heben. Senkt er sich, auf **Reverse motor direction** (Drehrichtung umkehren) tippen.
26. **Startposition einstellen.** Mit **¼ turn open** (öffnen) und **¼ turn close** (schließen) den Spalt zwischen den Armen vorn auf 10 mm bringen. **5 turns** bewegt die Arme an der Stange etwa 4 mm in 30 Sekunden, **Stop** hält sofort an. Dann auf **Set start position** tippen. Finger aus dem Spalt.
27. **Testen.** Auf **Track** (nachführen) tippen und eine Stunde laufen lassen, dann auf **Rewind** (zurückspulen) tippen. Danach den Motor fühlen: Warm ist in Ordnung. Ist er zu heiß zum Anfassen, Stecker ziehen und nicht benutzen.

Die Startposition musst du nur neu einstellen, wenn du die Drehrichtung umkehrst oder die Stange von Hand drehst. Fällt der Strom aus, merkt sich der Tracker seine Position, auch bei laufendem Motor.

## Wenn etwas nicht klappt

| Problem | Das hilft |
|---|---|
| Gar kein Licht | USB-Kabel, Powerbank sowie 5V und GND prüfen |
| Die Powerbank schaltet sich ab | Du brauchst ein Modell, das auch bei kleinen Geräten anbleibt |
| Der Motor brummt, dreht aber nicht | Reihenfolge der vier Kabel IN1 bis IN4 prüfen |
| „Track“ tut nichts | Zuerst die Startposition einstellen |
| Die Kamera sinkt langsam ab | Beide Griffe von Hand nachziehen. Kunststoff gibt mit der Zeit nach, mach das also vor jeder Nacht |
| Die Arme klemmen | Anhalten, Scharniermuttern etwas lösen und die Stange fetten |

## Kugelkopf statt des gedruckten Halters

Du kannst einen Kugelkopf direkt auf den oberen Arm schrauben, für zusammen bis etwa 700 g (Kamera, Objektiv und Kugelkopf). Drehgriff lösen und den Kamerahalter abnehmen.

- **Kugelkopf mit 1/4-Zoll-Gewinde:** denselben Adapter verwenden.
- **Kugelkopf mit 3/8-Zoll-Gewinde:** einen Adapter mit 3/8 Zoll außen auf beiden Seiten verwenden.

Der Kugelkopf muss flach auf dem Arm aufliegen. Wird er vorher fest, ist der Adapter zu lang.

## Teile aus einer älteren Version

Ältere Arme und Kamerahalter sind für M8-Schrauben gemacht. Verwende sie weiter mit den M8-Teilen. Der alte Halter passt nicht auf den neuen oberen Arm und der neue nicht auf den alten.
