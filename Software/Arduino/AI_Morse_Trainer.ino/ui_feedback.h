#ifndef UI_FEEDBACK_H
#define UI_FEEDBACK_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

extern Adafruit_SSD1306 display;
extern Adafruit_NeoPixel strip;
extern String groqRemainingRequests;
extern int wpm;
extern bool soundEnabled;
extern int menuIndex;
extern const char* MENU_ITEMS[];
extern const int MENU_COUNT;

void printWrapped(String text, int startX, int startY, int maxLines) {
  display.setTextWrap(false);
  int line = 0;
  int cursorY = startY;
  const int maxChars = 20;

  while (text.length() > 0 && line < maxLines) {
    display.setCursor(startX, cursorY);
    if ((int)text.length() <= maxChars) {
      display.print(text);
      break;
    }
    int breakPos = text.lastIndexOf(' ', maxChars);
    if (breakPos <= 0) breakPos = maxChars;

    display.print(text.substring(0, breakPos));
    text = text.substring(breakPos);
    text.trim();
    cursorY += 9;
    line++;
  }
}

void flashLeds(uint32_t color, int ms) {
  strip.fill(color);
  strip.show();
  delay(ms);
  strip.clear();
  strip.show();
}

void showBufferOnLeds(String buf) {
  strip.clear();
  for (unsigned int i = 0; i < buf.length() && i < NUM_LEDS_BAR; i++) {
    if (buf[i] == '.') strip.setPixelColor(i, strip.Color(0, 200, 80));
    if (buf[i] == '-') strip.setPixelColor(i, strip.Color(0, 120, 255));
  }
  strip.show();
}

void playMorseSequence(String code) {
  unsigned long dit = 1200 / wpm;
  delay(250);
  for (unsigned int i = 0; i < code.length(); i++) {
    unsigned long dur = (code[i] == '.') ? dit : (dit * 3);
    strip.fill(strip.Color(0, 150, 255));
    strip.show();
    if (soundEnabled) tone(PIN_BUZZER, 650);
    delay(dur);
    noTone(PIN_BUZZER);
    strip.clear();
    strip.show();
    delay(dit);
  }
}

void drawMenu() {
  display.clearDisplay();
  display.setTextWrap(false);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.print("MORSE-AI");

  String apiInfo = "API:" + groqRemainingRequests;
  int rightX = 128 - (apiInfo.length() * 6);
  if (rightX < 54) rightX = 54;
  display.setCursor(rightX, 0);
  display.print(apiInfo);

  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  int startIdx = 0;
  if (menuIndex >= 4) startIdx = menuIndex - 3;

  for (int i = 0; i < 4 && (startIdx + i) < MENU_COUNT; i++) {
    int idx = startIdx + i;
    display.setCursor(0, 15 + (i * 12));
    display.print((idx == menuIndex) ? "> " : "  ");
    if (idx == 7) {
      display.print("8. Ton: ");
      display.print(soundEnabled ? "AN" : "SILENT");
    } else {
      display.print(MENU_ITEMS[idx]);
    }
  }
  display.display();
}

void drawWpmSetting() {
  display.clearDisplay();
  display.setTextWrap(false);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("TEMPO EINSTELLEN");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(25, 25);
  display.print(wpm); display.print(" WPM");

  display.setTextSize(1);
  display.setCursor(0, 52);
  display.print("[Klick = Speichern]");
  display.display();
}

#endif
