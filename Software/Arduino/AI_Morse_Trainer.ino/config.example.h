#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ==========================================
// 1. WLAN & GROQ API KONFIGURATION
// Bitte diese Datei als "config.h" kopieren und eigene Daten eintragen!
// ==========================================
const char* WIFI_SSID     = "DEIN_WLAN_NAME";
const char* WIFI_PASSWORD = "DEIN_WLAN_PASSWORT";

const char* GROQ_API_KEY  = "gsk_DEIN_GROQ_API_KEY";
const char* GROQ_URL      = "https://" "api." "groq.com" "/openai/v1/chat/completions";
const char* GROQ_MODEL    = "openai/gpt-oss-20b";

// ==========================================
// 2. PIN-DEFINITIONEN (Wemos D1 Mini)
// ==========================================
#define PIN_MORSE_KEY   D3  // GPIO 0  (Morse-Taste gegen GND)
#define PIN_ENC_SW      D4  // GPIO 2  (Encoder Taster gegen GND)
#define PIN_ENC_CLK     D5  // GPIO 14 (Encoder A)
#define PIN_ENC_DT      D6  // GPIO 12 (Encoder B)
#define PIN_LED_DATA    D7  // GPIO 13 (WS2812B Datenleitung)
#define PIN_BUZZER      D8  // GPIO 15 (Passiver Buzzer)

// ==========================================
// 3. HARDWARE & ENTPRELL-PARAMETER
// ==========================================
#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   64
#define OLED_ADDRESS    0x3C

#define NUM_LEDS_BAR    8
#define NUM_LEDS_RING   0
#define TOTAL_LEDS      (NUM_LEDS_BAR + NUM_LEDS_RING)

#define ENC_DEBOUNCE_US 1500  // 1.5 ms Sperrzeit gegen Prellen beim Drehen
#define ENC_STEPS_CLICK 2     // Falls ein Klick 2 Schritte springt: auf 4 setzen
#define BTN_DEBOUNCE_MS 50    // 50 ms Entprellzeit für Encoder-Taster

// ==========================================
// 4. MORSE-TABELLE
// ==========================================
struct MorseMap {
  char letter;
  const char* code;
};

const MorseMap MORSE_TABLE[] = {
  {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},
  {'F', "..-."}, {'G', "--."},  {'H', "...."}, {'I', ".."},   {'J', ".---"},
  {'K', "-.-"},  {'L', ".-.."}, {'M', "--"},   {'N', "-."},   {'O', "---"},
  {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
  {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"},
  {'Z', "--.."}, {'1', ".----"},{'2', "..---"},{'3', "...--"},{'4', "....-"},
  {'5', "....."},{'6', "-...."},{'7', "--..."},{'8', "---.."},{'9', "----."},
  {'0', "-----"}
};
const int MORSE_TABLE_SIZE = sizeof(MORSE_TABLE) / sizeof(MORSE_TABLE[0]);

#endif
