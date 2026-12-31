# Star Tracker mit Schrittmotor: Aufbau

Bauanleitung, erzeugt aus dem CAD-Modell (`cad/build_it.tab.txt`).

## Werkzeug

- Lötkolben mit Spitze für M8-Einschmelzhülsen
- Säge und Feile für die Gewindestange
- Zange oder Schraubenschlüssel 8 mm
- 2 Schraubenschlüssel oder Zangen bis 16 mm
- Breiter Schlitzschraubendreher
- Lineal
- Computer mit Arduino IDE
- Handy mit Browser
- Messschieber

## Schritte

### 1. Gedruckte Gewinde gängig machen

- Schrauben liegend auf der flachen Seite drucken, Schichthöhe 0,12 mm, 100 % Füllung. Ist im Druckfile eingestellt.
- Alle gedruckten Gewinde fetten. Gegen Verschleiß je einen Satz gedruckte Schrauben und Zapfen als Ersatz mitdrucken.
- Klemmt etwas, Grate abfeilen, nicht mit Gewalt drehen.
- Motor und Platinen sind nachgemessen. Geschätzt sind noch die Höhen von ESP32 und Treiberplatine mit Kabeln.

### 2. M8-Einschmelzhülsen in beide Sterngriffe einschmelzen

- Lötkolben auf etwa 230 °C. Hülse von der offenen Oberseite aufsetzen, nicht von der Seite mit dem schmalen Bund. Langsam und gerade hineindrücken, bis sie knapp unter der Oberfläche sitzt.
- Ganz abkühlen lassen, sie wird sehr heiß. Danach muss eine M8-Schraube von Hand leicht durchlaufen.
- Hülse schief? Nur den Griff neu drucken.

### 3. M8-Mutter für das Stativ in den unteren Arm legen

- Große Scheibe flach in die Tasche legen, Mutter darauf, Mutternhalter darüber: Seine Nasen greifen in die zwei Nuten.
- Die Mutter steht etwa 3 mm über den Arm, das ist richtig so.
- Halter mit wenig Sekundenkleber an den Nasen sichern. Kein Kleber ins Gewinde.

### 4. Buchsen und Schwenkschraube in den oberen Arm

- Je eine große Gleitbuchse von vorn und hinten bis zum Anschlag eindrücken.
- Eine M8 × 30 aus Metall als Schwenkschraube jetzt von unten durchstecken: Später kommst du schlecht heran.
- Der Kugelkopf-Einsatz bleibt für später in seiner Tasche neben dem Pfeil.

### 5. Scharnier mit der langen Schraube verbinden

- Lange M8-Schraube von vorn durchstecken, zwei Muttern aufdrehen.
- Die erste so weit, dass nichts wackelt und der Arm noch von selbst zufällt. Die zweite fest dagegen kontern.

### 6. Zwei kleine Buchsen in den Lagerblock

- Beide übereinander von oben, bis auf den Bund. Bohrung leicht fetten.

### 7. Gewindestange einsetzen und kontern

- Stange auf 106 mm kürzen, Enden sauber entgraten und fetten.
- Die Stange schneidet sich ihr Gewinde in die gedruckten Muttern: gerade ansetzen, langsam drehen.
- Erste Mutter 7 mm vom unteren Ende, Stange von unten durch die Buchsen. Zweite Mutter von oben leicht dagegen.

### 8. M5-Mutter in den Mutternblock schieben

- Normale Sechskantmutter M5, 4 bis 4,7 mm dick. Vorher prüfen, dass sie von Hand leicht über die ganze Stange läuft.
- Mutter flach in die seitliche Tasche schieben, bis ihr Loch mittig unter dem Loch im Block steht. Kein Kleber.
- Etwas Spiel nach oben und unten ist richtig: Das Gewicht des Arms drückt den Block immer auf die Mutter.

### 9. Mutternblock aufdrehen, Endkappe sichern

- Block mit der eingelegten M5-Mutter von oben auf die gefettete Stange drehen, die dicke Seite über der Tasche (6 mm) nach oben. Die Stange hält die Mutter danach in der Tasche.
- Einmal über die ganze Länge drehen: Er muss mit zwei Fingern leicht laufen. Klemmt er, Stange und Mutter auf Grate prüfen.
- Dicht über den Lagerblock stellen.
- Endkappe ganz aufdrehen und mit Sekundenkleber sichern: Sie ist der Endanschlag.

### 10. Kupplung auf die Stange schrauben

- Einen Tropfen Sekundenkleber ins runde Loch, nicht in den Schlitz.
- Von unten aufdrehen und gegen die Mutter darüber festziehen (16 mm oder Zange).

### 11. Motor unter den Block klicken

- Welle in den Schlitz der Kupplung führen, dabei die Stange drehen. Kabel zeigt nach vorn, weg vom Scharnier.
- Hochschieben, bis beide Federarme unter die Motorlaschen schnappen. Die Stifte müssen in den Löchern der Laschen sitzen.
- Lösen: beide Arme leicht nach außen biegen.

### 12. Antrieb in beide Arme einsetzen

- Arme zuklappen, Antrieb von unten durch beide Schlitze schieben. Passen die Löcher nicht, den oberen Block auf der Stange verdrehen.
- Vier Drehzapfen mit dem Schlitzschraubendreher eindrehen, bis sie bündig sind.
- Beide Blöcke müssen noch frei kippen.

### 13. ESP32 programmieren

- Am besten vor dem Drucken des Gehäuses.
- startracker_esp32.ino in der Arduino IDE öffnen, dazu das Boardpaket „esp32“ von Espressif installieren. Oben im Programm ein eigenes WLAN-Passwort eintragen.
- Board „ESP32 Dev Module“ und den USB-Anschluss wählen, dann hochladen.
- Aufdruck an den zwei Tastern lesen: BOOT liegt auf der Seite gegenüber der 5V-Reihe, 3,5 mm von der USB-Kante. Danach richtet sich die Taste im Gehäuse.

### 14. Platinen und Fenster ins Gehäuse einsetzen

- Sechs Kabel zuerst am ESP32 anstecken, alle in einer Reihe. Von der USB-Seite gezählt: 5V ist Stift 1, GND Stift 6, dann 27, 26, 25, 33 auf 9 bis 12.
- Vorsicht: Der Stift direkt neben 5V heißt CMD und ist nicht GND.
- ESP32 mit den Stiften nach oben: USB-Kante schräg unter die zwei Nasen schieben, anderes Ende auf die zwei Zapfen setzen und in den Haken drücken.
- Treiberplatine senkrecht in die Nuten schieben, Bauteile zum ESP32, Stifte IN1 bis IN4 zur USB-Seite und oben, + und − unten.
- Klare Scheibe von oben in die Führung an der Seitenwand schieben. Kein Kleber nötig, die Deckplatte hält sie.

### 15. Kabel ohne Strom verbinden

- USB-Kabel abziehen. Gehäuse dicht unter den Arm halten oder den Tracker auf die Seite legen.
- 5V an + und GND an − der Treiberplatine. Nicht vertauschen.
- 33 an IN1, 25 an IN2, 26 an IN3, 27 an IN4.
- Motorstecker in die weiße Buchse. Kabel seitlich am Motor vorbei legen, mit Schlaufe: Der Motor kippt mit.

### 16. Gehäuse unter den Arm klicken

- Kabel nach innen legen, nichts einklemmen, nichts am Motor schleifen lassen.
- Vier Zungen durch die Aussparungen der Deckplatte schieben, bis sie einrasten. Die Platte hält die Treiberplatine fest.
- Öffnen ohne Werkzeug: Zungen nacheinander leicht nach außen ziehen.
- Arm ganz öffnen und schließen: Der Motor darf nirgends anstoßen.

### 17. Drehrichtung und Nullpunkt einstellen

- Powerbank anstecken. Handy mit dem WLAN „StarTracker“ verbinden und http://192.168.4.1 öffnen.
- „¼ Umdrehung auf“: Der Arm muss sich heben. Sonst „Drehrichtung umkehren“.
- Mit „auf“ und „zu“ vorn 10 mm Luft zwischen den Armen einstellen, dann „Null setzen“.
- Finger aus dem Spalt: Der Motor bleibt nicht von selbst stehen.

### 18. Taste und Leuchtfenster testen

- Erst nach „Null setzen“ testen, denn vorher startet der Motor per Taste nicht. Die Taste liegt unten am Gehäuse neben der USB-Buchse, mit fühlbarem Ring. Beim Drücken oben am Arm gegenhalten.
- Kurz drücken: Start oder Stopp. 2 Sekunden halten: Zurückspulen. Läuft der Motor, stoppt ihn jeder Druck sofort. Finger aus dem Spalt, wenn sich etwas bewegt.
- Fenster an der Seite: kurzer Blitz alle 3 s = bereit, schnelles Blinken = Nullpunkt fehlt, Dauerlicht = Motor läuft, dunkel = kein Strom.
- Bleibt alles dunkel, Stromkabel und Powerbank prüfen.
- Das Gehäuse hat keine Lüftung: Nach der ersten Stunde fühlen, ob der Motor nur warm ist. Ist er zu heiß zum Anfassen, abschalten.
- Reagiert die Taste nicht oder startet der ESP32 neu, stimmt ihre Lage nicht: Taster nachmessen und im Gehäuse anpassen.

### 19. Kamerahalter auf den oberen Arm setzen

- Halter auf die Schwenkschraube setzen, Sterngriff handfest drehen, nie mit Zange oder Schlüssel.
- Die Metallschraube hält mehr aus als das Druckteil: Zu fest zieht es die Hülse aus dem Griff oder quetscht den Halter.

### 20. Schienenaufnahme an den Halter schrauben

- Normale M8-Mutter innen an der Rückwand ansetzen und in der Sechskant-Tasche ganz nach oben schieben. Ein Tupfer Sekundenkleber am Rand, keiner ins Gewinde.
- Aufnahme an die Wange halten, eine M8 × 30 von innen durch beide stecken. Die Schiene verdeckt sie später.
- Sterngriff außen handfest drehen.

### 21. Klemmleiste und Klemmschraube einsetzen

- Dritte M8 × 30 in den kleinen Griff stecken, Kopf mit etwas Sekundenkleber in die Sechskant-Tasche. Trocknen lassen.
- Leiste von vorn einschieben, Kerbe nach oben. Sie liegt hinten in der Nut und vorn auf der schmalen Auflage. Schraube eindrehen, bis ihr Ende in der Kerbe steht. Leiste muss noch wackeln.

### 22. Kamera mit Schiene einschieben

- Kamera bleibt auf ihrer Platte. Schiene von vorn bis zum hinteren Anschlag schieben, Klemmschraube mit zwei Fingern festdrehen und an der Kamera rütteln.
- Nie einen Schlüssel an die Klemmschraube setzen: Sie sprengt sonst die gedruckte Aufnahme. Der Griff ist deshalb so klein.
- Fangschnur durch die Öse der Aufnahme, um die Kamera und an das Stativ binden. Lang genug zum Schwenken.
- Kunststoff gibt nach: vor jeder Nacht nachziehen.

### 23. Sucherfuß messen, dann den Halter drucken

- Leuchtpunktsucher vom Teleskop nehmen. Mit dem Messschieber am Fuß messen: Breite an der breitesten Stelle, Breite an der schmalsten, Höhe der Schräge, Länge.
- Im Teil „Sucherhalter“ Breite und Höhe eintragen. Schräge = Winkel, dessen Tangens (breit − schmal) ÷ 2 ÷ Höhe ist. 32,5 mm, 7 mm und 20° sind nur geschätzt.
- Der Fuß darf bis 37 mm lang sein, längere stehen vorn über. Sitzt er zu stramm oder zu lose, nur diesen kleinen Halter neu drucken, der Arm bleibt.

### 24. Sucherhalter auf den unteren Arm schieben

- Von der Nordseite auf die Schiene neben dem Peilrohr schieben, bis zum Anschlag.
- Untere M8-Schraube handfest eindrehen, bis nichts mehr wackelt.

### 25. Leuchtpunktsucher einsetzen und sichern

- Klemmschraube weit herausdrehen. Sucher von der Nordseite einschieben, Scheibe nach Norden, bis zum Anschlag.
- Klemmschraube nur mit zwei Fingern anziehen, dann am Sucher rütteln. Nie mit Zange: Sie drückt sonst Dellen in den Fuß.
- Schnur durch das Loch im Halter, um den Sucher und um das Peilrohr binden. Sie soll ihn auffangen, falls ein Druckteil bricht.

### 26. Auf dem Stativ zum Polarstern ausrichten

- M8 × 30 von unten durch die Halteplatte in den Arm drehen, bis sie oben aus der Mutter schaut. Keine längere Schraube: Sie stößt an den oberen Arm.
- Mit kurzem Schlüssel handfest anziehen, höchstens 2,5 Nm. Zu viel Kraft zerdrückt den Kunststoff.
- Eine Stativplatte bis 55 × 75 mm passt längs und quer, wenn die Schraube in ihrer Mitte sitzt. Der Stativkopf darf das Gehäuse beim Neigen nicht berühren. Kopf auf deinen Breitengrad neigen.
- Pfeil NORD nach Norden. Mit dem Leuchtpunkt den Polarstern suchen, dann durch die kleine Öffnung des Peilrohrs schauen und ihn in die Mitte stellen.
- Erst danach die Kamera auf das Motiv richten. Sucher ausschalten, sonst ist die Batterie bald leer.

### 27. Leuchtpunkt einmal auf das Peilrohr einstellen

- Einen weit entfernten Punkt, mindestens einige hundert Meter, oder den Polarstern in die Mitte des Peilrohrs stellen. Nie auf die Sonne zielen. Stativ festklemmen.
- Nur an den zwei Stellschrauben des Suchers drehen, bis der Punkt auf derselben Stelle steht. Danach noch einmal durch das Peilrohr prüfen.
- Der Punkt ist dann so genau wie das Peilrohr, nicht genauer. Nach jedem Abnehmen des Suchers kurz nachprüfen. Danach ausschalten.

### 28. Nachführen mit Taste oder Handy

- USB-C-Kabel mit einer Schlaufe an der Fangschnur sichern, Powerbank an das Stativ hängen.
- Taste kurz drücken oder am Handy „Nachführen“, kurz warten, dann die Kamera auslösen.
- Nach 59 Umdrehungen, knapp einer Stunde, stoppt der Motor. Zurückspulen dauert etwa 6 Minuten. Dabei Finger aus dem Spalt: Die Arme schließen langsam, aber mit Kraft.
- Ausschalten: erst stoppen, dann das USB-Kabel ziehen. Sonst muss Null neu gesetzt werden.
- Bei Regen oder starkem Tau abbauen: Das Gehäuse ist nicht wasserdicht.

### 29. Später: Kugelkopf statt Kamerahalter

- Optional, für Systemkamera oder leichte DSLR bis etwa 700 g samt Objektiv.
- Halter und M8-Schwenkschraube abnehmen. Einsatz aus der Tasche drücken und von unten in die Schwenkbohrung stecken.
- Metallschraube 1/4 Zoll-20 × 16 mm von unten, Kugelkopf von oben aufdrehen. Fangschnur an den Kameragurt.
