# Holzblockvernichter 3000 – Projektseite

**Ein selbst konstruierter Turm, der Ziele per Ultraschall erkennt, anvisiert und mit einer federbetriebenen Abschussvorrichtung auslöst**

von Leo ✏️ *Nachname* und ✏️ *Name Partner/in*  
Stormarnschule Ahrensburg · Profilseminar ✏️ *Fach* · Klasse ✏️ · Schuljahr 2026/27  
Betreuung: Herr Buhl

📓 [Arbeitstagebuch](README.md) · 🛒 [Einkaufsliste](https://github.com/leolenny-187/Einkaufsliste) · 🧊 [3D-Modelle in Tinkercad](#modelle)

> ✏️ **Hinweis zum Entwurf:** Alle Stellen mit ✏️ müssen noch von euch ausgefüllt oder geprüft werden. Löscht diese Hinweise vor der Abgabe (im Editor nach „✏️“ suchen).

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

> ✏️ **Motivation:** Warum habt ihr euch für genau dieses Projekt entschieden? 2–4 Sätze in euren eigenen Worten (das Vorwort im Tagebuch ist dafür zu ironisch).

---

<a name="technik"></a>
## 2. Die Technik

<a name="arduino"></a>
### Arduino

Der Arduino Uno ist ein Mikrocontroller-Board, das Sensoren auslesen und Motoren ansteuern kann. Programmiert wird er in der Arduino IDE in einer an C++ angelehnten Sprache. Jedes Programm (Sketch) besteht aus der Funktion `setup()`, die beim Start einmal ausgeführt wird, und der Funktion `loop()`, die danach endlos wiederholt wird. In unserem Projekt liest der Arduino den Ultraschallsensor aus, berechnet daraus die Zielposition und gibt die Stellbefehle an den Servotreiber weiter.

<a name="ultraschall"></a>
### Ultraschallsensor

> ✏️ Genaue Typbezeichnung prüfen (auf dem Foto sieht der Sensor aus wie ein HC-SR04).

Der Ultraschallsensor sendet einen kurzen, für Menschen unhörbaren Schallimpuls aus und misst, wie lange es dauert, bis das Echo zurückkommt. Weil der Schall den Weg hin und zurück zurücklegt, gilt:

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
| Netzteil (USB-C, 15 W) | 1 | Stromversorgung ✏️ *prüfen, ob ihr das am Ende nutzt* |
| Feder (M140) | 1 | Antrieb des Zugbolzens |
| Airsoft-Kugeln | 1 Packung | Munition ✏️ *siehe Sicherheit* |
| 3D-Druckteile (Stativ, Federrohr, Lauf, Zugbolzen) | – | eigene Konstruktion |

Gesamtkosten laut [Einkaufsliste](https://github.com/leolenny-187/Einkaufsliste): **98,78 €** zuzüglich Versand und Verbrauchsmaterial (Lötzinn, Filament).

---

<a name="aufbau"></a>
## 3. Der Aufbau

<a name="stativ"></a>
### Stativ und Radar

Das Stativ trägt alle beweglichen Teile. Vorne sitzt das Radar, dahinter die Abschussvorrichtung, darunter Arduino und Breadboard. ✏️ *Prüfen, ob das am Ende so umgesetzt ist.* Bevor wir das Stativ konstruieren konnten, haben wir alle Bauteile ausgemessen, weil nicht bei jedem Produkt die Maße angegeben waren.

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
- **Zugbolzen:** eine lange Stange mit einer Platte, die gegen die Feder drückt. Der Haltering am Ende ist ein eigenes Teil und wird nachträglich angeklebt, weil sich der Bolzen sonst nicht einsetzen ließe.

Am Federrohr ist ein Servo befestigt. Er zieht an einem Band, das durch eine Öse läuft, und löst so den gespannten Zugbolzen aus.

> ✏️ Kurz ergänzen: Wie wird der Bolzen im gespannten Zustand gehalten (Einkerbung am Zugstab?) und wie wird nachgeladen?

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

> ✏️ Belegung ergänzen:
>
> | Kanal am Servotreiber | Servo |
> |---|---|
> | 0 | ✏️ (z. B. Radar horizontal) |
> | 3 | ✏️ |
> | 4 | ✏️ |
> | 8 | ✏️ |
> | 12 | ✏️ |
>
> Ultraschallsensor: Trigger an Pin ✏️, Echo an Pin ✏️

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
6. **Auslösen:** Der Auslöser-Servo zieht am Band und löst den Zugbolzen.
7. **Nachladen:** Die Vorrichtung wird von Hand neu gespannt und geladen, danach beginnt das Abtasten von vorn.

In einer ersten Version ist das Radar nur hin und her geschwenkt. Das ging zu schnell und deckte zu wenig Fläche ab. Deshalb haben wir auf ein Rastermuster umgestellt ([Code V.1](https://www.tinkercad.com/things/6cCxLtADrxH-copy-of-teste-sensor-ultrasonico-com-arduino?sharecode=GStRBQ74BIcbX4-T6Mb-Vi9VKJh6cnIx3r_jOukdXG0) → [Code V.2](https://www.tinkercad.com/things/kfD2lUZCuma-prototyp-v2?sharecode=GflsDG5z5VPuCBLRWIp8QnSqiAQiQjTzSRdLLpiYVRM)).

> ✏️ Prüfen, ob die Schritte so stimmen, und kurz beschreiben, wie das Rastermuster genau aussieht.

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
  pwm.setPWMFreq(50);          // 50 Hz = alle 20 ms ein Puls
}

void loop() {
  pwm.setPWM(0, 0, PWMMax);    // Kanal 0: Puls von Schritt 0 bis PWMMax
  delay(1000);
  pwm.setPWM(0, 0, PWMMin);    // zurück in die andere Endstellung
  delay(1000);
}
```

Das Programm lässt den Servo an Kanal 0 jede Sekunde zwischen beiden Endstellungen hin- und herfahren. Für die anderen Servos haben wir den ersten Parameter von `setPWM` auf den jeweiligen Kanal geändert. ✏️ *Ergänzen: Woran habt ihr erkannt, dass ein Wert passt?*

| Kanal | PWMMin | PWMMax | Differenz |
|---|---|---|---|
| 0 | 95 | 565 | 470 |
| 3 | 95 | 570 | 475 |
| 4 | 95 | 565 | 470 |
| 8 | 100 | 570 | 470 |
| 12 | 105 | 575 | 470 |

Ein Wert von 95 entspricht also einer Pulslänge von etwa 0,46 ms, ein Wert von 565 etwa 2,76 ms. Weil die Differenz bei allen Servos fast gleich ist, mussten wir die Belegung nicht ändern. Die Werte haben wir anschließend in unser Hauptprogramm übernommen. Dabei haben wir außerdem die Radarschwenkung erweitert, die Grundstellung angepasst und den Auslöser überarbeitet.

<a name="hauptprogramm"></a>
### Hauptprogramm

> ✏️ **Wichtig:** Ladet euren finalen Sketch als Datei in dieses Repository hoch (z. B. `holzblockvernichter.ino`) und verlinkt ihn hier. Erklärt dann wie oben 2–4 zentrale Stellen mit kurzen Code-Ausschnitten:
>
> - Abstandsmessung mit dem Ultraschallsensor
> - das Rastermuster der Radar-Servos
> - die Zielerkennung (Abstand < 50 cm) und die Übergabe der Winkel an das Abschussrohr
> - das Auslösen

**Offener Punkt:** Das Abschussrohr sitzt nicht an genau derselben Stelle wie der Ultraschallsensor. Fährt es auf dieselben Winkel wie das Radar, zielt es deshalb leicht neben das Ziel. Diese Abstimmung zwischen Zielerkennung und Abschuss steht noch aus. ✏️ *Aktualisieren, falls ihr das inzwischen gelöst habt.*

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
| 07.12. | Vorführung | ✏️ |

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
| Servos können gegen ihren Anschlag fahren | Jeder Servo hat etwas andere Endwerte | PWMMin und PWMMax für jeden Servo gemessen |
| Servokabel im 3D-Modell nicht eingeplant | – | Die Kabelführung der Servos genutzt; der Servo liegt dadurch leicht erhöht |
| Ein Druckteil fehlte, die Verbindung von Grundplatte und Stativ war nicht optimal | Fehler beim Druck | Stativ verklebt; ✏️ *fehlendes Teil?* |
| Abschussrohr und Sensor sitzen an verschiedenen Stellen | Bauweise | ✏️ *offen bzw. eure Lösung* |

---

<a name="sicherheit"></a>
## 7. Sicherheit

Der Turm löst automatisch aus, sobald sich *irgendetwas* näher als 50 cm vor dem Sensor befindet. Der Ultraschallsensor kann einen Holzblock nicht von einer Hand oder einem Gesicht unterscheiden. Für Projekt und Vorführung liegt eine Einverständniserklärung vor.

> ✏️ Tragt hier ein, welche Maßnahmen ihr **tatsächlich** umsetzt, und sprecht sie mit Herrn Buhl ab. Zum Beispiel:
>
> - Schutzbrille für alle Anwesenden bei Tests und Vorführung
> - Kugeln: Laut Einkaufsliste nutzt ihr Stahlkugeln. Die prallen von harten Flächen stark ab. Für die Vorführung sind Kunststoff-BBs deutlich sicherer.
> - Testbereich abgrenzen, Ziel vor einem Kugelfang (z. B. Karton mit Stoff) aufstellen, niemand im Erfassungsbereich
> - Auslöser-Servo nur bei aktiver Freigabe ansteuern (z. B. Schalter), sonst Strom trennen

---

<a name="ergebnis"></a>
## 8. Ergebnis

> ✏️ Was hat bei der Vorführung am 07.12.2026 funktioniert und was nicht?
>
> - Erkennt das Radar die Holzblöcke zuverlässig? Bis zu welchem Abstand?
> - Richtet sich das Rohr richtig aus? Wie viele Treffer bei wie vielen Versuchen?
> - Foto des fertigen Turms und, wenn möglich, ein kurzes Video (Videodatei einfach per Drag-and-drop in den GitHub-Editor ziehen)

---

<a name="fazit"></a>
## 9. Fazit und Ausblick

> ✏️ Dieser Teil muss komplett von euch kommen, denn er ist eure eigene Bewertung. Mögliche Leitfragen:
>
> - Habt ihr eure Ziele aus der Einleitung erreicht? Welche ganz, welche teilweise?
> - Was war schwieriger als gedacht (z. B. Maße der Prototypen, Lieferzeiten, Stromversorgung)?
> - Was würdet ihr beim nächsten Mal anders machen (z. B. Kabel gleich im 3D-Modell einplanen)?
> - Was habt ihr gelernt (3D-Modellierung, I²C, PWM, Teamarbeit, GitHub)?
> - Was würdet ihr als Nächstes verbessern (z. B. den Versatz zwischen Sensor und Rohr ausgleichen)?

---

<a name="quellen"></a>
## 10. Quellen und Hilfsmittel

**Quellen**

- Blasterparts: [Grundlagen – Blaster mit Federdruck](https://www.blasterparts.com/de/blog/grundlagen-blaster-mit-federdruck) (Vorlage für die Abschussvorrichtung)
- [Fritzing-Schaltplan Arduino mit Servotreiber](https://www.pngegg.com/vi/png-pkema) (Orientierung für die Verkabelung)
- Adafruit: [PWM Servo Driver Library](https://github.com/adafruit/Adafruit-PWM-Servo-Driver-Library)
- [Tinkercad](https://www.tinkercad.com) (3D-Modellierung und Schaltungssimulation)
- ✏️ weitere Quellen (Datenblätter, Tutorials, Videos …)

**Hilfsmittel und Unterstützung**

- Gemini (Google, KI): Hinweis auf eine externe Stromversorgung (06.10.), Fehlersuche bei fehlenden Bibliotheken (09.11.)
- Claude (Anthropic, KI): Gliederung und Textentwurf dieser Projektseite ✏️ *anpassen, je nachdem, wie viel ihr übernehmt*
- Thilo (Mitschüler): Hilfe beim Testprogramm für die Servos (10.11.)
- Herr Buhl: Betreuung des Projekts

---

<a name="erklaerung"></a>
## 11. Eigenständigkeitserklärung

Hiermit erklären wir, dass wir die vorliegende Arbeit selbstständig angefertigt und keine anderen als die angegebenen Quellen und Hilfsmittel benutzt haben, einschließlich der in Abschnitt 10 genannten KI-Werkzeuge. Alle wörtlich oder sinngemäß übernommenen Stellen sind als solche kenntlich gemacht.

Ahrensburg, ✏️ *Datum*

Leo ✏️ *Nachname* · ✏️ *Name Partner/in*

---

<p align="center">📓 <a href="README.md">Zum Arbeitstagebuch</a></p>
