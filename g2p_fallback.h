#pragma once
#include <Arduino.h>

static bool isVowel(char c){
  c |= 32;
  return c=='a'||c=='e'||c=='i'||c=='o'||c=='u';
}

// NEW: helper to detect consonants (letters that are not vowels)
static bool isConsonant(char c){
  c |= 32;
  return (c >= 'a' && c <= 'z') && !isVowel(c);
}

// NEW: helper to detect word boundaries (space/punctuation/start/end)

// Treat common separators as word boundaries (incl. underscore)
static bool isBoundary(char c){
  return c==0 || c==' ' ;


}

// Emit a phoneme name (with space if needed)
static void emitName(const char* name, String& out){
  if(out.length()) out += ' ';
  out += name;
}

// --- Additional recognized phoneme names (no hex code):
// ai, au, ei, er, ir, ou, schwa, ur2
// These are recognized and emitted as names, but do not map to byte codes.

static String g2pFallbackWordNames(const String& inWord){
  String w = inWord; w.toLowerCase();
  const int N = w.length();
  String out; out.reserve(N*3);
  auto at = [&](int i)->char{ return (i>=0 && i<N)? w[i] : 0; };

  // Fast-paths for common pronoun/short forms
  if (N == 1 && w[0] == 'i') { emitName("I", out); return out; } // "i"
  if (N == 3 && w[0]=='i' && w[1]=='\'' && w[2]=='m'){ emitName("I", out); emitName("m", out); return out; } // "i'm"
  if (N == 2 && w[0]=='i' && w[1]=='m'){ emitName("I", out); emitName("m", out); return out; } // "im"

  int i=0;
  while(i<N){
    char c = at(i), n = at(i+1), t = at(i+2);

    while (c && c == n && isConsonant(c)) {
      i += 1;
      c = at(i); n = at(i+1); t = at(i+2);
    }

    // wr -> r (word start)
    if(i==0 && c=='w' && n=='r'){ emitName("r", out); i+=2; continue; }
    // wh (word start) -> whwb
    if(i==0 && c=='w' && n=='h'){ emitName("whwb", out); i+=2; continue; }
    // ck -> k
    if(c=='c' && n=='k'){ emitName("k", out); i+=2; continue; }
    // ng
    if(c=='n' && n=='g'){ emitName("ng", out); i+=2; continue; }
    // ch, sh
    if(c=='c' && n=='h'){ emitName("ch", out); i+=2; continue; }
    if(c=='s' && n=='h'){ emitName("sh", out); i+=2; continue; }
    // sion/tion
    if(c=='s' && n=='i' && t=='o' && at(i+3)=='n'){ emitName("zh", out); emitName("n", out); i+=4; continue; }
    if(c=='t' && n=='i' && t=='o' && at(i+3)=='n'){ emitName("ch", out); emitName("n", out); i+=4; continue; }
    // th (default unvoiced)
    if(c=='t' && n=='h'){ emitName("thnv", out); i+=2; continue; }
    // qu -> k w
    if(c=='q' && n=='u'){ emitName("k", out); emitName("w", out); i+=2; continue; }
    // x -> k s
    if(c=='x'){ emitName("k", out); emitName("s", out); i+=1; continue; }
    // igh -> I
    if(c=='i' && n=='g' && t=='h'){ emitName("I", out); i+=3; continue; }
    // oo
    if(c=='o' && n=='o'){
      char nn = at(i+2);
      if(nn=='k' || nn=='d' || nn=='t') emitName("oo", out);
      else emitName("OO", out);
      i+=2; continue;
    }
    // ow, ou -> ow
    if(c=='o' && n=='w'){ emitName("ow", out); i+=2; continue; }
    if(c=='o' && n=='u'){ emitName("ow", out); i+=2; continue; }
    // oy/oi -> oy
    if((c=='o' && n=='y') || (c=='o' && n=='i')){ emitName("oy", out); i+=2; continue; }
    // ar/or/ir/ur/er
    if(c=='a' && n=='r'){ emitName("ar", out); i+=2; continue; }
    if(c=='o' && n=='r'){ emitName("or", out); i+=2; continue; }
    if(c=='i' && n=='r'){ emitName("ir", out); i+=2; continue; }
    if(c=='u' && n=='r'){ emitName("ur", out); i+=2; continue; }
    if(c=='e' && n=='r'){ emitName("er", out); i+=2; continue; }
    if(c=='a' && n=='i'){ emitName("ai", out); i+=2; continue; }
    if(c=='a' && n=='u'){ emitName("au", out); i+=2; continue; }
    if(c=='e' && n=='i'){ emitName("ei", out); i+=2; continue; }
    if(c=='o' && n=='u'){ emitName("ou", out); i+=2; continue; }
    if(at(i+2)=='2') { emitName("ur2", out); i+=3; continue; }
    // ee/ea -> E
    if((c=='e' && n=='e') || (c=='e' && n=='a')){ emitName("E", out); i+=2; continue; }
    // ai/ay -> A
    if((c=='a' && n=='i') || (c=='a' && n=='y')){ emitName("A", out); i+=2; continue; }
    // oa -> O
    if(c=='o' && n=='a'){ emitName("O", out); i+=2; continue; }
    // ue at end -> OO
    if(c=='u' && n=='e' && i+2==N){ emitName("OO", out); i+=2; continue; }

    // final silent e (only VCe pattern)
    if(i==N-1 && c=='e' && N>=3){
      char p1 = at(N-2), p2 = at(N-3);
      if(!isVowel(p1) && isVowel(p2)){ /* skip */ i+=1; continue; }
    }

    // vowels
    if(isVowel(c)){
      // VCe -> long
      if(i+2<N && !isVowel(n) && at(i+2)=='e' && (i+3==N)){
        switch(c){
          case 'a': emitName("A", out); break;
          case 'e': emitName("E", out); break;
          case 'i': emitName("I", out); break;
          case 'o': emitName("O", out); break;
          case 'u': emitName("U", out); break;
        }
        i+=1; continue;
      }
      // schwa (unstressed vowel, e.g. 'sofa', 'about')
      if(c=='a' && (n=='b'||n=='l'||n=='t'||n=='v'||n=='d'||n=='r')){
        emitName("schwa", out); i+=1; continue;
      }
      // short
      char buf[2] = { (char)c, 0 };
      emitName(buf, out);
      i+=1; continue;
    }

    // y
    if(c=='y'){
      if(i==0 && isVowel(n)) emitName("y", out);
      else emitName("i", out);
      i+=1; continue;
    }

    // c soft
    if(c=='c'){
      if(n=='e'||n=='i'||n=='y') emitName("s", out);
      else emitName("k", out);
      i+=1; continue;
    }

    // g soft
    if(c=='g'){
      if(n=='e'||n=='i'||n=='y') emitName("j", out);
      else emitName("g", out);
      i+=1; continue;
    }

    // default consonants
    switch(c){
      case 'b': emitName("b", out); break;
      case 'd': emitName("d", out); break;
      case 'f': emitName("f", out); break;
      case 'h': emitName("h", out); break;
      case 'j': emitName("j", out); break;
      case 'k': emitName("k", out); break;
      case 'l': emitName("l", out); break;
      case 'm': emitName("m", out); break;
      case 'n': emitName("n", out); break;
      case 'p': emitName("p", out); break;
      case 'r': emitName("r", out); break;
      case 's': emitName("s", out); break;
      case 't': emitName("t", out); break;
      case 'v': emitName("v", out); break;
      case 'w': emitName("w", out); break;
      case 'z': emitName("z", out); break;
      default: break;
    }
    i+=1;
  }
  return out;
}
