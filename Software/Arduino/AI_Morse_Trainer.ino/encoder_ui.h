#ifndef ENCODER_UI_H
#define ENCODER_UI_H

#include "config.h"
#include "ui_feedback.h"
#include "history.h"
#include "morse_logic.h"

extern int currentState;
extern int menuIndex;
extern const int MENU_COUNT;
extern int wpm;
extern bool soundEnabled;
extern int alphaStep;
extern uint8_t alphaOrder[26];
extern bool currentLetterFailed;
extern bool shuffleMode;
extern bool blindMode;
extern unsigned long lastMorseNavTime;
extern String decodedWord;
extern String currentSymbolBuffer;

void initAlphaOrder(bool shuffle);
void startAlphabetLesson(bool fetchAi);
void finishAlphabetRun();
void startTextPractice();
void updateLiveDecodeScreen();

int lastClkState = HIGH;
unsigned long lastStepTime = 0;
bool btnStableState = HIGH;
bool btnLastReading = HIGH;
unsigned long lastBtnDebounceTime = 0;
unsigned long encPressStart = 0;
bool encBtnHandled = false;

void handleEncoder() {
  int currentClk = digitalRead(PIN_ENC_CLK);
  if (currentClk != lastClkState && currentClk == LOW) {
    if (millis() - lastStepTime > 80) {
      int dir = (digitalRead(PIN_ENC_DT) != currentClk) ? 1 : -1;
      lastStepTime = millis();
      if (currentState == 0) { menuIndex = (menuIndex + dir + MENU_COUNT) % MENU_COUNT; drawMenu(); }
      else if (currentState == 3) { wpm = constrain(wpm + dir, 5, 30); drawWpmSetting(); }
      else if (currentState == 1) {
        currentLetterFailed = true; alphaStep++;
        if (alphaStep >= 26) finishAlphabetRun(); else startAlphabetLesson(true);
      }
    }
  }
  lastClkState = currentClk;

  bool reading = digitalRead(PIN_ENC_SW);
  if (reading != btnLastReading) lastBtnDebounceTime = millis();
  if ((millis() - lastBtnDebounceTime) > BTN_DEBOUNCE_MS && reading != btnStableState) {
    btnStableState = reading;
    if (btnStableState == LOW) { encPressStart = millis(); encBtnHandled = false; }
    else if (!encBtnHandled) {
      encBtnHandled = true;
      if (millis() - encPressStart > 700 && currentState != 0) {
        currentState = 0; strip.clear(); strip.show(); drawMenu(); return;
      }
      if (currentState == 0) {
        if (menuIndex == 0) { shuffleMode = false; blindMode = false; initAlphaOrder(false); currentState = 1; startAlphabetLesson(true); }
        else if (menuIndex == 1) { shuffleMode = true; blindMode = false; initAlphaOrder(true); currentState = 1; startAlphabetLesson(true); }
        else if (menuIndex == 2) { shuffleMode = true; blindMode = true; initAlphaOrder(true); currentState = 1; startAlphabetLesson(true); }
        else if (menuIndex == 3) { currentState = 2; startTextPractice(); }
        else if (menuIndex == 4) { decodedWord = ""; currentSymbolBuffer = ""; currentState = 6; updateLiveDecodeScreen(); }
        else if (menuIndex == 5) { lastMorseNavTime = millis(); currentState = 4; drawHistoryScreen(); }
        else if (menuIndex == 6) { currentState = 3; drawWpmSetting(); }
        else if (menuIndex == 7) { soundEnabled = !soundEnabled; drawMenu(); }
      } else if (currentState == 5) { lastMorseNavTime = millis(); currentState = 4; drawHistoryScreen(); }
      else if (currentState == 4 || currentState == 3) { currentState = 0; drawMenu(); }
      else if (currentState == 1) { playMorseSequence(getMorseForChar('A' + alphaOrder[alphaStep])); }
      else if (currentState == 2) { startTextPractice(); }
      else if (currentState == 6) { decodedWord = ""; currentSymbolBuffer = ""; updateLiveDecodeScreen(); }
    }
  }
  btnLastReading = reading;
}

#endif
