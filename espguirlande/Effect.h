#ifndef effect_h
#define effect_h

#include <FastLED.h>
#include <array>

template <int NUM_LEDS>
class Effect {
public:
  typedef std::array<CRGB, NUM_LEDS> led_strip;
  virtual led_strip display(float t, float dt) = 0;            // To call at each frame
};

#endif