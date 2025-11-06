#ifndef effect_unlimited_h
#define effect_unlimited_h

#include <Arduino.h>

#include "Effect.h"

template <int NUM_LEDS>
class EffectUnlimited : public Effect<NUM_LEDS> {
public:
  virtual void setBpm(float newBpm) = 0;   // Give the new BPM for effects that repeat over time
  virtual void setBrightness(float newBrightness) = 0;
  virtual void setColor(CRGB newColor) = 0;
};

#endif