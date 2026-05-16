#pragma once
#include <Arduino.h>

class RoboEyes {
public:
  RoboEyes() : _pin(255), _inited(false), _state(EYE_IDLE),
               _tStart(0), _phaseMs(0), _doDouble(false), _doublePct(20) {}

  // "start RoboEyes Pin 8" -> eyes.start(8);
  void start(uint8_t pin){
    _pin = pin;
    if(!_inited){
      pinMode(_pin, OUTPUT);
      digitalWrite(_pin, HIGH); // eye open (ON)
      _inited = true;
    }
  }

  // Optional: adjust probability (0..100) of a double blink (default ~20%)
  void setDoubleBlinkProbability(uint8_t percent){
    _doublePct = percent;
  }

  // Call this from loop()
  void tick(){
    if(!_inited) return;
    unsigned long now = millis();
    if (now - _tStart < _phaseMs) return;

    switch (_state) {
      case EYE_IDLE:
        _phaseMs = (unsigned long) random(2000, 10001); // 2–10 s
        _tStart = now;
        _state = EYE_CLOSE1;
        _doDouble = (random(100) < _doublePct);
        break;

      case EYE_CLOSE1:
        digitalWrite(_pin, LOW); // close
        _phaseMs = (unsigned long) random(100, 151); // 100–150 ms
        _tStart = now;
        _state = EYE_OPEN1;
        break;

      case EYE_OPEN1:
        digitalWrite(_pin, HIGH); // open
        if (_doDouble) {
          _phaseMs = (unsigned long) random(100, 151);
          _tStart = now;
          _state = EYE_GAP_FOR_DOUBLE;
        } else {
          _phaseMs = 0;
          _tStart = now;
          _state = EYE_IDLE;
        }
        break;

      case EYE_GAP_FOR_DOUBLE:
        _phaseMs = 0;
        _tStart = now;
        _state = EYE_CLOSE2;
        break;

      case EYE_CLOSE2:
        digitalWrite(_pin, LOW);
        _phaseMs = (unsigned long) random(90, 141); // slightly quicker 2nd close
        _tStart = now;
        _state = EYE_OPEN2;
        break;

      case EYE_OPEN2:
        digitalWrite(_pin, HIGH);
        _phaseMs = 0;
        _tStart = now;
        _state = EYE_IDLE;
        break;
    }
  }

private:
  enum EyeState { EYE_IDLE, EYE_CLOSE1, EYE_OPEN1, EYE_GAP_FOR_DOUBLE, EYE_CLOSE2, EYE_OPEN2 };

  uint8_t _pin;
  bool _inited;
  EyeState _state;
  unsigned long _tStart;
  unsigned long _phaseMs;
  bool _doDouble;
  uint8_t _doublePct;
};
