#ifndef AI_CLIENT_H
#define AI_CLIENT_H

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "config.h"

String groqRemainingRequests = "?"; // Speichert die verbleibenden Tages-Anfragen

String cleanForOled(String text) {
  text.replace("ä", "ae"); text.replace("ö", "oe");
  text.replace("ü", "ue"); text.replace("ß", "ss");
  text.replace("Ä", "Ae"); text.replace("Ö", "Oe");
  text.replace("Ü", "Ue");
  text.replace("\n", " ");  text.replace("\r", " ");

  String clean = "";
  for (unsigned int i = 0; i < text.length(); i++) {
    char c = text[i];
    if (c >= 32 && c <= 126) clean += c;
  }
  clean.trim();
  return clean;
}

String askGroq(String systemPrompt, String userPrompt) {
  if (WiFi.status() != WL_CONNECTED) return "Offline (Kein WLAN)";

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.setTimeout(10000);
  if (!http.begin(client, GROQ_URL)) return "API Fehler";

  // Header-Feld für verbleibende Anfragen einsammeln
  const char* headerKeys[] = {"x-ratelimit-remaining-requests"};
  http.collectHeaders(headerKeys, 1);

  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + GROQ_API_KEY);

  JsonDocument doc;
  doc["model"] = GROQ_MODEL;
  doc["temperature"] = 0.6;
  doc["max_tokens"] = 300;
  doc["reasoning_effort"] = "low";

  JsonArray messages = doc["messages"].to<JsonArray>();
  JsonObject sysMsg = messages.add<JsonObject>();
  sysMsg["role"] = "system";
  sysMsg["content"] = systemPrompt;

  JsonObject usrMsg = messages.add<JsonObject>();
  usrMsg["role"] = "user";
  usrMsg["content"] = userPrompt;

  String payload;
  serializeJson(doc, payload);

  int httpCode = http.POST(payload);
  Serial.print("HTTP Code: "); Serial.println(httpCode);
  Serial.println(http.getString());
  String resultText = "KI Fehler " + String(httpCode);

  if (httpCode == 200) {
    if (http.hasHeader("x-ratelimit-remaining-requests")) {
      groqRemainingRequests = http.header("x-ratelimit-remaining-requests");
    }

    String response = http.getString();
    JsonDocument resDoc;
    if (!deserializeJson(resDoc, response)) {
      const char* content = resDoc["choices"][0]["message"]["content"];
      if (content) resultText = cleanForOled(String(content));
    }
  }
  http.end();
  return resultText;
}

#endif
