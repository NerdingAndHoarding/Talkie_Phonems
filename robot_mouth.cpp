#include "robot_mouth.h"

// Half-time for diphthongs (approx). Adjust if needed.
#ifndef MOUTH_DIPH_HALF_MS
#define MOUTH_DIPH_HALF_MS 80
#endif

// Bit layout: bit5..bit0 correspond to data1..data6 (LED1..LED6)
static inline void applyPattern(uint8_t bits){
  digitalWrite(DATA1_PIN, (bits >> 5) & 1);
  digitalWrite(DATA2_PIN, (bits >> 4) & 1);
  digitalWrite(DATA3_PIN, (bits >> 3) & 1);
  digitalWrite(DATA4_PIN, (bits >> 2) & 1);
  digitalWrite(DATA5_PIN, (bits >> 1) & 1);
  digitalWrite(DATA6_PIN, (bits >> 0) & 1);
}

static inline void clearPins(){
  digitalWrite(DATA1_PIN, LOW);
  digitalWrite(DATA2_PIN, LOW);
  digitalWrite(DATA3_PIN, LOW);
  digitalWrite(DATA4_PIN, LOW);
  digitalWrite(DATA5_PIN, LOW);
  digitalWrite(DATA6_PIN, LOW);
}

// Mapping arrays (index 0 unused).
// For codes 0x26..0x2C, led2[] holds the 2nd pattern; otherwise it equals led1[].
static const uint8_t led1[0x2D] PROGMEM = {
/*00*/ 0,
/*01*/ 0b111000, /* b  -> BMP */
/*02*/ 0b101110, /* d  -> CDGKNS */
/*03*/ 0b111000, /* f  -> FV */
/*04*/ 0b101110, /* g  -> CDGKNS */
/*05*/ 0b101110, /* h  -> AEI Ee (approx neutral-open) */
/*06*/ 0b111000, /* j  -> Ch J Sh */
/*07*/ 0b101110, /* k  -> CDGKNS */
/*08*/ 0b111110, /* l  -> L Th */
/*09*/ 0b111000, /* m  -> BMP */
/*0A*/ 0b101110, /* n  -> CDGKNS */
/*0B*/ 0b111000, /* p  -> BMP */
/*0C*/ 0b010110, /* r  -> R */
/*0D*/ 0b101110, /* s  -> CDGKNS */
/*0E*/ 0b101110, /* t  -> CDGKNS */
/*0F*/ 0b111000, /* v  -> FV */
/*10*/ 0b010000, /* w  -> QW */
/*11*/ 0b101110, /* y  -> AEI Ee */
/*12*/ 0b101110, /* z  -> CDGKNS */
/*13*/ 0b111110, /* th_nv_ -> L Th */
/*14*/ 0b111110, /* th_v_  -> L Th */
/*15*/ 0b101110, /* ng -> CDGKNS */
/*16*/ 0b111000, /* sh -> Ch J Sh */
/*17*/ 0b111000, /* ch -> Ch J Sh */
/*18*/ 0b111000, /* zh -> Ch J Sh */
/*19*/ 0b010000, /* wh_wb_ -> QW */
/*1A*/ 0b101110, /* a  -> AEI Ee */
/*1B*/ 0b101110, /* e  -> AEI Ee */
/*1C*/ 0b101110, /* i  -> AEI Ee */
/*1D*/ 0b010111, /* o  -> O */
/*1E*/ 0b101110, /* u  -> AEI Ee */
/*1F*/ 0b101110, /* A  -> AEI Ee */
/*20*/ 0b101110, /* E  -> AEI Ee */
/*21*/ 0b101110, /* I  -> AEI Ee */
/*22*/ 0b010111, /* O  -> O */
/*23*/ 0b010000, /* U  -> QW */
/*24*/ 0b010111, /* oo -> O */
/*25*/ 0b010111, /* OO -> O */
/*26*/ 0b101110, /* ow -> AEI Ee (first) */
/*27*/ 0b010111, /* oy -> O (first) */
/*28*/ 0b101110, /* ar -> AEI Ee (first) */
/*29*/ 0b101110, /* Ar -> AEI Ee (first) */
/*2A*/ 0b101110, /* ir -> AEI Ee (first) */
/*2B*/ 0b010111, /* or -> O (first) */
/*2C*/ 0b101110, /* ur -> AEI Ee (first) */
};

static const uint8_t led2[0x2D] PROGMEM = {
/*00*/ 0,
/*01*/ 0b111000, /* b */
/*02*/ 0b101110, /* d */
/*03*/ 0b111000, /* f */
/*04*/ 0b101110, /* g */
/*05*/ 0b101110, /* h */
/*06*/ 0b111000, /* j */
/*07*/ 0b101110, /* k */
/*08*/ 0b111110, /* l */
/*09*/ 0b111000, /* m */
/*0A*/ 0b101110, /* n */
/*0B*/ 0b111000, /* p */
/*0C*/ 0b010110, /* r */
/*0D*/ 0b101110, /* s */
/*0E*/ 0b101110, /* t */
/*0F*/ 0b111000, /* v */
/*10*/ 0b010000, /* w */
/*11*/ 0b101110, /* y */
/*12*/ 0b101110, /* z */
/*13*/ 0b111110, /* th_nv_ */
/*14*/ 0b111110, /* th_v_ */
/*15*/ 0b101110, /* ng */
/*16*/ 0b111000, /* sh */
/*17*/ 0b111000, /* ch */
/*18*/ 0b111000, /* zh */
/*19*/ 0b010000, /* wh_wb_ */
/*1A*/ 0b101110, /* a */
/*1B*/ 0b101110, /* e */
/*1C*/ 0b101110, /* i */
/*1D*/ 0b010111, /* o */
/*1E*/ 0b101110, /* u */
/*1F*/ 0b101110, /* A */
/*20*/ 0b101110, /* E */
/*21*/ 0b101110, /* I */
/*22*/ 0b010111, /* O */
/*23*/ 0b010000, /* U */
/*24*/ 0b010111, /* oo */
/*25*/ 0b010111, /* OO */
/*26*/ 0b010111, /* ow -> O (second) */
/*27*/ 0b101110, /* oy -> AEI Ee (second) */
/*28*/ 0b010110, /* ar -> R (second) */
/*29*/ 0b010110, /* Ar -> R (second) */
/*2A*/ 0b010110, /* ir -> R (second) */
/*2B*/ 0b010110, /* or -> R (second) */
/*2C*/ 0b010110, /* ur -> R (second) */
};

static inline bool isDiphth(uint8_t c){
  return (c >= 0x26 && c <= 0x2C);
}

// AVR Timer1-based half-time switch for diphthongs
#ifdef __AVR__
#include <avr/interrupt.h>
static volatile bool timerActive = false;
static volatile uint8_t pendingSecond = 0;

ISR(TIMER1_COMPA_vect){
  if(timerActive){
    uint8_t bits = pendingSecond;
    applyPattern(bits);
    // Run once
    timerActive = false;
    // Stop timer interrupts until next diphthong
    TIMSK1 &= ~(1 << OCIE1A);
  }
}

static void scheduleHalfSwitch(uint16_t ms, uint8_t secondBits){
  // Set compare match at ms milliseconds from now
  pendingSecond = secondBits;
  timerActive = true;

  // Configure Timer1 CTC with prescaler 64 on 16MHz => 250kHz tick => 1ms = 250 ticks
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A  = (uint16_t)(ms * 250UL);
  TCCR1B |= (1 << WGM12); // CTC
  TCCR1B |= (1 << CS11) | (1 << CS10); // prescaler 64
  TIMSK1 |= (1 << OCIE1A); // enable compare A
}
#endif

void Mouth::setup(){
  pinMode(DATA1_PIN, OUTPUT);
  pinMode(DATA2_PIN, OUTPUT);
  pinMode(DATA3_PIN, OUTPUT);
  pinMode(DATA4_PIN, OUTPUT);
  pinMode(DATA5_PIN, OUTPUT);
  pinMode(DATA6_PIN, OUTPUT);
  clearPins();
}

void Mouth::beginForPhoneme(uint8_t hexCode){
  if(hexCode > 0x2C) { clearPins(); return; }
  uint8_t b1 = pgm_read_byte(&led1[hexCode]);
  uint8_t b2 = pgm_read_byte(&led2[hexCode]);
  applyPattern(b1);

#ifdef __AVR__
  if(isDiphth(hexCode)){
    scheduleHalfSwitch(MOUTH_DIPH_HALF_MS, b2);
  } else {
    // make sure timer won't accidentally fire from previous phone
    TIMSK1 &= ~(1 << OCIE1A);
  }
#else
  // Non-AVR fallback: no timed mid-phoneme switch available.
  // We at least show the first pattern; the main loop will clear after playback.
  (void)b2;
#endif
}

void Mouth::endForPhoneme(){
#ifdef __AVR__
  // Disable any pending switch
  TIMSK1 &= ~(1 << OCIE1A);
  // Let the second-half pattern remain visible until we clear here:
#endif
  clearPins();
}