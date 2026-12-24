#ifndef MORSE_LOGIC_H
#define MORSE_LOGIC_H

#include "config.h"
#include "ui_feedback.h"

extern int wpm;
extern bool soundEnabled;
extern int currentState;
extern int alphaStep;
extern uint8_t alphaOrder[26];
extern int alphaFirstTryHits;
extern int alphaTotalErrors;
extern bool currentLetterFailed;
extern String currentSymbolBuffer;
extern String decodedWord;
extern String targetText;

void startAlphabetLesson(bool fetchAi);
void updateAlphaScreen();
void finishAlphabetRun();
void updatePracticeScreen();
void evaluatePracticeWord();
void updateLiveDecodeScreen();

unsigned long keyPressStart = 0;
unsigned long lastKeyRelease = 0;
bool isKeyDown = false;
bool wordSpaceAdded = true;

char decodeMorse(String code) {
  for (int i = 0; i < MORSE_TABLE_SIZE; i++) {
    if (code == MORSE_TABLE[i].code) return MORSE_TABLE[i].letter;
  }
  return '?';
}

String getMorseForChar(char c) {
  c = toupper(c);
  for (int i = 0; i < MORSE_TABLE_SIZE; i++) {
    if (MORSE_TABLE[i].letter == c) return String(MORSE_TABLE[i].code);
  }
  return "";
}

void handleMorseInput() {
  unsigned long ditLength = 1200 / wpm;
  bool keyState = (digitalRead(PIN_MORSE_KEY) == LOW);

  if (keyState && !isKeyDown) {
    isKeyDown = true;
    keyPressStart = millis();
    strip.fill(strip.Color(255, 180, 0));
    strip.show();
    if (soundEnabled) tone(PIN_BUZZER, 650);
  }

  if (!keyState && isKeyDown) {
    isKeyDown = false;
    unsigned long dur = millis() - keyPressStart;
    lastKeyRelease = millis();
    noTone(PIN_BUZZER);
    strip.clear();
    strip.show();

    if (dur > 25) {
      currentSymbolBuffer += (dur < ditLength * 2) ? "." : "-";
      showBufferOnLeds(currentSymbolBuffer);
      if (currentState == 1) updateAlphaScreen();
      if (currentState == 2) updatePracticeScreen();
      if (currentState == 6) updateLiveDecodeScreen();
    }
  }

  // Buchstaben-Pause (3x Dit)
  if (!isKeyDown && currentSymbolBuffer.length() > 0 && (millis() - lastKeyRelease > ditLength * 3)) {
    char c = decodeMorse(currentSymbolBuffer);
    if (currentState == 1) { // STATE_LEARN_ALPHA
      char expected = 'A' + alphaOrder[alphaStep];
      if (c == expected) {
        flashLeds(strip.Color(0, 255, 0), 250);
        if (!currentLetterFailed) alphaFirstTryHits++;
        alphaStep++;
        if (alphaStep >= 26) finishAlphabetRun();
        else startAlphabetLesson(true);
      } else {
        flashLeds(strip.Color(255, 0, 0), 250);
        if (soundEnabled) tone(PIN_BUZZER, 250, 200);
        currentLetterFailed = true;
        alphaTotalErrors++;
        currentSymbolBuffer = "";
        updateAlphaScreen();
      }
    } else if (currentState == 2) { // STATE_PRACTICE_TEXT
      decodedWord += c;
      currentSymbolBuffer = "";
      updatePracticeScreen();
      if (decodedWord.length() >= targetText.length()) {
        delay(300);
        evaluatePracticeWord();
      }
    } else if (currentState == 6) { // STATE_LIVE_DECODE
      decodedWord += c;
      if (decodedWord.length() > 60) decodedWord = decodedWord.substring(decodedWord.length() - 60);
      currentSymbolBuffer = "";
      wordSpaceAdded = false;
      updateLiveDecodeScreen();
    }
  }

  // Wort-Pause im Live-Decoder (7x Dit -> fügt Leerzeichen ein)
  if (!isKeyDown && currentState == 6 && currentSymbolBuffer.length() == 0 && !wordSpaceAdded) {
    if (millis() - lastKeyRelease > ditLength * 7) {
      decodedWord += " ";
      wordSpaceAdded = true;
      updateLiveDecodeScreen();
    }
  }
}

#endif
