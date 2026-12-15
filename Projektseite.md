# Holzblockvernichter 3000 – Projektseite

**Ein selbst konstruierter Turm, der Ziele per Ultraschall erkennt, anvisiert und mit einer federbetriebenen Abschussvorrichtung auslöst**

von Leo Hennenberger und Lenny Goedeke.  
Stormarnschule Ahrensburg · Profilseminar 12p · Schuljahr 2026/27  
Lehrer: Herr Buhl

📓 [Arbeitstagebuch](README.md) · 🛒 [Einkaufsliste](https://github.com/leolenny-187/Einkaufsliste) · 🧊 [3D-Modelle in Tinkercad](#modelle)


---

## Inhalt

1. [Einleitung](#einleitung)
2. [Die Technik](#technik)
   - [Arduino](#arduino) · [Ultraschallsensor](#ultraschall) · [Servos und Servotreiber](#servos) · [Materialliste](#material)
3. [Der Aufbau](#aufbau)
   - [Stativ und Radar](#stativ) · [Abschussvorrichtung](#abschuss) · [Elektronik](#elektronik)
4. [Funktionsweise und Code](#code)
   - [Programmablauf](#ablauf) · [Kalibrierung der Servos](#kalibrierung) · [Hauptprogramm](#hauptprogramm)
5. [Projektverlauf](#verlauf)
6. [Probleme und Lösungen](#probleme)
7. [Sicherheit](#sicherheit)
8. [Ergebnis](#ergebnis)
9. [Fazit und Ausblick](#fazit)
10. [Quellen und Hilfsmittel](#quellen)
11. [Eigenständigkeitserklärung](#erklaerung)

---

<a name="einleitung"></a>
## 1. Einleitung

Der *Holzblockvernichter 3000* ist ein etwa 20 cm großer Turm aus selbst konstruierten, 3D-gedruckten Teilen. Er soll Holzblöcke in seiner Umgebung selbstständig erkennen, sich auf sie ausrichten und eine kleine Kugel auf sie abschießen.

Dafür haben wir uns folgende Ziele gesetzt:

- **Radar:** Ein Ultraschallsensor sitzt auf zwei Servos (horizontal und vertikal) und tastet einen Bereich von etwa 180° ab.
- **Zielerkennung:** Befindet sich ein Gegenstand näher als ein festgelegter Abstand (aktuell 50 cm), gilt er als Ziel.
- **Ausrichtung:** Das Abschussrohr sitzt auf zwei weiteren Servos und dreht und neigt sich in Richtung des Ziels.
- **Auslösen:** Ein fünfter Servo löst den gespannten Zugbolzen aus. Das Nachladen geschieht von Hand.
- **Eigene Konstruktion:** Stativ und Abschussvorrichtung haben wir selbst in Tinkercad modelliert und 3D-drucken lassen.
- **Motivation:** Wir wollten ein interessantes, leicht herausforderndes, aber dennoch machbares Projekt machen und dafür hat sich der Holzblockvernichter 3000 sehr gut angeboten.


---

<a name="technik"></a>
## 2. Die Technik

<a name="arduino"></a>
### Arduino

Der Arduino Uno ist ein Mikrocontroller-Board, das Sensoren auslesen und Motoren ansteuern kann. Programmiert wird er in der Arduino IDE in einer an C++ angelehnten Sprache. Jedes Programm (Sketch) besteht aus der Funktion `setup()`, die beim Start einmal ausgeführt wird, und der Funktion `loop()`, die danach endlos wiederholt wird. In unserem Projekt liest der Arduino den Ultraschallsensor aus, berechnet daraus die Zielposition und gibt die Stellbefehle an den Servotreiber weiter.

<a name="ultraschall"></a>
### Ultraschallsensor

Der **Ultraschallsensor (HC-SR04)** sendet einen kurzen, für Menschen unhörbaren Schallimpuls aus und misst, wie lange es dauert, bis das Echo zurückkommt. Weil der Schall den Weg hin und zurück zurücklegt, gilt:

**Abstand = Laufzeit × Schallgeschwindigkeit ÷ 2** (Schallgeschwindigkeit ≈ 343 m/s)

Bei einem Ziel in 50 cm Entfernung dauert das etwa 2,9 ms. Wichtig: Der Sensor misst nur den Abstand. Ob das Objekt ein Holzblock oder etwas anderes ist, kann er nicht unterscheiden (siehe [Sicherheit](#sicherheit)).

<a name="servos"></a>
### Servos und Servotreiber

Ein Servo ist ein kleiner Motor mit eingebauter Positionsregelung. Er bekommt alle 20 ms (also mit 50 Hz) einen elektrischen Puls. Die **Länge dieses Pulses** bestimmt, welchen Winkel der Servo anfährt. Wir verwenden fünf Mini-Servos: zwei für das Radar, zwei zum Ausrichten des Abschussrohrs und einen als Auslöser.

Fünf Servos direkt am Arduino zu betreiben, wäre unübersichtlich, und das Board könnte nicht genug Strom liefern. Deshalb nutzen wir einen **Servotreiber (PCA9685)**. Er hat 16 Kanäle, erzeugt die Servosignale selbst und bekommt vom Arduino nur über zwei Datenleitungen (I²C: SDA und SCL) mitgeteilt, welcher Servo wohin soll. Die Servos werden über einen eigenen Stromanschluss am Treiber versorgt. Angesteuert wird er mit der Bibliothek *Adafruit PWM Servo Driver*.

<a name="material"></a>
### Materialliste

| Bauteil | Anzahl | Verwendung |
|---|---|---|
| Arduino Uno R3 (kompatibel) | 1 | Steuerung |
| Ultraschallsensor | 1 | Abstandsmessung (Radar) |
| Mini-Servo (Reely) | 5 | 2× Radar, 2× Ausrichtung, 1× Auslöser |
| Servotreiber PCA9685 (16 Kanäle) | 1 | Ansteuerung der Servos |
| Breadboard und Steckkabel | 1 Set | Verkabelung und Stromverteilung |
| Netzteil | 1 | Stromversorgung |
| Feder (M140) | 1 | Antrieb des Zugbolzens |
| Stahlkugeln | 1 Packung | Munition |
| 3D-Druckteile (Stativ, Federrohr, Lauf, Zugbolzen) | – | eigene Konstruktion |

Gesamtkosten laut [Einkaufsliste](https://github.com/leolenny-187/Einkaufsliste): **98,78 €** zuzüglich Versand und Verbrauchsmaterial (Lötzinn, Filament).

---

<a name="aufbau"></a>
## 3. Der Aufbau

<a name="stativ"></a>
### Stativ und Radar

Das Stativ trägt alle beweglichen Teile. Vorne sitzt das Radar, dahinter die Abschussvorrichtung, darunter Arduino und Breadboard. Bevor wir das Stativ konstruieren konnten, haben wir alle Bauteile ausgemessen, weil nicht bei jedem Produkt die Maße angegeben waren.

<p align="center">
  <img src="Skizze%20Servostativ.JPG" width="380" alt="Skizze des Servostativs">
  <img src="Ma%C3%9Fe%20Servo.JPG" width="380" alt="Ausgemessene Servo-Maße">
</p>

Damit die Abschussvorrichtung beim Schwenken nirgends hängen bleibt, haben wir die Servos für das Abschussrohr über höhere Verbindungen voneinander getrennt. Im 3D-Modell haben wir geprüft, ob es Kollisionen gibt: Das Rohr würde erst bei fast 90° Neigung am Ultraschallsensor anstoßen, und dieser Winkel wird nie angefahren. Später haben wir die Wände der Halterungen verstärkt, weil sie uns zu dünn vorkamen. Für den Druck wurde das Stativ in zwei Teile getrennt und anschließend verklebt.

<a name="abschuss"></a>
### Abschussvorrichtung

Die Abschussvorrichtung funktioniert nach dem Prinzip eines [Blasters mit Federdruck](https://www.blasterparts.com/de/blog/grundlagen-blaster-mit-federdruck), das wir an unsere Bedürfnisse angepasst haben.

<p align="center">
  <img src="Abschussrohr%20Design.PNG" width="600" alt="Design des Abschussrohrs">
</p>

Sie besteht aus drei Teilen:

- **Federrohr:** vorne offen, damit Feder und Zugbolzen eingesetzt werden können; hinten mit einer kleinen Öffnung für den Zugbolzen.
- **Kugellauf:** wird über ein Gewinde mit dem Federrohr verschraubt. Die Wand ist verstärkt, und am Anfang verengt sich der Lauf leicht, damit die Kugel nicht ins Federrohr fällt.
- **Zugbolzen:** eine lange Stange mit Einkerbung und einer Platte, die gegen die Feder drückt. Der Haltering am Ende ist ein eigenes Teil und wird nachträglich angeklebt, weil sich der Bolzen sonst nicht einsetzen ließe.

Am Federrohr ist ein Servo befestigt. Er zieht die Stange mit einer Schnur dann hoch, sodass die Einkerbung sich von dem Federrohr "trennt" und nach vorne schnellt.

<p align="center">
  <img src="Skizze%20Abschussvorrichtung.JPG" width="380" alt="Skizze der Abschussvorrichtung">
  <img src="IMG_4245.jpeg" width="380" alt="Die ersten zwei Prototypen">
</p>
<p align="center"><img src="Abschussrohr.%203D-gedruckt.jpg" width="600" alt="Gedrucktes Abschussrohr"></p>

<a name="modelle"></a>
**Unsere 3D-Modelle in Tinkercad (in der Reihenfolge ihrer Entstehung):**

- [Holzblockvernichter 3000 V1](https://www.tinkercad.com/things/gdRvWcBRKTj-holzblockvernichter-3000-v1?sharecode=1ndje9fyzaTf3L40UFoTnsgVxjvQgDXcrG7BvRgeALE) – erstes Gesamtmodell
- [Schussvorrichtung, Einzelteile](https://www.tinkercad.com/things/lJU5ykN7JWS-komplette-schussvorrichtung-einzelteile?sharecode=8-KXtbsZajJZa0pd8wPVAeVksDtYPtpRggcoAMCdiMM) – Federrohr, Lauf, Zugbolzen
- [Schussvorrichtung, Einzelteile V2](https://www.tinkercad.com/things/7bJMg6AKlJ5-komplette-schussvorrichtung-einzelteile-v2?sharecode=MpOyNUUctirrgsswzkKFXRbsvYO6jBU1yc5IfLsziiw) – korrigierte Maße und Gegengewinde
- [Holzblockvernichter 3000 V2](https://www.tinkercad.com/things/77JYpr9RXn0-holzblockvernichter-3000-v2?sharecode=pLMNCd8Z7qFN7SbLJxktLaZaUrzhHBGBZf3H65t3cpM) – Stativ mit getrennten Servos
- [Schussvorrichtung mit Auslöser](https://www.tinkercad.com/things/dnhAradnB83-schussvorrichtung-mit-ausloser?sharecode=jQgXUhdu7qS6J3GWHz9s1UxNumEPLc77WO5I77snCAk) – Servoverbindung und Öse
- [Holzblockvernichter 3000 V3](https://www.tinkercad.com/things/fRu0jczeAMu-holzblockvernichter-3000-v3?sharecode=-FgfVojQsR67tAT_RmSxJ10wjH7hhNGAjjwMXaimdNE) – verstärktes Stativ (Endversion)

<a name="elektronik"></a>
### Elektronik

Der Arduino ist über I²C mit dem Servotreiber verbunden, der Ultraschallsensor hängt direkt an digitalen Pins des Arduino. Weil die Stromversorgung für die Servos sonst nicht ausgereicht hätte, haben wir ein zusätzliches Breadboard zur Stromverteilung eingebaut. Bei der Verkabelung haben wir uns an einem [Fritzing-Schaltplan](https://www.pngegg.com/vi/png-pkema) orientiert.

<p align="center"><img src="Arduino%2C%20Konstruktion.jpg" width="420" alt="Verkabelung von Arduino, Servotreiber, Ultraschallsensor und Servos"></p>

>
> | Kanal am Servotreiber | Servo |
> |---|---|
> | 0 | Radar horizontal schwenken |
> | 3 | Radar vertikal |
> | 4 | Abschussrohr horizontal |
> | 8 | Abschussrohr vertikal |
> | 12 | Auslösemechanismus |
>
> Ultraschallsensor: Trigger an Pin 2, Echo an Pin 3.

---

<a name="code"></a>
## 4. Funktionsweise und Code

<a name="ablauf"></a>
### Programmablauf

1. **Grundstellung:** Beim Start fahren alle Servos in ihre Ausgangsposition.
2. **Abtasten:** Die Radar-Servos fahren den Bereich vor dem Turm in einem Rastermuster ab.
3. **Messen:** An jeder Position misst der Ultraschallsensor den Abstand.
4. **Erkennen:** Ist der gemessene Abstand kleiner als 50 cm, gilt das als Ziel.
5. **Ausrichten:** Die Servos des Abschussrohrs fahren auf die Winkel der Radar-Servos.
6. **Auslösen:** Der Auslöser-Servo zieht an der Schnur und löst den Zugbolzen.
7. **Nachladen:** Die Vorrichtung wird von Hand neu gespannt und geladen, danach beginnt das Abtasten von vorn.

In einer ersten Version ist das Radar nur hin und her geschwenkt. Das ging zu schnell und deckte zu wenig Fläche ab. Deshalb haben wir auf ein Rastermuster umgestellt ([Code V.1](https://www.tinkercad.com/things/6cCxLtADrxH-copy-of-teste-sensor-ultrasonico-com-arduino?sharecode=GStRBQ74BIcbX4-T6Mb-Vi9VKJh6cnIx3r_jOukdXG0) → [Code V.2](https://www.tinkercad.com/things/kfD2lUZCuma-prototyp-v2?sharecode=GflsDG5z5VPuCBLRWIp8QnSqiAQiQjTzSRdLLpiYVRM)).


<a name="kalibrierung"></a>
### Kalibrierung der Servos

Der Servotreiber teilt jede 20-ms-Periode in 4096 Schritte. Die Werte *PWMMin* und *PWMMax* legen fest, wie lang der kürzeste und der längste Puls sind, also die beiden Endstellungen des Servos. Ist ein Wert zu groß oder zu klein, fährt der Servo gegen seinen mechanischen Anschlag. Dabei zieht er viel Strom, wird heiß und kann kaputtgehen. Deshalb haben wir diese Werte für jeden Servo einzeln gemessen. Dafür haben wir zusammen mit Thilo ein kurzes Testprogramm geschrieben:

```cpp
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

int PWMMax = 565;
int PWMMin = 105;

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

void setup() {
  pwm.begin();
  pwm.setPWMFreq(50);          
}

void loop() {
  pwm.setPWM(0, 0, PWMMax);    
  delay(1000);
  pwm.setPWM(0, 0, PWMMin);    
  delay(1000);
}
```

Das Programm lässt den Servo an Kanal 0 jede Sekunde zwischen beiden Endstellungen hin- und herfahren. Für die anderen Servos haben wir den ersten Parameter von `setPWM` auf den jeweiligen Kanal geändert. Dann haben wir die Werte schrittweise verändert: Ab einem bestimmten Wert hat sich der Servo nicht mehr weiterbewegt. Durch Ausprobieren haben wir so für jede Richtung den Grenzwert gefunden.

| Kanal | PWMMin | PWMMax | Differenz |
|---|---|---|---|
| 0 | 95 | 565 | 470 |
| 3 | 100 | 570 | 470 |
| 4 | 95 | 565 | 470 |
| 8 | 95 | 570 | 475 |
| 12 | 105 | 575 | 470 |

Ein Wert von 95 entspricht also einer Pulslänge von etwa 0,46 ms, ein Wert von 565 etwa 2,76 ms. Weil die Differenz bei allen Servos fast gleich ist, mussten wir die Belegung nicht ändern. Die Werte haben wir anschließend in unser Hauptprogramm übernommen. Dabei haben wir außerdem die Radarschwenkung erweitert, die Grundstellung angepasst und den Auslöser überarbeitet.

<a name="hauptprogramm"></a>
### Hauptprogramm

> 📄 [holzblockvernichter.ino](holzblockvernichter.ino) enthält:
>
> - die Abstandsmessung mit dem Ultraschallsensor
> - das Rastermuster der Radar-Servos: 13 Schritte über etwa 180° in 8 Neigungsstufen
> - die Grenzwerte PWMMin und PWMMax für jeden Servo einzeln, damit kein Servo gegen seinen Anschlag fährt
> - die Zielerkennung (Abstand < 50 cm) und die Übergabe der Stellung an das Abschussrohr, umgerechnet auf die etwas anders kalibrierten Servos des Rohrs
> - das Auslösen

**Offener Punkt:** Das Abschussrohr sitzt nicht an genau derselben Stelle wie der Ultraschallsensor. Das Programm rechnet zwar die Stellung der Radar-Servos auf die Servos des Rohrs um, den räumlichen Abstand zwischen Sensor und Rohr berücksichtigt es aber noch nicht. Das Rohr zielt deshalb leicht neben das Ziel. Die jetzige Abgabe bezieht sich auf den Code; den Versatz gleichen wir aus, wenn der Turm nach den Weihnachtsferien vollständig aufgebaut und kalibriert ist.

---

<a name="verlauf"></a>
## 5. Projektverlauf

| Zeitraum | Phase | Wichtigste Schritte |
|---|---|---|
| 18.08.–01.09. | Idee und Planung | Skizzen von Radar und Abschussvorrichtung, Einkaufsliste, Zielgröße ca. 20 cm, GitHub-Repository |
| 07.09.–08.09. | Organisation | Einverständniserklärung, Bauteile ausgemessen, erstes 3D-Modell und erster Code |
| 14.09.–29.09. | 3D-Modellierung | Abschussrohr in drei Teilen, Prototypen gedruckt, Maße korrigiert, Gewinde, Stativ V2 und V3 |
| 05.10.–26.10. | Schaltung und Code (Simulation) | Schaltung in Tinkercad, externe Stromversorgung, Zielausrichtung, Rastermuster |
| 27.10.–03.11. | Echte Hardware | Servotreiber eingebaut, Code in die Arduino IDE übertragen, erste Druckteile |
| 09.11.–24.11. | Kalibrierung | Bibliotheken ergänzt, PWM-Werte aller Servos gemessen, Montage geplant |
| 30.11. | Zusammenbau | Druckteile erhalten, Stativ verklebt |
| 07.12.–08.12. | Finalisierung | Projektseite und zusammenbauen der ganzen Teile |

Alle Details stehen in unserem [Arbeitstagebuch](README.md).

---

<a name="probleme"></a>
## 6. Probleme und Lösungen

| Problem | Ursache | Lösung |
|---|---|---|
| Die Prototypen des Abschussrohrs hatten falsche Maße | Wir hatten den falschen Prototyp als Maßstab genommen | Wandstärke im Modell um 25 % verringert |
| Das Gegengewinde passte zunächst nicht | Die vorhandene Bohrung im Gewinde war vergessen worden | Modell korrigiert |
| Die Abschussvorrichtung hätte beim Schwenken hängen bleiben können | Servos zu dicht beieinander | Höhere Verbindungen; Kollision erst bei fast 90°, der nie angefahren wird |
| Halterungen am Stativ zu dünn | – | Wände verstärkt (Stativ V3) |
| Der Auslöser reagierte nicht | Fehler im Code | Code überarbeitet |
| Der Arduino hätte überlastet werden können | Servos brauchen mehr Strom, als das Board liefern kann | Externe Stromversorgung und zusätzliches Breadboard |
| Das Radar scannte zu schnell und deckte zu wenig ab | Einfaches Hin- und Herschwenken | Rastermuster |
| Der Servotreiber war nicht auffindbar | Lieferung | Abgewartet, am 02.11. eingebaut |
| Zwei Fehlermeldungen beim Kompilieren | Zwei Bibliotheken waren nicht installiert | Bibliotheken installiert |
| Servos können gegen ihren Anschlag fahren | Jeder Servo hat etwas andere Endwerte | PWMMin und PWMMax für jeden Servo gemessen und im Programm für jeden Kanal einzeln hinterlegt |
| Servokabel im 3D-Modell nicht eingeplant | – | Die Kabelführung der Servos genutzt; der Servo liegt dadurch leicht erhöht |
| Ein Druckteil fehlte, die Verbindung von Grundplatte und Stativ war nicht optimal | Fehler beim Druck | Vorerst mit Tesafilm zusammengeklebt; nach den Weihnachtsferien wollen wir einige Teile neu konstruieren und drucken |
| Abschussrohr und Sensor sitzen an verschiedenen Stellen | Bauweise | Noch offen; wird nach dem vollständigen Aufbau ausgeglichen |

---

<a name="sicherheit"></a>
## 7. Sicherheit

Der Turm löst automatisch aus, sobald sich *irgendetwas* näher als 50 cm vor dem Sensor befindet. Der Ultraschallsensor kann einen Holzblock nicht von einer Hand oder einem Gesicht unterscheiden. Für Projekt und Vorführung liegt eine Einverständniserklärung vor.

Deshalb gilt bei Tests und Vorführung:

- Der Testbereich ist abgegrenzt. Solange der Turm eingeschaltet ist, hält sich niemand im Erfassungsbereich auf.
- Hinter dem Ziel steht ein Kugelfang bzw. hängt eine Plane, weil unsere Stahlkugeln von harten Flächen stark abprallen.

---

<a name="ergebnis"></a>
## 8. Ergebnis

Zur Teilabgabe ist der Turm noch nicht vollständig aufgebaut. Fertig sind:

- das Hauptprogramm mit Rastersuche, Zielerkennung, Ausrichtung des Rohrs und Auslösen
- die 3D-Modelle und die gedruckten Teile
- die Kalibrierung aller fünf Servos

Noch offen sind der vollständige Zusammenbau (die Verbindung zwischen Grundplatte und Stativ ist bisher nur provisorisch), der Test des Programms am fertigen Turm und der Ausgleich des Versatzes zwischen Sensor und Rohr. Daran arbeiten wir nach den Weihnachtsferien weiter.

---

<a name="fazit"></a>
## 9. Fazit und Ausblick

Wir haben uns doch ein ziemlich schweres Projekt herausgesucht, wie sich jetzt am Ende herausstellt. Der Code und die 3D-Modellierung haben gut funktioniert, und jetzt am Ende fehlt einfach noch etwas Zeit. Da wir jetzt schon eine Teilabgabe machen müssen und nach den Ferien nicht mehr unter Zeitdruck sind, können wir uns nach den Ferien noch einmal mit der Modellierung der Teile befassen und alles optimieren und für den späteren Zusammenbau einfacher machen, da wir jetzt ungefähr wissen, was beim Zusammenbau nicht geklappt hat.

Im Großen und Ganzen sind wir aber dennoch zufrieden mit unserer Projektwahl, da es nicht nur ein „1 Servo drehen und Schluss“-Projekt ist, sondern unsere Köpfe auch herausgefordert werden.

---

<a name="quellen"></a>
## 10. Quellen und Hilfsmittel

**Quellen**

- Blasterparts: [Grundlagen – Blaster mit Federdruck](https://www.blasterparts.com/de/blog/grundlagen-blaster-mit-federdruck) (Vorlage für die Abschussvorrichtung)
- [Fritzing-Schaltplan Arduino mit Servotreiber](https://www.pngegg.com/vi/png-pkema) (Orientierung für die Verkabelung)
- Adafruit: [PWM Servo Driver Library](https://github.com/adafruit/Adafruit-PWM-Servo-Driver-Library)
- [Tinkercad](https://www.tinkercad.com) (3D-Modellierung und Schaltungssimulation)

**Hilfsmittel und Unterstützung**

- Gemini (Google, KI): Hinweis auf eine externe Stromversorgung (06.10.), Fehlersuche bei fehlenden Bibliotheken (09.11.)
- Claude (Anthropic, KI): Fehlersuche und Überarbeitung des Hauptprogramms
- Thilo (Mitschüler): Hilfe beim Testprogramm für die Servos (10.11.)
- Herr Buhl: Betreuung des Projekts

---

<a name="erklaerung"></a>
## 11. Eigenständigkeitserklärung

Hiermit erklären wir, dass wir die vorliegende Arbeit selbstständig angefertigt und keine anderen als die angegebenen Quellen und Hilfsmittel benutzt haben, einschließlich der in Abschnitt 10 genannten KI-Werkzeuge. Alle wörtlich oder sinngemäß übernommenen Stellen sind als solche kenntlich gemacht.

Ahrensburg, 08.12.2026

Leo Hennenberger · Lenny Goedeke

---

<p align="center">📓 <a href="README.md">Zum Arbeitstagebuch</a></p>
