#ifndef MNEMONICS_H
#define MNEMONICS_H

#include <Arduino.h>

// Deutsche Amateurfunk-Merkwoerter (O = Strich '-', andere Vokale = Punkt '.')
// Du kannst jeden Text hier beliebig nach deinem Geschmack anpassen (max. 38 Zeichen)
const char* GERMAN_MNEMONICS[26] = {
  "A-larm (kurz-lang)",          // A .-
  "Bo-na-par-te (lang-3x kurz)", // B -...
  "Co-ca-Co-la (lang-kurz-l-k)", // C -.-.
  "Do-mi-no (lang-kurz-kurz)",   // D -..
  "E-cke (1x kurz)",             // E .
  "Fes-ter-Kno-ten (k-k-l-k)",   // F ..-.
  "Gro-ss-mutter (lang-lang-k)", // G --.
  "Ha-ke-li-ge (4x kurz)",       // H ....
  "I-gel (kurz-kurz)",           // I ..
  "Ja-wohl-so-ist (k-3x lang)",  // J .---
  "Ko-mi-ker (lang-kurz-lang)",  // K -.-
  "Li-mo-na-de (k-lang-k-k)",    // L .-..
  "Mo-tor (lang-lang)",          // M --
  "No-te (lang-kurz)",           // N -.
  "O-ko-nom (3x lang)",          // O ---
  "Pi-lo-ten-grad (k-l-l-k)",    // P .--.
  "Quo-ten-be-trag (l-l-k-l)",   // Q --.-
  "Re-vol-ver (kurz-lang-kurz)", // R .-.
  "Sa-ha-ra (3x kurz)",          // S ...
  "Ton (1x lang)",               // T -
  "U-ni-form (kurz-kurz-lang)",  // U ..-
  "Ver-si-che-rung (3x k-lang)", // V ...-
  "Wo-lo-ga (kurz-lang-lang)",   // W .--
  "Xan-tip-pe-ro (lang-k-k-l)",  // X -..-
  "Y-psi-lon-ort (lang-k-l-l)",  // Y -.--
  "Zo-ro-as-ter (lang-l-k-k)"    // Z --..
};

#endif
