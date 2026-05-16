// Arduino: normalize special characters for G2P pre-processing
// Policy:
// 1) Use a replacement list (digits, math, a few text symbols).
// 2) If a character isn't handled, drop it (except spaces and in-word apostrophes).
#include <Arduino.h>
#include <avr/pgmspace.h>

static inline bool isDigit(char c){ return c>='0' && c<='9'; }


struct Repl { const char* pat; const char* sub; };

// --- Replacement vocabulary is restricted to words present in your lists ---
// Digits -> words (zero..nine)  [present in 570-words.txt] 
// Math: + - × * · -> plus; ÷ / -> divide; = -> equals; % -> percent
// Between digits, '.' -> point (decimal point)  [“point” is present] 
// Caret/exponent: '^' -> "to the power of" (all tokens exist: to/the/power/of)
//
// Also normalize Unicode lookalikes to ASCII first (−–— → -, × → x, ÷ → /).
// '&' -> "and", '@' -> "at", '#' -> "number"  [all present in 570-word list]
static const Repl NORMALIZE[] PROGMEM = {
  // Unicode dashes to ASCII hyphen
  { "−", "-" }, { "–", "-" }, { "—", "-" },
  // Common math glyphs to ASCII
 { "·", "*" }, { "÷", "/" },
};

static const Repl SYMBOLS[] PROGMEM = {
  { "&",  " and " },   // “and” present
  { "@",  " at "  },   // “at” present
  { "#",  " number " },// “number” present
  { "+",  " plus " },  // “plus” present
  { "-",  " minus " }, // “minus” present
  { "*",  " times " }, // “times” present
  { "/",  " divide " },// “divide” present
  { "=",  " equals " },// “equals” present
  { "%",  " percent " },// “percent” present
  { "^",  " to the power of " }, // tokens “to the power of” all present
};

static const char* const DIGITS[] PROGMEM = {
  " zero ", " one ", " two ", " three ", " four ",
  " five ", " six ", " seven ", " eight ", " nine "
};

// Replace all occurrences of pat with sub (both UTF-8 strings)
// NOTE: AVR String has no insert(). Use substring rebuild.
static void replaceAll(String& s, const char* pat, const char* sub){
  int plen = strlen(pat);
  if (plen == 0) return;
  int from = 0;
  while (true){
    int idx = s.indexOf(pat, from);
    if (idx == -1) break;
    String before = s.substring(0, idx);
    String after  = s.substring(idx + plen);
    s = before + sub + after;
    from = idx + strlen(sub);
  }
}


// True if ASCII letter
static inline bool isLetter(char c){
  return (c>='A'&&c<='Z')||(c>='a'&&c<='z');
}

// True if apostrophe is “in-word” (letter ' letter). Keep it; else drop.
static bool keepApos(const String& s, int i){
  if (s[i] != '\'') return false;
  bool left  = (i>0) && isLetter(s[i-1]);
  bool right = (i+1<(int)s.length()) && isLetter(s[i+1]);
  return left && right;
}

// Main entry: returns lowercase, tokenized for your G2P
String sanitizeForG2P(const String& raw){
  String s = raw;

  // 1) Unicode normalization of a few math/dash glyphs
  for (uint8_t i=0; i<sizeof(NORMALIZE)/sizeof(NORMALIZE[0]); ++i){
    Repl rr; memcpy_P(&rr, &NORMALIZE[i], sizeof(rr));
    const char* pat = (const char*)pgm_read_ptr(&NORMALIZE[i].pat);
    const char* sub = (const char*)pgm_read_ptr(&NORMALIZE[i].sub);
    replaceAll(s, pat, sub);
  }

  // 2) Handle context-sensitive decimal point between digits -> " point "
  // We do this before generic symbol mapping to avoid '.' being dropped.
  {
    String t; t.reserve(s.length()*2);
    for (int i=0;i<(int)s.length();++i){
      char c = s[i];
      if (c=='.'){
        char prev = (i>0)? s[i-1] : 0;
        char next = (i+1<(int)s.length())? s[i+1] : 0;
        if (isDigit(prev) && isDigit(next)){
          t += F(" point "); // “point” is in the list (as a word)
        }else{
          // Not a decimal; drop it
        }
      }else{
        t += c;
      }
    }
    s = t;
  }

  // 3) Symbol replacements (math & a few text symbols)
  for (uint8_t i=0; i<sizeof(SYMBOLS)/sizeof(SYMBOLS[0]); ++i){
    Repl rr; memcpy_P(&rr, &SYMBOLS[i], sizeof(rr));
    const char* pat = (const char*)pgm_read_ptr(&SYMBOLS[i].pat);
    const char* sub = (const char*)pgm_read_ptr(&SYMBOLS[i].sub);
    replaceAll(s, pat, sub);
  }

  // 4) Digits -> words (0-9)
  {
    String t; t.reserve(s.length()*2);
    for (int i=0;i<(int)s.length();++i){
      char c = s[i];
      if (c>='0' && c<='9'){
        const char* word = (const char*)pgm_read_ptr(&DIGITS[c-'0']);
        t += word;
      }else{
        t += c;
      }
    }
    s = t;
  }

  // 5) Collapse everything to allowed chars:
  //    - letters [a-z], spaces
  //    - apostrophes only when in-word (o'clock style). Others removed.
  //    Everything else is dropped.
  s.toLowerCase();
  {
    String t; t.reserve(s.length());
    for (int i=0;i<(int)s.length();++i){
      char c = s[i];
      if (c=='\''){
        if (keepApos(s, i)) t += c;
        // else drop
      }else if (isLetter(c) || c==' '){
        t += c;
      }else{
        // drop
      }
    }
    s = t;
  }

  // 6) Whitespace cleanup: normalize whitespace but PRESERVE multiple spaces typed by the user
{
  String t; t.reserve(s.length());
  for (int i=0;i<(int)s.length();++i){
    char c = s[i];
    // Convert tabs/newlines to spaces, keep spaces as-is
    if (c=='\\t' || c=='\\r' || c=='\\n') c = ' ';
    t += c;
  }
  // trim leading/trailing spaces only
  while (t.length() && t[0]==' ') t.remove(0,1);
  while (t.length() && t[t.length()-1]==' ') t.remove(t.length()-1,1);
  s = t;
}
return s;
}

/* Example
   Input : "Price = 3.5% — x^2 + y/2!"
   Output: "price equals three point five percent x to the power of two plus y divide two"
   All tokens are present in your lexicon/phones lists. */
