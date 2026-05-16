#pragma once
#include <Arduino.h>

// Default pin mapping for 6 data lines.
// Change these if your "data1..data6" are on different pins.
#ifndef DATA1_PIN
#define DATA1_PIN 2
#endif
#ifndef DATA2_PIN
#define DATA2_PIN 4
#endif
#ifndef DATA3_PIN
#define DATA3_PIN 5
#endif
#ifndef DATA4_PIN
#define DATA4_PIN 6
#endif
#ifndef DATA5_PIN
#define DATA5_PIN 7
#endif
#ifndef DATA6_PIN
#define DATA6_PIN 8
#endif

namespace Mouth {
  // Initialize pins and set LOW
  void setup();

  // Start mouth output for a phoneme byte (0x01..0x2C).
  // Diphthongs 0x26..0x2C will auto-switch pattern halfway using a timer (AVR).
  void beginForPhoneme(uint8_t hexCode);

  // Clear all pins LOW (called between phonemes).
  void endForPhoneme();
}