# 📡 AI-Morse-Trainer (ESP8266 / Wemos D1 Mini)

Ein kompakter, KI-gestützter Morse-Trainer auf Basis des **Wemos D1 Mini**. Das Gerät kombiniert klassisches Morse-Training mit dynamischen, KI-generierten Übungen und direktem Feedback auf einem OLED-Display – unterstützt durch akustische (Piezo-Buzzer) und visuelle (WS2812B LEDs) Signale.

---

## 📖 Projektübersicht

Das Erlernen des Morsecodes (CW) scheitert oft an eintönigen Übungstexten. Dieses Projekt löst das Problem, indem es die lokale Echtzeit-Auswertung eines Mikrocontrollers mit der Flexibilität eines Sprachmodells (LLM) verbindet:

* **Echtzeit-Dekodierung:** Der ESP8266 misst Tastendrücke millisekundengenau, erkennt Punkte (*Dits*) und Striche (*Dahs*) und übersetzt sie live auf das Display.
* **KI-Lehrer:** Über WLAN holt sich das Gerät passende Übungsaufgaben, Eselsbrücken und individuelles Feedback zu Timing-Fehlern.
* **Flexibles Backend:** Startet sofort mit kostenlosen Cloud-APIs (z. B. Groq / Gemini) und lässt sich per Software-Schalter nahtlos auf einen lokalen KI-Server (z. B. Ollama auf OpenMediaVault) umstellen.

---

## ✨ Feature-Liste

### Lern- & Trainingsmodi
* **Modus 1: Alphabet-Trainer (Interaktiv)**
  * Schrittweises Erlernen der Zeichen (angelehnt an die Koch-Methode).
  * KI generiert Merkhilfen und Eselsbrücken zu schwierigen Buchstaben.
  * Optisches und akustisches Vorspielen des Rhythmus über LEDs und Buzzer vor der eigenen Eingabe.
* **Modus 2: Text-zu-Morse (Praxis)**
  * KI erstellt dynamische Wörter, Rufzeichen oder kurze Sätze passend zum aktuellen Lernfortschritt.
  * Live-Anzeige der erkannten Morsezeichen und des dekodierten Klartexts auf dem OLED.
  * Auswertung am Ende der Übung mit KI-generiertem Coaching-Tipp.

### Hardware- & System-Features
* **Menüführung:** Intuitive Bedienung und Geschwindigkeitswahl (WPM – *Words Per Minute*) über einen Drehgeber (Rotary Encoder).
* **Multi-Sensorisches Feedback & Lautlos-Modus:**
  * *Akustisch:* Passiver Piezo-Buzzer erzeugt einen sauberen Mithörton (*Sidetone*, z. B. 600–800 Hz).
  * *Visuell / Silent-Mode:* Per Menü lässt sich der Ton deaktivieren. Die **WS2812B-LED-Leiste** übernimmt dann komplett das Echtzeit-Feedback (kurzes Aufblitzen = Punkt, langes Leuchten = Strich, Grün/Rot = Ergebnis).
* **Erweiterbare LED-Architektur:** Standardmäßig ausgelegt für eine 8-LED-Leiste, softwareseitig vorbereitet für einen nachgeschalteten WS2812B-LED-Ring (Daisy-Chaining ohne zusätzlichen Pin).
* **Dual-API-Support:** Umschaltbar zwischen Cloud-LLM (HTTPS) und lokalem Heimserver (HTTP).

### Optionale Erweiterungen (Hardware)
* **Externe Morsetaste:** Durch Parallelschalten einer 3,5-mm-Klinkenbuchse zum internen Morse-Taster lässt sich bei Bedarf eine externe Handtaste (*Straight Key*) anschließen.
* **Kopfhöreranschluss:** Eine 3,5-mm-Schaltbuchse in der Buzzer-Leitung ermöglicht das Üben mit Kopfhörern.

---

## 🛒 Stückliste (BOM – Bill of Materials)

| Anz. | Komponente | Spezifikation / Hinweis |
| :--- | :--- | :--- |
| 1x | **Mikrocontroller** | Wemos D1 Mini (ESP8266) |
| 1x | **Display** | 0,96" oder 1,3" OLED (I2C, 128x64 Pixel, SSD1306 / SH1106) |
| 1x | **LED-Leiste** | WS2812B Stick mit 8 LEDs (5V) – optional erweiterbar um LED-Ring |
| 1x | **Drehgeber** | Rotary Encoder Modul (KY-040 inkl. Taster) für Menü & WPM |
| 1x | **Morse-Taster** | Leiser Taster mit kurzer Hysterese (z. B. SMD Soft-Touch unter Hebel oder linearer Switch) |
| 1x | **Signalgeber** | Passiver Piezo-Buzzer (3.3V / 5V geeignet) |
| 1x | **Widerstand** | 330 Ω – 470 Ω (Datenleitung WS2812B) & optional 100 Ω (Buzzer) |
| 1x | **Kondensator** | 100 µF – 470 µF Elko (zur Spannungsstabilisierung der WS2812B) |
| div. | **Kleinmaterial** | Lochrasterplatine, Jumper-Kabel, USB-Netzteil (5V / min. 1A) |

---

## 🔌 Pinning-Liste (Wemos D1 Mini)

> **Wichtiger Hinweis zum ESP8266 Boot-Verhalten:** Die Pins `D3`, `D4` und `D8` beeinflussen den Boot-Modus. Beim Einschalten darf die Morse-Taste (`D3`) **nicht** gedrückt gehalten werden.

| Wemos Pin | GPIO | Komponente | Pin am Bauteil | Funktion / Bemerkung |
| :--- | :--- | :--- | :--- | :--- |
| **5V** | - | WS2812B | VCC / 5V | Direkte Versorgung (nicht über 3.3V betreiben!) |
| **3V3** | - | OLED & KY-040 | VCC / + | 3.3V Logik- und Versorgungsspannung |
| **G (GND)** | - | Alle Komponenten | GND / - | Gemeinsame Masse |
| **D1** | GPIO 5 | OLED Display | SCL | I2C Clock |
| **D2** | GPIO 4 | OLED Display | SDA | I2C Data |
| **D3** | GPIO 0 | Morse-Taster | Signal | Schaltet gegen GND (`INPUT_PULLUP` aktiv) |
| **D4** | GPIO 2 | WS2812B | DIN | Datenleitung (über 330 Ω Widerstand anschließen) |
| **D5** | GPIO 14 | Rotary Encoder | CLK (A) | Drehimpuls A |
| **D6** | GPIO 12 | Rotary Encoder | DT (B) | Drehimpuls B |
| **D7** | GPIO 13 | Rotary Encoder | SW | Menü-Bestätigung (schaltet gegen GND) |
| **D8** | GPIO 15 | Passiver Buzzer | + (Signal) | Tonausgabe via `tone()` (per Menü stummschaltbar) |

---

## 🛠️ Aufbau- & Schaltungshinweise

1. **Stromversorgung & Helligkeit der LEDs:** Betreibe die WS2812B-LEDs zwingend am **5V-Pin** des Wemos D1 Mini und begrenze die Helligkeit per Software (z. B. auf 25–30 %). So bleibt der Stromverbrauch unter 300 mA und der ESP8266 startet bei WLAN-Spitzen nicht neu.
2. **Schutzbeschaltung:** Ein `330 Ω` Widerstand zwischen `D4` und dem `DIN`-Pin der ersten LED schützt vor Spannungsspitzen. Ein Elko (`100 µF`) zwischen `5V` und `GND` nahe der LEDs fängt Lastwechsel ab.
3. **Passiver vs. Aktiver Buzzer:** Verwende einen **passiven** Buzzer. Nur damit lässt sich die Tonhöhe (Frequenz in Hz) per Software anpassen, was einen angenehmen, weichen Mithörton ergibt.
# 📡 AI-Morse-Trainer (ESP8266 / Wemos D1 Mini)

Ein kompakter, KI-gestützter Morse-Trainer auf Basis des **Wemos D1 Mini**. Das Gerät kombiniert klassisches Morse-Training mit dynamischen, KI-generierten Übungen und direktem Feedback auf einem OLED-Display – unterstützt durch akustische (Piezo-Buzzer) und visuelle (WS2812B LEDs) Signale.

---

## 📖 Projektübersicht

Das Erlernen des Morsecodes (CW) scheitert oft an eintönigen Übungstexten. Dieses Projekt löst das Problem, indem es die lokale Echtzeit-Auswertung eines Mikrocontrollers mit der Flexibilität eines Sprachmodells (LLM) verbindet:

* **Echtzeit-Dekodierung:** Der ESP8266 misst Tastendrücke millisekundengenau, erkennt Punkte (*Dits*) und Striche (*Dahs*) und übersetzt sie live auf das Display.
* **KI-Lehrer:** Über WLAN holt sich das Gerät passende Übungsaufgaben, Eselsbrücken und individuelles Feedback zu Timing-Fehlern.
* **Flexibles Backend:** Startet sofort mit kostenlosen Cloud-APIs (z. B. Groq / Gemini) und lässt sich per Software-Schalter nahtlos auf einen lokalen KI-Server (z. B. Ollama auf OpenMediaVault) umstellen.

---

## ✨ Feature-Liste

### Lern- & Trainingsmodi
* **Modus 1: Alphabet-Trainer (Interaktiv)**
  * Schrittweises Erlernen der Zeichen (angelehnt an die Koch-Methode).
  * KI generiert Merkhilfen und Eselsbrücken zu schwierigen Buchstaben.
  * Optisches und akustisches Vorspielen des Rhythmus über LEDs und Buzzer vor der eigenen Eingabe.
* **Modus 2: Text-zu-Morse (Praxis)**
  * KI erstellt dynamische Wörter, Rufzeichen oder kurze Sätze passend zum aktuellen Lernfortschritt.
  * Live-Anzeige der erkannten Morsezeichen und des dekodierten Klartexts auf dem OLED.
  * Auswertung am Ende der Übung mit KI-generiertem Coaching-Tipp.

### Hardware- & System-Features
* **Menüführung:** Intuitive Bedienung und Geschwindigkeitswahl (WPM – *Words Per Minute*) über einen Drehgeber (Rotary Encoder).
* **Multi-Sensorisches Feedback:**
  * *Visuell:* WS2812B RGB-LEDs signalisieren Takt, Status (Bereit/Fehler/Erfolg) und senden optische Lichtsignale.
  * *Akustisch:* Passiver Piezo-Buzzer erzeugt einen sauberen Mithörton (*Sidetone*, z. B. 600–800 Hz).
* **Dual-API-Support:** Umschaltbar zwischen Cloud-LLM (HTTPS) und lokalem Heimserver (HTTP).

---

## 🛒 Stückliste (BOM – Bill of Materials)

| Anz. | Komponente | Spezifikation / Hinweis |
| :--- | :--- | :--- |
| 1x | **Mikrocontroller** | Wemos D1 Mini (ESP8266) |
| 1x | **Display** | 0,96" oder 1,3" OLED (I2C, 128x64 Pixel, SSD1306 / SH1106) |
| 1x | **LED-Streifen / Ring** | WS2812B (z. B. 3 bis 8 LEDs, 5V) |
| 1x | **Drehgeber** | Rotary Encoder Modul (KY-040 inkl. Taster) für Menü & WPM |
| 1x | **Morse-Taster** | Hochwertiger Drucktaster (leise, klarer Druckpunkt) oder echte Morsetaste |
| 1x | **Signalgeber** | Passiver Piezo-Buzzer (3.3V / 5V geeignet) |
| 1x | **Widerstand** | 330 Ω – 470 Ω (Datenleitung WS2812B) & optional 100 Ω (Buzzer) |
| 1x | **Kondensator** | 100 µF – 470 µF Elko (zur Spannungsstabilisierung der WS2812B) |
| div. | **Kleinmaterial** | Lochrasterplatine, Jumper-Kabel, USB-Netzteil (5V / min. 1A) |

---

## 🔌 Pinning-Liste (Wemos D1 Mini)

> **Wichtiger Hinweis zum ESP8266 Boot-Verhalten:** Die Pins `D3`, `D4` und `D8` beeinflussen den Boot-Modus. Beim Einschalten darf die Morse-Taste (`D3`) **nicht** gedrückt gehalten werden.

| Wemos Pin | GPIO | Komponente | Pin am Bauteil | Funktion / Bemerkung |
| :--- | :--- | :--- | :--- | :--- |
| **5V** | - | WS2812B | VCC / 5V | Direkte Versorgung (nicht über 3.3V betreiben!) |
| **3V3** | - | OLED & KY-040 | VCC / + | 3.3V Logik- und Versorgungsspannung |
| **G (GND)** | - | Alle Komponenten | GND / - | Gemeinsame Masse |
| **D1** | GPIO 5 | OLED Display | SCL | I2C Clock |
| **D2** | GPIO 4 | OLED Display | SDA | I2C Data |
| **D3** | GPIO 0 | Morse-Taster | Signal | Schaltet gegen GND (`INPUT_PULLUP` aktiv) |
| **D4** | GPIO 2 | WS2812B | DIN | Datenleitung (über 330 Ω Widerstand anschließen) |
| **D5** | GPIO 14 | Rotary Encoder | CLK (A) | Drehimpuls A |
| **D6** | GPIO 12 | Rotary Encoder | DT (B) | Drehimpuls B |
| **D7** | GPIO 13 | Rotary Encoder | SW | Menü-Bestätigung (schaltet gegen GND) |
| **D8** | GPIO 15 | Passiver Buzzer | + (Signal) | Tonausgabe via `tone()` (hat internen Pull-Down) |

---

## 🛠️ Aufbau- & Schaltungshinweise

1. **Stromversorgung der LEDs:** Betreibe die WS2812B-LEDs zwingend am **5V-Pin** des Wemos D1 Mini. Bei WLAN-Übertragungen zieht der ESP8266 kurze Stromspitzen; würden die LEDs am 3.3V-Regler hängen, könnte der Mikrocontroller neu starten.
2. **Schutzbeschaltung:** Ein `330 Ω` Widerstand zwischen `D4` und dem `DIN`-Pin der ersten LED schützt vor Spannungsspitzen. Ein Elko (`100 µF`) zwischen `5V` und `GND` nahe der LEDs fängt Lastwechsel ab.
3. **Passiver vs. Aktiver Buzzer:** Verwende einen **passiven** Buzzer. Nur damit lässt sich die Tonhöhe (Frequenz in Hz) per Software anpassen, was einen angenehmen, weichen Mithörton ergibt.
