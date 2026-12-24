#ifndef HISTORY_H
#define HISTORY_H

#include <LittleFS.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

#define MAX_HISTORY 8
const char* HISTORY_FILE = "/scores.dat";

struct ScoreHistory {
  uint8_t count;
  uint8_t scores[MAX_HISTORY]; // Werte von 0 bis 100 (%)
};

ScoreHistory scoreHist = {0, {0}};

void loadHistory() {
  if (!LittleFS.begin()) return;
  if (LittleFS.exists(HISTORY_FILE)) {
    File f = LittleFS.open(HISTORY_FILE, "r");
    if (f) {
      f.read((uint8_t*)&scoreHist, sizeof(ScoreHistory));
      f.close();
    }
  }
}

void saveNewScore(uint8_t newScore) {
  if (scoreHist.count < MAX_HISTORY) {
    scoreHist.scores[scoreHist.count] = newScore;
    scoreHist.count++;
  } else {
    // Ältesten Eintrag rausschieben (FIFO)
    for (int i = 0; i < MAX_HISTORY - 1; i++) {
      scoreHist.scores[i] = scoreHist.scores[i + 1];
    }
    scoreHist.scores[MAX_HISTORY - 1] = newScore;
  }

  File f = LittleFS.open(HISTORY_FILE, "w");
  if (f) {
    f.write((uint8_t*)&scoreHist, sizeof(ScoreHistory));
    f.close();
  }
}

void drawHistoryScreen() {
  display.clearDisplay();
  display.setTextWrap(false);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("VERLAUF (Letzte ");
  display.print(scoreHist.count);
  display.print(")");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  if (scoreHist.count == 0) {
    display.setCursor(0, 28);
    display.print("Noch keine Runden!");
    display.setCursor(0, 40);
    display.print("Starte Alphabet.");
    display.display();
    return;
  }

  // Letzten Score & Bestwert oben anzeigen
  uint8_t lastVal = scoreHist.scores[scoreHist.count - 1];
  uint8_t bestVal = 0;
  for (int i = 0; i < scoreHist.count; i++) {
    if (scoreHist.scores[i] > bestVal) bestVal = scoreHist.scores[i];
  }

  display.setCursor(0, 14);
  display.print("Letzter:"); display.print(lastVal); display.print("% ");
  display.print("Max:"); display.print(bestVal); display.print("%");

  // Balkendiagramm (unten von Y=26 bis Y=62 -> 36px Höhe)
  int barWidth = 12;
  int gap = 3;
  for (int i = 0; i < scoreHist.count; i++) {
    int barHeight = map(scoreHist.scores[i], 0, 100, 2, 34);
    int x = 4 + i * (barWidth + gap);
    int y = 62 - barHeight;
    display.fillRect(x, y, barWidth, barHeight, SSD1306_WHITE);
  }
  display.display();
}

#endif
