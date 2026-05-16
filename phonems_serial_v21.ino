
/*
  phonems_serial_v10_Robot_Mouth_eyes.ino
  Goal: Whatever phoneme sequence we print to Serial is also spoken via Talkie.

  - Uses 570-word byte-coded lexicon (lexicon.cpp/.h)
  - Falls back to simple G2P (g2p_fallback.h) when a word isn't in the lexicon
  - Normalizes symbols/digits to words (sanitize.h)
  - Maps 44 phoneme byte codes (0x01..0x2C) to LPC frames in Talkie_vocab_PH
  - Accepts three input styles over Serial:
      (1) Plain text -> sanitized -> lexicon/fallback -> phones
      (2) Explicit phoneme names (space-separated), e.g. "t a t a"
      (3) Hex byte codes, e.g. "1A 0E 2C" or "0x1A 0x0E 0x2C"

  Notes:
    - Prints phoneme names with spaces; prints "_" between words.
    - Speaks exactly what it prints (same sequence of byte codes).
*/

#include <Arduino.h>
    
    // ----------- Serial input mode -----------
    enum SerialMode : uint8_t { MODE_WORD=0, MODE_PH=1, MODE_HEX=2 };
    static SerialMode g_mode = MODE_WORD;
    static const __FlashStringHelper* modeName(SerialMode m){
      switch(m){
        case MODE_WORD: return F("WORD");
        case MODE_PH:   return F("PHONEME");
        case MODE_HEX:  return F("HEX");
      }
      return F("?");
    }
    
#include <avr/pgmspace.h>
#include <Talkie.h>

#include "RoboEyes.h"
#include "vocab_PH7.h"
#include "lexicon_min.h"
#include "g2p_fallback.h"
#include "sanitize.h"


/*** Prototypes for serial mode helpers (so loop() can call them) ***/
static String trimLower(const String& s);
static String compact(const String& s);
static bool   maybeHandleModeCommand(const String& rawLine);

#include "robot_mouth.h"

// RoboEyes instance
RoboEyes RoboEyesInstance;

// ---------- Mapping: 44 phoneme byte codes ----------
// codeToName: maps byte code to phoneme name. For non-coded phonemes (ai, au, ei, er, ir, ou, schwa, ur2), these are not mapped here but are recognized in PH mode.
static const char* codeToName(uint8_t c){
  switch(c){
    case 0x01: return "b";
    case 0x02: return "d";
    case 0x03: return "f";
    case 0x04: return "g";
    case 0x05: return "h";
    case 0x06: return "j";
    case 0x07: return "k";
    case 0x08: return "l";
    case 0x09: return "m";
    case 0x0A: return "n";
    case 0x0B: return "p";
    case 0x0C: return "r";
    case 0x0D: return "s";
    case 0x0E: return "t";
    case 0x0F: return "v";
    case 0x10: return "w";
    case 0x11: return "y";
    case 0x12: return "z";
    case 0x13: return "thnv";
    case 0x14: return "thv";
    case 0x15: return "ng";
    case 0x16: return "sh";
    case 0x17: return "ch";
    case 0x18: return "zh";
    case 0x19: return "whwb";
    case 0x1A: return "a";
    case 0x1B: return "e";
    case 0x1C: return "i";
    case 0x1D: return "o";
    case 0x1E: return "u";
    case 0x1F: return "A";
    case 0x20: return "E";
    case 0x21: return "I";
    case 0x22: return "O";
    case 0x23: return "U";
    case 0x24: return "oo";
    case 0x25: return "OO";
    case 0x26: return "ow";
    case 0x27: return "oy";
    case 0x28: return "ar";
    case 0x29: return "Ar";
    case 0x2A: return "ir";
    case 0x2B: return "or";
    case 0x2C: return "ur";
    case 0x2D: return "ai";
    case 0x2E: return "au";
    case 0x2F: return "ei";
    case 0x30: return "er";
    case 0x31: return "ir2";
    case 0x32: return "ou";
    case 0x33: return "schwa";
    case 0x34: return "ur2";
  }
  return "?";
}

// --- Additional recognized phoneme names (no hex code):
// ai, au, ei, er, ir, ou, schwa, ur2
// These are accepted in PH mode and printed, but do not map to byte codes or audio.

// map fallback phoneme name -> code
// nameToCode: maps phoneme name to byte code. For non-coded phonemes (ai, au, ei, er, ir, ou, schwa, ur2), returns false but can be recognized in PH mode.
static bool nameToCode(const String& s, uint8_t &out){
  // Expect tokens exactly like g2p_fallback.h emits (case sensitive for long vowels)
  if(s=="b"){ out=0x01; return true; }
  if(s=="d"){ out=0x02; return true; }
  if(s=="f"){ out=0x03; return true; }
  if(s=="g"){ out=0x04; return true; }
  if(s=="h"){ out=0x05; return true; }
  if(s=="j"){ out=0x06; return true; }
  if(s=="k"){ out=0x07; return true; }
  if(s=="l"){ out=0x08; return true; }
  if(s=="m"){ out=0x09; return true; }
  if(s=="n"){ out=0x0A; return true; }
  if(s=="p"){ out=0x0B; return true; }
  if(s=="r"){ out=0x0C; return true; }
  if(s=="s"){ out=0x0D; return true; }
  if(s=="t"){ out=0x0E; return true; }
  if(s=="v"){ out=0x0F; return true; }
  if(s=="w"){ out=0x10; return true; }
  if(s=="y"){ out=0x11; return true; }
  if(s=="z"){ out=0x12; return true; }
  if(s=="thnv"){ out=0x13; return true; }
  if(s=="thv"){ out=0x14; return true; }
  if(s=="ng"){ out=0x15; return true; }
  if(s=="sh"){ out=0x16; return true; }
  if(s=="ch"){ out=0x17; return true; }
  if(s=="zh"){ out=0x18; return true; }
  if(s=="whwb"){ out=0x19; return true; }
  if(s=="a"){ out=0x1A; return true; }
  if(s=="e"){ out=0x1B; return true; }
  if(s=="i"){ out=0x1C; return true; }
  if(s=="o"){ out=0x1D; return true; }
  if(s=="u"){ out=0x1E; return true; }
  if(s=="A"){ out=0x1F; return true; }
  if(s=="E"){ out=0x20; return true; }
  if(s=="I"){ out=0x21; return true; }
  if(s=="O"){ out=0x22; return true; }
  if(s=="U"){ out=0x23; return true; }
  if(s=="oo"){ out=0x24; return true; }
  if(s=="OO"){ out=0x25; return true; }
  if(s=="ow"){ out=0x26; return true; }
  if(s=="oy"){ out=0x27; return true; }
  if(s=="ar"){ out=0x28; return true; }
  if(s=="Ar"){ out=0x29; return true; }
  if(s=="ir"){ out=0x2A; return true; }
  if(s=="or"){ out=0x2B; return true; }
  if(s=="ur"){ out=0x2C; return true; }
  if(s=="ai"){ out=0x2D; return true; }
  if(s=="au"){ out=0x2E; return true; }
  if(s=="ei"){ out=0x2F; return true; }
  if(s=="er"){ out=0x30; return true; }
  if(s=="ir2"){ out=0x31; return true; }
  if(s=="ou"){ out=0x32; return true; }
  if(s=="schwa"){ out=0x33; return true; }
  if(s=="ur2"){ out=0x34; return true; }
  return false;
}

// Code -> LPC audio pointer (Talkie vocab)
static const uint8_t* codeToAudio(uint8_t c){
  switch(c){
    case 0x01: return p_01_b;
    case 0x02: return p_02_d;
    case 0x03: return p_03_f;
    case 0x04: return p_04_g;
    case 0x05: return p_05_h;
    case 0x06: return p_06_j;
    case 0x07: return p_07_k;
    case 0x08: return p_08_l;
    case 0x09: return p_09_m;
    case 0x0A: return p_10_n;
    case 0x0B: return p_11_p;
    case 0x0C: return p_12_r;
    case 0x0D: return p_13_s;
    case 0x0E: return p_14_t;
    case 0x0F: return p_15_v;
    case 0x10: return p_16_w;
    case 0x11: return p_17_y;
    case 0x12: return p_18_z;
    case 0x13: return p_19_thnv;
    case 0x14: return p_20_thv;
    case 0x15: return p_21_ng;
    case 0x16: return p_22_sh;
    case 0x17: return p_23_ch;
    case 0x18: return p_24_zh;
    case 0x19: return p_25_whwb;
    case 0x1A: return p_26_a;
    case 0x1B: return p_27_e;
    case 0x1C: return p_28_i;
    case 0x1D: return p_29_o;
    case 0x1E: return p_30_u;
    case 0x1F: return p_31_A;
    case 0x20: return p_32_E;
    case 0x21: return p_33_I;
    case 0x22: return p_34_O;
    case 0x23: return p_35_U;
    case 0x24: return p_36_oo;
    case 0x25: return p_37_OO;
    case 0x26: return p_38_ow;
    case 0x27: return p_39_oy;
    case 0x28: return p_40_ar;
    case 0x29: return p_41_Ar;
    case 0x2A: return p_42_ir;
    case 0x2B: return p_43_or;
    case 0x2C: return p_44_ur;
    case 0x2D: return p_45_ai;
    case 0x2E: return p_46_au;
    case 0x2F: return p_47_ei;
    case 0x30: return p_48_er;
    case 0x31: return p_49_ir;
    case 0x32: return p_50_ou;
    case 0x33: return p_51_schwa;
    case 0x34: return p_52_ur2;
  }
  return nullptr;
}

Talkie voice;

// --- Word gap (base delay between words, multiplied by number of spaces) ---
static uint16_t g_wordGapMs = 120; // tweak to taste


// ----------- Small helpers -----------
static inline bool isHexDigit(char c){
  return (c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F');
}

static int hexVal(char c){
  if(c>='0'&&c<='9') return c-'0';
  if(c>='a'&&c<='f') return 10 + (c-'a');
  if(c>='A'&&c<='F') return 10 + (c-'A');
  return -1;
}

// Parse tokens like "1A" or "0x1A"
static bool parseHexToken(const String& tok, uint8_t& out){
  int i=0, n=tok.length();
  if(n>=3 && tok[0]=='0' && (tok[1]=='x'||tok[1]=='X')) i=2;
  if(i+2>n) return false;
  int hi = hexVal(tok[i]);
  int lo = hexVal(tok[i+1]);
  if(hi<0 || lo<0) return false;
  out = (uint8_t)((hi<<4)|lo);
  return true;
}

static void speakCodes(const uint8_t* buf, uint8_t len){
  for(uint8_t i=0;i<len;i++){
    uint8_t code = buf[i];
    // Begin mouth for this phoneme (handles diphthongs 0x26..0x2C internally)
    Mouth::beginForPhoneme(code);
    const uint8_t* a = codeToAudio(code);
    if(a) {
      voice.sayQ(a);
    }
    // The delay is no longer needed as sayQ is non-blocking
  }
  // Wait for the queue to finish for this word/sequence
  while(voice.isTalking()) {
    // You can add other non-blocking tasks here if needed
    delay(1);
  }
  Mouth::endForPhoneme();
}


static void printCodes(const uint8_t* buf, uint8_t len){
  for(uint8_t i=0;i<len;i++){
    if(i) Serial.write(' ');
    Serial.print(codeToName(buf[i]));
  }
}

// Linear lexicon lookup (word in PROGMEM)
static bool lookupLex(const String& w, const uint8_t*& outPh, uint8_t& outLen){
  for (uint16_t i = 0; i < LEX_COUNT; ++i){
    // Read pointers/len from PROGMEM
    const char*    wp  = (const char*)   pgm_read_ptr(&LEX[i].w);
    const uint8_t* php = (const uint8_t*)pgm_read_ptr(&LEX[i].ph);
    uint8_t        len =                  pgm_read_byte(&LEX[i].len);

    // Copy word from flash to a RAM buffer for comparison
    char tmp[24];
    strncpy_P(tmp, wp, sizeof(tmp)-1);
    tmp[sizeof(tmp)-1] = '\0';

    if (w.equals(tmp)){
      outPh = php;
      outLen = len;
      return true;
    }
  }
  return false;
}

// Convert fallback phone-name string ("t a t") into byte codes
static uint8_t namesToCodes(const String& names, uint8_t* out, uint8_t maxOut){
  uint8_t nOut=0;
  int i=0, N=names.length();
  while(i<N){
    while(i<N && names[i]==' ') i++;
    if(i>=N) break;
    int j=i;
    while(j<N && names[j]!=' ') j++;
    String tok = names.substring(i,j);
    uint8_t code;
    if(nameToCode(tok, code)){
      if(nOut<maxOut) out[nOut++] = code;
    }
    i=j;
  }
  return nOut;
}

// Given a plain word, emit its byte codes into out (returns count)
static uint8_t encodeWordToCodes(const String& w, uint8_t* out, uint8_t maxOut){
  const uint8_t* ph; uint8_t len;
  if(lookupLex(w, ph, len)){
    // Read bytes from PROGMEM
    for(uint8_t i=0;i<len && i<maxOut;i++){
      out[i] = pgm_read_byte(ph + i);
    }
    return min(len, maxOut);
  }
  // Fallback G2P -> names -> codes
  String names = g2pFallbackWordNames(w);
  return namesToCodes(names, out, maxOut);
}

// ----------- Input handling -----------
static String readLine(){
  String s;
  while(Serial.available()){
    char c = Serial.read();
    if(c=='\r') continue;
    if(c=='\n') break;
    s += c;
    delay(1);
  }
    // ----------- Mode command parsing -----------
    
    
    

    
  return s;
}

static bool looksLikeHexLine(const String& s){
  if(!s.length()) return false;
  for (int i=0;i<(int)s.length();++i){
    char c = s[i];
    if (c==' '||c=='\t') continue;
    if (c=='0' && (i+1<(int)s.length()) && (s[i+1]=='x'||s[i+1]=='X')) { i++; continue; }
    if (!isHexDigit(c)) return false;
  }
  return true;
}

void setup(){
  RoboEyesInstance.start(12); // start RoboEyes Pin 12

  Serial.begin(115200);
  Serial.println(F("Ready. Default: WORD mode (plain words). Type [ph], [hex], or [word] + ENTER to switch (brackets required)."));
  Serial.println(F("• WORD example:    i am ready"));
  Serial.println(F("• PH example:      t a t a"));
  Serial.println(F("• HEX example:     1A 0E 2C   or 0x1A 0x0E 0x2C"));
  Mouth::setup();
}


    void loop(){
      RoboEyesInstance.tick();
    
      if(!Serial.available()){ delay(5); return; }
      String raw = readLine();
      if(!raw.length()) return;
    
      // Mode switching command?
      if (maybeHandleModeCommand(raw)){
        return;
      }
    
      // Dispatch by current mode
      if (g_mode == MODE_HEX){
      
// ----------- Mode command parsing -----------





  uint8_t codes[128]; uint8_t n=0;
        int i=0, N=raw.length();
        while(i<N){
          while(i<N && (raw[i]==' '||raw[i]=='\t')) i++;
          int j=i;
          while(j<N && raw[j]!=' ') j++;
          if(i<j){
            String tok = raw.substring(i,j);
            uint8_t val;
            if(parseHexToken(tok, val) && val>=0x01 && val<=0x2C){
              if(n<sizeof(codes)) codes[n++] = val;
            }
          }
          i=j;
        }
        if(n>0){
          printCodes(codes, n);
          Serial.println();
          speakCodes(codes, n);
          return;
        }else{
          Serial.println(F("[HEX] No valid hex byte pairs found."));
          return;
        }
      }
    
      if (g_mode == MODE_PH){
        uint8_t codes[128]; uint8_t n=0;
        int i=0, N=raw.length();
        while(i<N){
          while(i<N && (raw[i]==' '||raw[i]=='\t')) i++;
          int j=i;
          while(j<N && raw[j]!=' ') j++;
          if(i<j){
            String tok = raw.substring(i,j);
            uint8_t code1;
            if(nameToCode(tok, code1)){
              if(n<sizeof(codes)) codes[n++] = code1;
            }else{
              Serial.print(F("[PH] Unknown name: ")); Serial.println(tok);
            }
          }
          i=j;
        }
        if(n>0){
          printCodes(codes, n);
          Serial.println();
          speakCodes(codes, n);
        }
        return;
      }
    
      // MODE_WORD (default)
      {
  String clean = sanitizeForG2P(raw);
  bool firstWord=true;
  int i=0, N=clean.length();
  while(i<N){
    while(i<N && clean[i]==' ') i++;
    if(i>=N) break;
    int j=i;
    while(j<N && clean[j]!=' ') j++;
    String token = clean.substring(i,j);
    uint8_t tmp[32];
    uint8_t m=0;
    if(token.length()){
      m = encodeWordToCodes(token, tmp, sizeof(tmp));
    }
    int k=j, spaces=0;
    while(k<N && clean[k]==' '){ spaces++; k++; }
    if(m){
      if(!firstWord){ Serial.print(' '); Serial.print('_'); Serial.print(' '); }
      printCodes(tmp, m);
      speakCodes(tmp, m);
      firstWord=false;
    }
    if(spaces>0 && k<N){
      unsigned long gap = (unsigned long)g_wordGapMs * (unsigned long)spaces;
      delay(gap);
    }
    i = k;
  }
  Serial.println();
  return;
}
    }


/*** Serial mode helper definitions ***/
static String trimLower(const String& s){
  String t = s;
  while (t.length() && (t[0]==' '||t[0]=='\t'||t[0]=='\r'||t[0]=='\n')) t.remove(0,1);
  while (t.length() && (t[t.length()-1]==' '||t[t.length()-1]=='\t'||t[t.length()-1]=='\r'||t[t.length()-1]=='\n')) t.remove(t.length()-1,1);
  t.toLowerCase();
  return t;
}

static String compact(const String& s){
  String t; t.reserve(s.length());
  for (uint16_t i=0;i<s.length();++i){
    char c=s[i];
    if(c!=' ' && c!='\t' && c!='\r' && c!='\n') t+=c;
  }
  return t;
}

static bool maybeHandleModeCommand(const String& rawLine){
  String a = trimLower(rawLine);
  String b = compact(a);
  if (b=="[word]"){
    g_mode = MODE_WORD;
    Serial.print(F("[MODE] ")); Serial.println(modeName(g_mode));
    return true;
  }
  if (b=="[ph]"){
    g_mode = MODE_PH;
    Serial.print(F("[MODE] ")); Serial.println(modeName(g_mode));
    return true;
  }
  if (b=="[hex]"){
    g_mode = MODE_HEX;
    Serial.print(F("[MODE] ")); Serial.println(modeName(g_mode));
    return true;
  }
  return false;
}

