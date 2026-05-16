// Auto-generated MINIMAL lexicon (exceptions only)
// Bundled with hex->names fallback fix
#pragma once
#include <Arduino.h>

struct Lex { const char* w; const uint8_t* ph; uint8_t len; };

// Expanded with additional common G2P exceptions (irregulars, silent letters, etc.)
extern const Lex LEX[];
extern const uint16_t LEX_COUNT;
