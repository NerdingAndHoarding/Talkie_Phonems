
#include <Arduino.h>
#include <avr/pgmspace.h>
#include "lexicon_min.h"

static const char word_0[] PROGMEM = "Wednesday";
static const uint8_t ph_0[] PROGMEM = { 0x10, 0x1B, 0x0A, 0x12, 0x1F };

static const char word_1[] PROGMEM = "again";
static const uint8_t ph_1[] PROGMEM = { 0x1E, 0x04, 0x1B, 0x0A };

static const char word_2[] PROGMEM = "against";
static const uint8_t ph_2[] PROGMEM = { 0x1E, 0x04, 0x1B, 0x0A, 0x0D, 0x0E };

static const char word_3[] PROGMEM = "answer";
static const uint8_t ph_3[] PROGMEM = { 0x1A, 0x0A, 0x0D, 0x2C };

static const char word_4[] PROGMEM = "ballet";
static const uint8_t ph_4[] PROGMEM = { 0x01, 0x1A, 0x08, 0x20 };

static const char word_5[] PROGMEM = "bough";
static const uint8_t ph_5[] PROGMEM = { 0x01, 0x26 };

static const char word_6[] PROGMEM = "buffet";
static const uint8_t ph_6[] PROGMEM = { 0x01, 0x1E, 0x03, 0x20 };

static const char word_7[] PROGMEM = "bury";
static const uint8_t ph_7[] PROGMEM = { 0x01, 0x1B, 0x0C, 0x1C };

static const char word_8[] PROGMEM = "business";
static const uint8_t ph_8[] PROGMEM = { 0x01, 0x1C, 0x12, 0x0A, 0x1C, 0x0D };

static const char word_9[] PROGMEM = "busy";
static const uint8_t ph_9[] PROGMEM = { 0x01, 0x1C, 0x12, 0x1C };

static const char word_10[] PROGMEM = "chef";
static const uint8_t ph_10[] PROGMEM = { 0x16, 0x1B, 0x03 };

static const char word_11[] PROGMEM = "choir";
static const uint8_t ph_11[] PROGMEM = { 0x07, 0x10, 0x21, 0x2C };

static const char word_12[] PROGMEM = "clothes";
static const uint8_t ph_12[] PROGMEM = { 0x07, 0x08, 0x22, 0x14, 0x12 };

static const char word_13[] PROGMEM = "colonel";
static const uint8_t ph_13[] PROGMEM = { 0x07, 0x2C, 0x0A, 0x1E, 0x08 };

static const char word_14[] PROGMEM = "cough";
static const uint8_t ph_14[] PROGMEM = { 0x07, 0x1D, 0x03 };

static const char word_15[] PROGMEM = "cupboard";
static const uint8_t ph_15[] PROGMEM = { 0x07, 0x1E, 0x01, 0x2C, 0x02 };

static const char word_16[] PROGMEM = "debt";
static const uint8_t ph_16[] PROGMEM = { 0x02, 0x1B, 0x0E };

static const char word_17[] PROGMEM = "does";
static const uint8_t ph_17[] PROGMEM = { 0x02, 0x1E, 0x12 };

static const char word_18[] PROGMEM = "done";
static const uint8_t ph_18[] PROGMEM = { 0x02, 0x1E, 0x0A };

static const char word_19[] PROGMEM = "either";
static const uint8_t ph_19[] PROGMEM = { 0x1B, 0x1C, 0x14, 0x2C };

static const char word_20[] PROGMEM = "father";
static const uint8_t ph_20[] PROGMEM = { 0x03, 0x1A, 0x14, 0x2C };

static const char word_21[] PROGMEM = "friend";
static const uint8_t ph_21[] PROGMEM = { 0x03, 0x0C, 0x1B, 0x0A, 0x02 };

static const char word_22[] PROGMEM = "ghost";
static const uint8_t ph_22[] PROGMEM = { 0x04, 0x1D, 0x0D, 0x0E };

static const char word_23[] PROGMEM = "give";
static const uint8_t ph_23[] PROGMEM = { 0x04, 0x1C, 0x0F };

static const char word_24[] PROGMEM = "have";
static const uint8_t ph_24[] PROGMEM = { 0x05, 0x1A, 0x0F };

static const char word_25[] PROGMEM = "honest";
static const uint8_t ph_25[] PROGMEM = { 0x1D, 0x0A, 0x1B, 0x0D, 0x0E };

static const char word_26[] PROGMEM = "hour";
static const uint8_t ph_26[] PROGMEM = { 0x26, 0x0C };

static const char word_27[] PROGMEM = "iron";
static const uint8_t ph_27[] PROGMEM = { 0x21, 0x2C, 0x0A };

static const char word_28[] PROGMEM = "island";
static const uint8_t ph_28[] PROGMEM = { 0x21, 0x08, 0x1A, 0x0A, 0x02 };

static const char word_29[] PROGMEM = "knife";
static const uint8_t ph_29[] PROGMEM = { 0x0A, 0x21, 0x03 };

static const char word_30[] PROGMEM = "knight";
static const uint8_t ph_30[] PROGMEM = { 0x0A, 0x21, 0x0E };

static const char word_31[] PROGMEM = "leopard";
static const uint8_t ph_31[] PROGMEM = { 0x08, 0x1B, 0x0B, 0x2C, 0x02 };

static const char word_32[] PROGMEM = "listen";
static const uint8_t ph_32[] PROGMEM = { 0x08, 0x1C, 0x0D, 0x0A };

static const char word_33[] PROGMEM = "live";
static const uint8_t ph_33[] PROGMEM = { 0x08, 0x1C, 0x0F };

static const char word_34[] PROGMEM = "love";
static const uint8_t ph_34[] PROGMEM = { 0x08, 0x1E, 0x0F };

static const char word_35[] PROGMEM = "mother";
static const uint8_t ph_35[] PROGMEM = { 0x09, 0x1D, 0x14, 0x2C };

static const char word_36[] PROGMEM = "move";
static const uint8_t ph_36[] PROGMEM = { 0x09, 0x25, 0x0F };

static const char word_37[] PROGMEM = "one";
static const uint8_t ph_37[] PROGMEM = { 0x10, 0x1E, 0x0A };

static const char word_38[] PROGMEM = "other";
static const uint8_t ph_38[] PROGMEM = { 0x1D, 0x14, 0x2C };

static const char word_39[] PROGMEM = "queue";
static const uint8_t ph_39[] PROGMEM = { 0x07, 0x11, 0x25 };

static const char word_40[] PROGMEM = "rough";
static const uint8_t ph_40[] PROGMEM = { 0x0C, 0x1E, 0x03 };

static const char word_41[] PROGMEM = "said";
static const uint8_t ph_41[] PROGMEM = { 0x0D, 0x1B, 0x02 };

static const char word_42[] PROGMEM = "salmon";
static const uint8_t ph_42[] PROGMEM = { 0x0D, 0x1A, 0x09, 0x1E, 0x0A };

static const char word_43[] PROGMEM = "says";
static const uint8_t ph_43[] PROGMEM = { 0x0D, 0x1B, 0x12 };

static const char word_44[] PROGMEM = "subtle";
static const uint8_t ph_44[] PROGMEM = { 0x0D, 0x1E, 0x0E, 0x1E, 0x08 };

static const char word_45[] PROGMEM = "sugar";
static const uint8_t ph_45[] PROGMEM = { 0x16, 0x1E, 0x04, 0x2C };

static const char word_46[] PROGMEM = "sword";
static const uint8_t ph_46[] PROGMEM = { 0x0D, 0x2B, 0x02 };

static const char word_47[] PROGMEM = "than";
static const uint8_t ph_47[] PROGMEM = { 0x14, 0x1A, 0x0A };

static const char word_48[] PROGMEM = "that";
static const uint8_t ph_48[] PROGMEM = { 0x14, 0x1A, 0x0E };

static const char word_49[] PROGMEM = "the";
static const uint8_t ph_49[] PROGMEM = { 0x14, 0x1B };

static const char word_50[] PROGMEM = "their";
static const uint8_t ph_50[] PROGMEM = { 0x14, 0x1B, 0x2A };

static const char word_51[] PROGMEM = "them";
static const uint8_t ph_51[] PROGMEM = { 0x14, 0x1B, 0x09 };

static const char word_52[] PROGMEM = "then";
static const uint8_t ph_52[] PROGMEM = { 0x14, 0x1B, 0x0A };

static const char word_53[] PROGMEM = "there";
static const uint8_t ph_53[] PROGMEM = { 0x14, 0x2C };

static const char word_54[] PROGMEM = "these";
static const uint8_t ph_54[] PROGMEM = { 0x14, 0x20, 0x0D };

static const char word_55[] PROGMEM = "this";
static const uint8_t ph_55[] PROGMEM = { 0x14, 0x1C, 0x0D };

static const char word_56[] PROGMEM = "those";
static const uint8_t ph_56[] PROGMEM = { 0x14, 0x22, 0x0D };

static const char word_57[] PROGMEM = "though";
static const uint8_t ph_57[] PROGMEM = { 0x14, 0x22 };

static const char word_58[] PROGMEM = "thought";
static const uint8_t ph_58[] PROGMEM = { 0x13, 0x22, 0x0E };

static const char word_59[] PROGMEM = "through";
static const uint8_t ph_59[] PROGMEM = { 0x13, 0x0C, 0x25 };

static const char word_60[] PROGMEM = "together";
static const uint8_t ph_60[] PROGMEM = { 0x0E, 0x1D, 0x06, 0x1B, 0x14, 0x2C };

static const char word_61[] PROGMEM = "two";
static const uint8_t ph_61[] PROGMEM = { 0x0E, 0x25 };

static const char word_62[] PROGMEM = "were";
static const uint8_t ph_62[] PROGMEM = { 0x10, 0x2C };

static const char word_63[] PROGMEM = "woman";
static const uint8_t ph_63[] PROGMEM = { 0x10, 0x1E, 0x09, 0x1E, 0x0A };

static const char word_64[] PROGMEM = "women";
static const uint8_t ph_64[] PROGMEM = { 0x10, 0x1C, 0x09, 0x1C, 0x0A };

static const char word_65[] PROGMEM = "yolk";
static const uint8_t ph_65[] PROGMEM = { 0x11, 0x22, 0x07 };

static const char word_66[] PROGMEM = "hello";
static const uint8_t ph_66[] PROGMEM = { 0x05, 0x1B, 0x08, 0x24 }; 

static const char word_67[] PROGMEM = "seven";
static const uint8_t ph_67[] PROGMEM = { 0x0D, 0x1B, 0x0F, 0x0A }; 

static const char word_68[] PROGMEM = "eye";
static const uint8_t ph_68[] PROGMEM = { 0x2D }; 

static const char word_69[] PROGMEM = "i";
static const uint8_t ph_69[] PROGMEM = { 0x2D }; 

static const char word_70[] PROGMEM = "you";
static const uint8_t ph_70[] PROGMEM = { 0x11, 0x25 }; 

static const char word_71[] PROGMEM = "four";
static const uint8_t ph_71[] PROGMEM = { 0x03, 0x2B};

static const char word_72[] PROGMEM = "eight";
static const uint8_t ph_72[] PROGMEM = {0x1C, 0x0E};

static const char word_73[] PROGMEM = "me";
static const uint8_t ph_73[] PROGMEM = {0x09, 0x20};

static const char word_74[] PROGMEM = "do";
static const uint8_t ph_74[] PROGMEM = {0x02, 0x25};

static const char word_75[] PROGMEM = "be";
static const uint8_t ph_75[] PROGMEM = {0x01, 0x20};


static const char word_76[] PROGMEM = "youre";
static const uint8_t ph_76[] PROGMEM = {0x11,0x2B};

static const char word_77[] PROGMEM = "your";
static const uint8_t ph_77[] PROGMEM = {0x11,0x2B}; 

static const char word_78[] PROGMEM = "baby";
static const uint8_t ph_78[] PROGMEM = {0x01, 0x1C, 0x01, 0x1C}; 

static const char word_79[] PROGMEM = "here";
static const uint8_t ph_79[] PROGMEM = {0x05, 0x1C, 0x0C}; 

static const char word_80[] PROGMEM = "hi";
static const uint8_t ph_80[] PROGMEM = {0x05, 0x21}; 

static const char word_81[] PROGMEM = "to";
static const uint8_t ph_81[] PROGMEM = {0x0E, 0x25}; 

static const char word_82[] PROGMEM = "so";
static const uint8_t ph_82[] PROGMEM = {0x0D, 0x22}; 

static const char word_83[] PROGMEM = "law";
static const uint8_t ph_83[] PROGMEM = {0x08, 0x1D}; 

static const char word_84[] PROGMEM = "new";
static const uint8_t ph_84[] PROGMEM = {0x0A, 0x11, 0x25}; 

static const char word_85[] PROGMEM = "news";
static const uint8_t ph_85[] PROGMEM = {0x0A, 0x11, 0x25, 0x0D};

static const char word_86[] PROGMEM = "he";
static const uint8_t ph_86[] PROGMEM = {0x05, 0x20}; 

static const char word_87[] PROGMEM = "no";
static const uint8_t ph_87[] PROGMEM = {0x0A, 0x22}; 

static const char word_88[] PROGMEM = "we";
static const uint8_t ph_88[] PROGMEM = {0x10, 0x20}; 

static const char word_89[] PROGMEM = "dead";
static const uint8_t ph_89[] PROGMEM = {0x02, 0x1B, 0x02}; 

// G2P exception: "said" (pronounced /s/ /e/ /d/)
static const char word_90[] PROGMEM = "said";
static const uint8_t ph_90[] PROGMEM = { 0x0D, 0x1B, 0x02 }; // s e d

// G2P exception: "enough" (pronounced /i/ /n/ /u/ /f/)
static const char word_91[] PROGMEM = "enough";
static const uint8_t ph_91[] PROGMEM = { 0x1C, 0x0A, 0x1E, 0x03 }; // i n u f

// G2P exception: "build" (pronounced /b/ /i/ /l/ /d/)
static const char word_92[] PROGMEM = "build";
static const uint8_t ph_92[] PROGMEM = { 0x01, 0x1C, 0x08, 0x02 }; // b i l d

// G2P exception: "cat" (pronounced /k/ /a/ /t/)
static const char word_93[] PROGMEM = "cat";
static const uint8_t ph_93[] PROGMEM = { 0x07, 0x1A, 0x0E }; // k a t

// G2P exception: "hat" (pronounced /h/ /a/ /t/)
static const char word_94[] PROGMEM = "hat";
static const uint8_t ph_94[] PROGMEM = { 0x05, 0x1A, 0x0E }; // h a t

// G2P exception: "my" (pronounced /m/ /ai/)
static const char word_95[] PROGMEM = "my";
static const uint8_t ph_95[] PROGMEM = { 0x09, 0x2D }; // m ai

// G2P exception: "light" (pronounced /l/ /ai/ /t/)
static const char word_96[] PROGMEM = "light";
static const uint8_t ph_96[] PROGMEM = { 0x08, 0x2D, 0x0E }; // l ai t

// G2P exception: "bar" (pronounced /b/ /ar/)
static const char word_97[] PROGMEM = "bar";
static const uint8_t ph_97[] PROGMEM = { 0x01, 0x28 }; // b ar

// G2P exception: "card" (pronounced /k/ /ar/ /d/)
static const char word_98[] PROGMEM = "card";
static const uint8_t ph_98[] PROGMEM = { 0x07, 0x28, 0x02 }; // k ar d

// G2P exception: "star" (pronounced /s/ /t/ /ar/)
static const char word_99[] PROGMEM = "star";
static const uint8_t ph_99[] PROGMEM = { 0x0D, 0x0E, 0x28 }; // s t ar

// G2P exception: "park" (pronounced /p/ /ar/ /k/)
static const char word_100[] PROGMEM = "park";
static const uint8_t ph_100[] PROGMEM = { 0x0B, 0x28, 0x07 }; // p ar k

// G2P exception: "house" (pronounced /h/ /au/ /s/)
static const char word_101[] PROGMEM = "house";
static const uint8_t ph_101[] PROGMEM = { 0x05, 0x26, 0x0D }; // h au s

// G2P exception: "cow" (pronounced /k/ /au/)
static const char word_102[] PROGMEM = "cow";
static const uint8_t ph_102[] PROGMEM = { 0x07, 0x26 }; // k au

// G2P exception: "bat" (pronounced /b/ /a/ /t/)
static const char word_103[] PROGMEM = "bat";
static const uint8_t ph_103[] PROGMEM = { 0x01, 0x1A, 0x0E }; // b a t

// G2P exception: "cab" (pronounced /k/ /a/ /b/)
static const char word_104[] PROGMEM = "cab";
static const uint8_t ph_104[] PROGMEM = { 0x07, 0x1A, 0x01 }; // k a b

// G2P exception: "chair" (pronounced /ch/ /ai/ /r/)
static const char word_105[] PROGMEM = "chair";
static const uint8_t ph_105[] PROGMEM = { 0x17, 0x2D, 0x0C }; // ch ai r

// G2P exception: "chop" (pronounced /ch/ /o/ /p/)
static const char word_106[] PROGMEM = "chop";
static const uint8_t ph_106[] PROGMEM = { 0x17, 0x1D, 0x0B }; // ch o p

// G2P exception: "dog" (pronounced /d/ /o/ /g/)
static const char word_107[] PROGMEM = "dog";
static const uint8_t ph_107[] PROGMEM = { 0x02, 0x1D, 0x04 }; // d o g

// G2P exception: "mad" (pronounced /m/ /a/ /d/)
static const char word_108[] PROGMEM = "mad";
static const uint8_t ph_108[] PROGMEM = { 0x09, 0x1A, 0x02 }; // m a d

// G2P exception: "bed" (pronounced /b/ /e/ /d/)
static const char word_109[] PROGMEM = "bed";
static const uint8_t ph_109[] PROGMEM = { 0x01, 0x1B, 0x02 }; // b e d

// G2P exception: "red" (pronounced /r/ /e/ /d/)
static const char word_110[] PROGMEM = "red";
static const uint8_t ph_110[] PROGMEM = { 0x0C, 0x1B, 0x02 }; // r e d

// G2P exception: "spy" (pronounced /s/ /p/ /ai/)
static const char word_111[] PROGMEM = "spy";
static const uint8_t ph_111[] PROGMEM = { 0x0D, 0x0B, 0x2D }; // s p ai

// G2P exception: "try" (pronounced /t/ /r/ /ai/)
static const char word_112[] PROGMEM = "try";
static const uint8_t ph_112[] PROGMEM = { 0x0E, 0x0C, 0x2D }; // t r ai

const Lex LEX[] PROGMEM = {
  { word_0, ph_0, 5 },
  { word_1, ph_1, 4 },
  { word_2, ph_2, 6 },
  { word_3, ph_3, 4 },
  { word_4, ph_4, 4 },
  { word_5, ph_5, 2 },
  { word_6, ph_6, 4 },
  { word_7, ph_7, 4 },
  { word_8, ph_8, 6 },
  { word_9, ph_9, 4 },
  { word_10, ph_10, 3 },
  { word_11, ph_11, 4 },
  { word_12, ph_12, 5 },
  { word_13, ph_13, 5 },
  { word_14, ph_14, 3 },
  { word_15, ph_15, 5 },
  { word_16, ph_16, 3 },
  { word_17, ph_17, 3 },
  { word_18, ph_18, 3 },
  { word_19, ph_19, 4 },
  { word_20, ph_20, 4 },
  { word_21, ph_21, 5 },
  { word_22, ph_22, 4 },
  { word_23, ph_23, 3 },
  { word_24, ph_24, 3 },
  { word_25, ph_25, 5 },
  { word_26, ph_26, 2 },
  { word_27, ph_27, 3 },
  { word_28, ph_28, 5 },
  { word_29, ph_29, 3 },
  { word_30, ph_30, 3 },
  { word_31, ph_31, 5 },
  { word_32, ph_32, 4 },
  { word_33, ph_33, 3 },
  { word_34, ph_34, 3 },
  { word_35, ph_35, 4 },
  { word_36, ph_36, 3 },
  { word_37, ph_37, 3 },
  { word_38, ph_38, 3 },
  { word_39, ph_39, 3 },
  { word_40, ph_40, 3 },
  { word_41, ph_41, 3 },
  { word_42, ph_42, 5 },
  { word_43, ph_43, 3 },
  { word_44, ph_44, 5 },
  { word_45, ph_45, 4 },
  { word_46, ph_46, 3 },
  { word_47, ph_47, 3 },
  { word_48, ph_48, 3 },
  { word_49, ph_49, 2 },
  { word_50, ph_50, 3 },
  { word_51, ph_51, 3 },
  { word_52, ph_52, 3 },
  { word_53, ph_53, 2 },
  { word_54, ph_54, 3 },
  { word_55, ph_55, 3 },
  { word_56, ph_56, 3 },
  { word_57, ph_57, 2 },
  { word_58, ph_58, 3 },
  { word_59, ph_59, 3 },
  { word_60, ph_60, 6 },
  { word_61, ph_61, 2 },
  { word_62, ph_62, 2 },
  { word_63, ph_63, 5 },
  { word_64, ph_64, 5 },
  { word_65, ph_65, 3 },
  { word_66, ph_66, 4 },
  { word_67, ph_67, 4 },
  { word_68, ph_68, 1 },
  { word_69, ph_69, 1 },
  { word_70, ph_70, 2 },
  { word_71, ph_71, 2 },
  { word_72, ph_72, 2 },
  { word_73, ph_73, 2 },
  { word_74, ph_74, 2 },
  { word_75, ph_75, 2 },
  { word_76, ph_76, 2 },
  { word_77, ph_77, 2 },
  { word_78, ph_78, 4 },
  { word_79, ph_79, 3 }, 
  { word_80, ph_80, 2 },
  { word_81, ph_81, 2 }, 
  { word_82, ph_82, 2 }, 
  { word_83, ph_83, 2 }, 
  { word_84, ph_84, 3 }, 
  { word_85, ph_85, 4 }, 
  { word_86, ph_86, 2 }, 
  { word_87, ph_87, 2 }, 
  { word_88, ph_88, 2 },
  { word_89, ph_89, 3 },
  { word_90, ph_90, 3 },
  { word_91, ph_91, 4 },
  { word_92, ph_92, 4 },
  { word_93, ph_93, 3 },
  { word_94, ph_94, 3 },
  { word_95, ph_95, 2 },
  { word_96, ph_96, 3 },
  { word_97, ph_97, 2 },
  { word_98, ph_98, 3 },
  { word_99, ph_99, 3 },
  { word_100, ph_100, 3 },
  { word_101, ph_101, 3 },
  { word_102, ph_102, 2 },
  { word_103, ph_103, 3 },
  { word_104, ph_104, 3 },
  { word_105, ph_105, 3 },
  { word_106, ph_106, 3 },
  { word_107, ph_107, 3 },
  { word_108, ph_108, 3 },
  { word_109, ph_109, 3 },
  { word_110, ph_110, 3 },
  { word_111, ph_111, 3 },  
  { word_112, ph_112, 3 },  
};
const uint16_t LEX_COUNT = 113;