# DC-Buzz

<img height="200" src="res/dcbuzz-img-v1.jpg"> <img height="200" src="res/dcbuzz-sch-v1.png">

DC-Buzz ist ein kleines Vorschaltgerät das vor einen mit Gleichspannung (DC) betriebenen elektrischen Türöffner geschaltet wird.
Es bringt den Öfnner auch bei DC Betrieb durch Erzeugen einer modulierten Rechteckspannung (PWM) zum Summen und erzeugt so das vom Wechselspannungsbetrieb (AC) übliche akustische Signal beim Öffnen. Darüber hinaus hat DC-Buzz aber einige weitere Vorteile, wie die Unterstützung der Daueröffnnung / Tagesbetrieb und Schutz des Öffners vor Überhitzung.
Einige Parameter sind über eine Taste konfigurierbar.

# Vorteile
- Akustische Rückmeldung (Summen) bei DC-Betrieb mit einstellbarer Lautstärke/Frequenz
- Schutz vor Überlast durch Trennen des Öffners bei zu langer Aktivierung
- Unterstützt Dauerbetrieb ohne Summen und mit reduziertem Stromverbrauch für weniger Hitzeentwicklung
- Erhöht Vorlastfähigkeit durch Pulsieren der Spannung
- Funktioniert auch mit Öffnern mit integrierten Schutzdioden

# Arbeitsweise
DC-Buzz moduliert die bei einer Öffnung eingehende DC Spannung in 3 Phasen:

## 1. Phase: Initiale Aktivierung
Aktivierung mit voller Eingangsspannung für 100ms

## 2. Phase: Summen 
Summen mit modulierter Eingangsspannung. Dabei ist die Summfrequenz von 40-200 Hz und die Dauer von 1-30 Sekunden einstellbar. Das PWM Tastverhältnis und damit die Stärke des Summens kann von 100% (kein Summen) bis 50% eingestellt werden.

## 3. Phase: Halten
In der letzten Phase wird der Öffner entweder weiterhin ohne zu Summen gehalten (Dauerbetrieb), oder getrennt, um eine Überhitzung zu vermeiden.
Im Dauerbetrieb kann der Stromverbrauch und damit die Hitzeentwicklung durch PWM reduziert werden.

# Konfiguration

Zur Konfiguration muss daíe Schaltug dauerhaft mit Spannung betrieben werden (öffner kann, muss aber nicht, getrennt werden). 
Durch Drücken der Taste für je länger als 1s springt man durch insgesamt vier Konfigurationsoptionen. Beim fünften mal drücken für 1s wechselt das Gerät wieder in den Normalbetrieb und speichert die Konfiguration dauerhaft ab. Wird die Spannung getrennt bevor wieder in den Normalbetrieb gewechselt wurde, wird die vorgenommene Konfiguration verworfen.

In den Konfigurationsmenüs kann durch kurzes Drücken der Taste (wird durch Aufblinken der LED und ggf. ein Piepsen am Öffner bestätigt) durch die einzelen Konfigurationswerte geschaltet werden. Erreicht man den ersten Konfigurationswert, blinkt die LED 3 mal zur Bestätigung auf.

## 1. Menü: Summen PWM Tastverhältnis
Das Tastverhältnis und damit die Stärke des Summens kann in folgenden Schritten eingestellt werden:

| Verhältnis | Hinweis                |
| ---------- | ---------------------- |
| 100%       | kein Summen, 1. Option |
| 98%        | leises summen          |
| 96%        |                        |
| 94%        |                        |
| 92%        |                        |
| 90%        | (Auslieferzustand)     |
| 85%        | kräftiges Summen       |
| 80%        |                        |
| 75%        |                        |
| 70%        |                        |
| 65%        |                        |
| 60%        |                        |
| 55%        |                        |
| 50%        | weiches "Flattern"     |

Wie der Summer reagiert und weler Wert optimal klingt hängt von Gerät und Betriebsspannung ab.

## 2. Menü: Summen PWM Frequenz
Mit der Frequenz kann der Summton eingestellt werden. Tüpisch von AC bekannt sind 100Hz. Der Wert ist von 40Hz bis 200Hz in 20Hz Schritten einstellbar.

| Frequenz | Hinweis            |
| -------- | ------------------ |
| 40 Hz    | 1. Option          |
| 60 Hz    |                    |
| 80 Hz    |                    |
| 100 Hz   | (Auslieferzustand) |
| 120 Hz   |                    |
| 140 Hz   |                    |
| 160 Hz   |                    |
| 180 Hz   |                    |
| 200 Hz   |                    |

## 3. Menü: Summ-Dauer
Die Dauer des Summens kann von 1-30s eingestellt werden. Bis 10s erfolgt die Einstellung in 1s Schritten, danach in 5s Schritten

| Dauer | Hinweis            |
| ----- | ------------------ |
| 1 s   | 1. Option          |
| 2 s   |                    |
| 3 s   |                    |
| 4 s   |                    |
| 5 s   |                    |
| 6 s   |                    |
| 7 s   |                    |
| 8 s   |                    |
| 9 s   |                    |
| 10 s  | (Auslieferzustand) |
| 15 s  |                    |
| 20 s  |                    |
| 25 s  |                    |
| 30 s  |                    |

## 4. Menü: Taktverhältnis Haltephase
Hier kann das Taktverhältnis und damit der Strom in der Haltephase eingestellt werden. Die Einstellung erfolgt in 20% Schritten.

| Verhältnis | Hinweis                                   |
| ---------- | ----------------------------------------- |
| 100%       | Dauerbetrieb, Auslieferzustand, 1. Option |
| 80%        | Dauerbetrieb, 80%  (!)                    |
| 60%        | Dauerbetrieb, 60%  (!)                    |
| 40%        | Dauerbetrieb, 40%  (!)                    |
| 20%        | Dauerbetrieb, 20%  (!)                    |
| 0%         | Abschaltung, Überlast-Schutz              |

Achtung! Der Dauerbetrieb mit reduziertem Strom (80%-20%) darf nur bei Öffnern mit maximal ~200mA Stromaufnahme verwendet werden. Andernfalls kann die Zener-Diode in der Schaltung überhitzen und die Schaltung zerstören.