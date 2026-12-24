# 📡 AI-Morse-Trainer (ESP8266 / Wemos D1 Mini)

Ein kompakter, KI-gestützter Morse-Trainer auf Basis des **Wemos D1 Mini**. Das Gerät kombiniert klassisches Morse-Training (mit deutschen Silben-Merkwörtern und dauerhaftem Score-Verlauf) mit dynamischen, KI-generierten Textübungen und direktem Feedback auf einem 0,97" OLED-Display – unterstützt durch akustische (Piezo-Buzzer) und visuelle (WS2812B LEDs) Signale.
 
 <img src="media/PXL_20261224_204508127.jpg" width="560" alt="Testaufbau"> 
 
---

## 📖 Projektübersicht

Das Erlernen des Morsecodes (CW) erfordert regelmäßiges Rhythmus-Training und abwechslungsreiche Übungstexte. Dieses Projekt verbindet die latenzfreie Echtzeit-Auswertung eines Mikrocontrollers mit einem Sprachmodell (LLM):

* **Echtzeit-Dekodierung:** Der ESP8266 misst Tastendrücke millisekundengenau (nach dem PARIS-Standard), erkennt Punkte (*Dits*) und Striche (*Dahs*) und übersetzt sie live auf das OLED-Display.
* **Strukturiertes Alphabet-Training:** Komplettdurchläufe (`A–Z` sowie Zufalls-Shuffle) mit bewährten deutschen Amateurfunk-Merkwörtern ohne Wartezeit und dauerhafter Fortschrittsspeicherung im Flash-Speicher (`LittleFS`).
* **KI-Praxistrainer:** Über WLAN holt sich das Gerät passende Übungswörter und individuelles Coaching-Feedback über die Groq-API (inklusive Live-Anzeige der verbleibenden Tages-Anfragen im Hauptmenü).
* **Zukunftssichere API-Architektur:** Nutzt den OpenAI-kompatiblen `/v1/chat/completions`-Standard und lässt sich später problemlos auf einen lokalen KI-Server (z. B. Ollama auf OpenMediaVault) umstellen.

---

## ✨ Feature-Liste

### Lern- & Trainingsmodi
* **1. ABC (A–Z) & 2. ABC (Zufall):**
  * Einmaliger Komplettdurchlauf aller 26 Buchstaben (`1/26` bis `26/26`) – wahlweise alphabetisch oder per Fisher-Yates-Shuffle zufällig gemischt.
  * Sofortige Anzeige ohne Verzögerung; optionales akustisches/visuelles Vorspielen des Rhythmus per kurzem Klick auf den Drehgeber.
  * Anzeige klassischer deutscher Silben-Merkwörter (aus `mnemonics.h`, frei editierbar ohne Token-Verbrauch).
  * Ergonomische Navigation: Am Ende einer Runde lässt sich direkt mit der **Morse-Taste** (oder dem Drehgeber) durch Score-Auswertung, Balkendiagramm und zurück ins Hauptmenü blättern.
* **3. Text-Übung (KI):**
  * Generiert dynamische deutsche Übungswörter über die Groq-API.
  * Live-Dekodierung der gemorsten Zeichen und individuelles KI-Feedback nach jedem Wort.
* **4. Verlauf / Score (LittleFS):**
  * Speichert die Prozent-Scores der letzten 8 abgeschlossenen Alphabet-Runden dauerhaft im Flash-Speicher.
  * Visualisiert den Lernfortschritt als Balkendiagramm direkt auf dem OLED-Display (inkl. letztem Score und Bestwert).

### Hardware- & System-Features
* **Menüführung & Tempo-Wahl:** Intuitive Bedienung und Geschwindigkeitswahl (`5–30 WPM`) über einen softwareseitig entprellten Drehgeber (Rotary Encoder).
* **Multi-Sensorisches Feedback & Silent-Mode:**
  * *Akustisch:* Passiver Piezo-Buzzer erzeugt einen sauberen Mithörton (*Sidetone*, 650 Hz).
  * *Visuell / Lautlos-Modus:* Per Menü lässt sich der Ton deaktivieren. Die **WS2812B-LED-Leiste** (auf angenehme Schreibtisch-Helligkeit gedimmt) zeigt live Punkte (Grün), Striche (Blau) und Auswertungen an.
* **API-Limit-Monitor:** Zeigt oben rechts im Hauptmenü die verbleibenden täglichen Groq-Anfragen (`API:...`) aus den HTTP-Response-Headern an.

### Optionale Erweiterungen (Hardware)
* **Erweiterbarer LED-Ring:** Die WS2812B-Datenleitung ist softwareseitig vorbereitet, um bei Bedarf einen LED-Ring per Daisy-Chaining (`DOUT` -> `DIN`) hinter die 8er-Leiste zu schalten.
* **Externe Morsetaste / Kopfhörer:** Durch Parallelschalten einer 3,5-mm-Klinkenbuchse zum internen Taster bzw. einer Schaltbuchse in der Buzzer-Leitung lassen sich externe Handtasten (*Straight Keys*) oder Kopfhörer nachrüsten.

---

## 📂 Projektstruktur (Arduino IDE / Git)

Das Projekt ist modular in sechs übersichtliche Dateien aufgeteilt:

```text
AI_Morse_Trainer/
├── AI_Morse_Trainer.ino   # Hauptprogramm, State-Machine, Setup & Loop
├── config.h               # WLAN-Zugangsdaten, API-Key, Pinout, Entprell-Parameter & Morse-Tabelle
├── ai_client.h            # HTTPS-Anbindung an Groq API, OLED-Textfilter & Rate-Limit-Parser
├── ui_feedback.h          # OLED-Menüs, automatischer 20-Zeichen-Umbruch, LED- & Buzzer-Steuerung
├── morse_logic.h          # Echtzeit-Timing-Messung (Dit/Dah) & Buchstaben-Dekodierung
└── mnemonics.h            # Frei editierbare deutsche Silben-Merkwörter für A–Z
```

---

## 🛒 Stückliste (BOM – Bill of Materials)

| Anz. | Komponente | Spezifikation / Hinweis |
| :--- | :--- | :--- |
| 1x | **Mikrocontroller** | Wemos D1 Mini (ESP8266) |
| 1x | **Display** | 0,96" oder 0,97" OLED (I2C, 128x64 Pixel, SSD1306) |
| 1x | **LED-Leiste** | WS2812B Stick mit 8 LEDs (5V) – optional erweiterbar um LED-Ring |
| 1x | **Drehgeber** | Rotary Encoder Modul (KY-040 inkl. Taster) für Menü & WPM |
| 1x | **Morse-Taster** | Leiser Taster mit kurzer Hysterese (z. B. SMD Soft-Touch unter Hebel) |
| 1x | **Signalgeber** | Passiver Piezo-Buzzer (3.3V / 5V geeignet) |
| 1x | **Widerstand** | 330 Ω – 470 Ω (Datenleitung WS2812B) |
| 1x | **Kondensator** | 100 µF – 470 µF Elko (Spannungsstabilisierung der WS2812B am 5V-Zweig) |
| div. | **Kleinmaterial** | Lochrasterplatine, Jumper-Kabel, USB-Netzteil (5V / min. 1A) |

---

## 🔌 Pinning-Liste (Wemos D1 Mini – Finales Layout)

> **Hinweis zum ESP8266 Boot-Verhalten:** Die WS2812B-LEDs liegen bewusst auf **`D7`** (statt `D4`), um Pullup- und Flash-Konflikte beim Hochladen zu vermeiden. Beim Einschalten dürfen Morse-Taste (`D3`) und Encoder-Taster (`D4`) nicht gedrückt gehalten werden.

| Wemos Pin | GPIO | Komponente | Pin am Bauteil | Funktion / Bemerkung |
| :--- | :--- | :--- | :--- | :--- |
| **5V** | - | WS2812B | VCC / 5V | Direkte 5V-Versorgung (mit Elko gepuffert) |
| **3V3** | - | OLED & KY-040 | VCC / + | 3.3V Versorgung (wichtig für KY-040 Pullup-Widerstände!) |
| **G (GND)** | - | Alle Komponenten | GND / - | Gemeinsame Masse |
| **D1** | GPIO 5 | OLED Display | SCL | I2C Clock |
| **D2** | GPIO 4 | OLED Display | SDA | I2C Data |
| **D3** | GPIO 0 | Morse-Taster | Signal | Schaltet gegen GND (`INPUT_PULLUP` aktiv) |
| **D4** | GPIO 2 | Rotary Encoder | SW | Menü-Bestätigung (schaltet gegen GND) |
| **D5** | GPIO 14 | Rotary Encoder | CLK (A) | Drehimpuls A (softwareseitig entprellt) |
| **D6** | GPIO 12 | Rotary Encoder | DT (B) | Drehimpuls B |
| **D7** | GPIO 13 | WS2812B | DIN | Datenleitung (über 330 Ω Widerstand anschließen) |
| **D8** | GPIO 15 | Passiver Buzzer | + (Signal) | Tonausgabe via `tone()` (per Menü stummschaltbar) |

---

## 🛠️ Installation & Einrichtung

1. **Bibliotheken installieren (Arduino Library Manager):**
   * `Adafruit GFX Library`
   * `Adafruit SSD1306`
   * `Adafruit NeoPixel`
   * `ArduinoJson` (Version 7.x)
2. **Board-Einstellungen (ESP8266 Core):**
   * Board: **LOLIN(WEMOS) D1 R2 & mini**
   * Flash Size: **4MB (FS:2MB OTA:~1019KB)** *(wichtig für die `LittleFS`-Score-Speicherung)*
3. **Konfiguration anpassen:**
   * In `config.h` eigene WLAN-Daten (`WIFI_SSID`, `WIFI_PASSWORD`) und den kostenlosen Groq API-Key (`GROQ_API_KEY`) eintragen.
   * *Tipp für Git:* Vor dem Push ins Repository sensible Daten aus `config.h` entfernen oder eine `config.example.h` anlegen.
