#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_NeoPixel strip(TOTAL_LEDS, PIN_LED_DATA, NEO_GRB + NEO_KHZ800);

int menuIndex = 0;
const char* MENU_ITEMS[] = { "1. ABC (A-Z)", "2. ABC (Zufall)", "3. ABC (Blind)", "4. Text-Uebung", "5. Live-Decoder", "6. Verlauf/Score", "7. Tempo (WPM)", "8. Ton: AN/AUS" };
const int MENU_COUNT = 8;
int wpm = 10;
bool soundEnabled = true;

#include "ai_client.h"
#include "ui_feedback.h"
#include "history.h"
#include "mnemonics.h"
#include "morse_logic.h"
#include "encoder_ui.h"

enum AppState { STATE_MENU = 0, STATE_LEARN_ALPHA = 1, STATE_PRACTICE_TEXT = 2, STATE_SETTINGS = 3, STATE_HISTORY = 4, STATE_ALPHA_SUMMARY = 5, STATE_LIVE_DECODE = 6};
int currentState = STATE_MENU;

unsigned long lastMorseNavTime = 0;
String currentSymbolBuffer = "";
String decodedWord = "";
String targetText = "";
String aiHintText = "";

uint8_t alphaOrder[26];
int alphaStep = 0;
int alphaFirstTryHits = 0;
int alphaTotalErrors = 0;
bool currentLetterFailed = false;
bool shuffleMode = false;
bool blindMode = false;

void initAlphaOrder(bool shuffle) {
  for (int i = 0; i < 26; i++) alphaOrder[i] = i;
  if (shuffle) {
    randomSeed(micros());
    for (int i = 25; i > 0; i--) {
      int j = random(0, i + 1);
      uint8_t tmp = alphaOrder[i]; alphaOrder[i] = alphaOrder[j]; alphaOrder[j] = tmp;
    }
  }
  alphaStep = 0; alphaFirstTryHits = 0; alphaTotalErrors = 0;
}

void updateAlphaScreen() {
  char letter = 'A' + alphaOrder[alphaStep];
  display.clearDisplay(); display.setTextWrap(false); display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(blindMode ? "BLIND " : (shuffleMode ? "ZUFALL " : "ABC "));
  display.print(alphaStep + 1); display.print("/26 Err:"); display.print(alphaTotalErrors);
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setTextSize(2); display.setCursor(0, 13); display.print(letter);
  if (!blindMode || currentLetterFailed) {
    display.print(": "); display.print(getMorseForChar(letter));
    display.setTextSize(1); printWrapped(aiHintText, 0, 32, 2);
  } else {
    display.print(": ???");
    display.setTextSize(1); display.setCursor(0, 35); display.print("[Aus dem Kopf!]");
  }
  display.drawLine(0, 52, 128, 52, SSD1306_WHITE);
  display.setCursor(0, 55); display.print("Du: "); display.print(currentSymbolBuffer);
  display.display();
}

void startAlphabetLesson(bool fetchAi) {
  currentSymbolBuffer = ""; currentLetterFailed = false;
  aiHintText = String(GERMAN_MNEMONICS[alphaOrder[alphaStep]]);
  updateAlphaScreen();
}

void finishAlphabetRun() {
  currentState = STATE_ALPHA_SUMMARY; lastMorseNavTime = millis();
  uint8_t score = (uint8_t)round((alphaFirstTryHits * 100.0) / 26.0);
  saveNewScore(score);

  flashLeds(strip.Color(0, 200, 255), 500);
  if (soundEnabled) { tone(PIN_BUZZER, 800, 100); delay(120); tone(PIN_BUZZER, 1200, 200); }

  display.clearDisplay(); display.setTextWrap(false); display.setTextSize(1);
  display.setCursor(0, 0); display.print("RUNDE BEENDET!");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);
  display.setTextSize(2); display.setCursor(0, 14); display.print("Score: "); display.print(score); display.print("%");
  display.setTextSize(1);
  display.setCursor(0, 34); display.print("1.Versuch: "); display.print(alphaFirstTryHits); display.print("/26");
  display.setCursor(0, 44); display.print("Fehler gesamt: "); display.print(alphaTotalErrors);
  display.setCursor(0, 55); display.print("[Taste = Verlauf]");
  display.display();
}

void updatePracticeScreen() {
  display.clearDisplay(); display.setTextWrap(false); display.setTextSize(1);
  display.setCursor(0, 0); display.print("MORSE DIESES WORT:");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);
  display.setTextSize(2); display.setCursor(0, 14); display.print(targetText);
  display.setTextSize(1); display.setCursor(0, 34); display.print("Erkannt:");
  display.setTextSize(2); display.setCursor(0, 46); display.print(decodedWord);
  display.setTextSize(1); display.print(" "); display.print(currentSymbolBuffer);
  display.display();
}

void startTextPractice() {
  decodedWord = ""; currentSymbolBuffer = "";
  display.clearDisplay(); display.setTextWrap(false); display.setTextSize(1);
  display.setCursor(0, 20); display.print("Hole Uebungswort..."); display.display();
  String rawWord = askGroq(
    "Antworte NUR mit einem deutschen Wort in GROSSBUCHSTABEN (4 bis 6 Buchstaben, ohne Umlaute, ohne Satzzeichen).",
    "Gib mir ein Uebungswort."
  );
  targetText = "";
  for (unsigned int i = 0; i < rawWord.length(); i++) {
    char c = toupper(rawWord[i]);
    if (c >= 'A' && c <= 'Z') targetText += c;
  }
  if (targetText.length() == 0) targetText = "FUNK";
  updatePracticeScreen();
}

void evaluatePracticeWord() {
  display.clearDisplay(); display.setTextWrap(false); display.setTextSize(1); display.setCursor(0, 0);
  bool ok = (decodedWord == targetText);
  flashLeds(ok ? strip.Color(0, 255, 0) : strip.Color(255, 0, 0), 400);
  if (soundEnabled) tone(PIN_BUZZER, ok ? 1000 : 250, 250);
  display.print(ok ? "PERFEKT GEMORST!" : "FAST! [Klick=Neu]");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);
  display.setCursor(0, 16); display.print("Hole KI-Feedback..."); display.display();

  String fb = askGroq(
    "Du bist ein Morse-Trainer. Gib kurzes Feedback (max. 70 Zeichen, ohne Umlaute).",
    ok ? ("Wort " + targetText + " fehlerfrei gemorst.") : ("Soll: " + targetText + ", Ist: " + decodedWord)
  );
  display.clearDisplay(); display.setCursor(0, 0);
  display.print(ok ? "SUPER! [Klick=Weiter]" : "TIPP: [Klick=Neu]");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);
  printWrapped(fb, 0, 15, 5);
  display.display();
}

void updateLiveDecodeScreen() {
  display.clearDisplay(); display.setTextWrap(false); display.setTextSize(1);
  display.setCursor(0, 0); display.print("LIVE      [Klick=Clr]");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  printWrapped(decodedWord, 0, 15, 3); // 3 Zeilen für den geschriebenen Text

  display.drawLine(0, 50, 128, 50, SSD1306_WHITE);
  display.setCursor(0, 54);
  display.print("Eingabe: "); display.print(currentSymbolBuffer);
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_MORSE_KEY, INPUT_PULLUP); pinMode(PIN_ENC_CLK, INPUT_PULLUP);
  pinMode(PIN_ENC_DT, INPUT_PULLUP); pinMode(PIN_ENC_SW, INPUT_PULLUP); pinMode(PIN_BUZZER, OUTPUT);

  delay(300); Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  Wire.beginTransmission(OLED_ADDRESS);
  Wire.write(0x00); Wire.write(0xAE); Wire.write(0x8D); Wire.write(0x14); Wire.write(0xAF);
  Wire.endTransmission();

  display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10); display.println("Starte System..."); display.display();

  // LED-Leiste beim Start dezent weiß auf Helligkeit 3 schalten
  lastClkState = digitalRead(PIN_ENC_CLK);
  strip.begin();
  strip.setBrightness(3);
  strip.fill(strip.Color(255, 255, 255));
  strip.show();

  loadHistory();

  display.setCursor(0, 22); display.println("Verbinde WLAN..."); display.display();
  WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries++ < 20) { delay(500); display.print("."); display.display(); }

  // Danach wieder ausschalten und normale Betriebs-Helligkeit (15) setzen
  strip.clear();
  strip.setBrightness(15);
  strip.show();

  drawMenu();
}

void loop() {
  handleEncoder();
  if (currentState == STATE_LEARN_ALPHA || currentState == STATE_PRACTICE_TEXT || currentState == STATE_LIVE_DECODE) {
    handleMorseInput();
  } else if (currentState == STATE_ALPHA_SUMMARY || currentState == STATE_HISTORY) {
    if (digitalRead(PIN_MORSE_KEY) == LOW && (millis() - lastMorseNavTime > 300)) {
      lastMorseNavTime = millis();
      if (soundEnabled) tone(PIN_BUZZER, 750, 50);
      if (currentState == STATE_ALPHA_SUMMARY) { currentState = STATE_HISTORY; drawHistoryScreen(); }
      else if (currentState == STATE_HISTORY) { currentState = STATE_MENU; drawMenu(); }
      while (digitalRead(PIN_MORSE_KEY) == LOW) { delay(10); }
    }
  }
}
