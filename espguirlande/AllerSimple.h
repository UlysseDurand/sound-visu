#ifndef allersimple_h
#define allersimple_h

#include <FastLED.h>

#include "Effect.h"

template<int NUM_LEDS>
class AllerSimple : public Effect<NUM_LEDS> {
public:
  typedef std::array<CRGB, NUM_LEDS> led_strip;
  AllerSimple(float pos, float sp, CRGB thecolor) :
    position(pos),
    speed(sp),
    fxcolor(thecolor)
  {}

  led_strip display(float t, float dt) override {
    position += speed * dt;
    float w = 5;
    led_strip res;
    for (int i=0; i<NUM_LEDS; i++ ) {
      float dist = abs(position - (float)i) / w;
      float multiplier = max(0.0f, (1.0f - dist));
      res[i] = CRGB(multiplier*fxcolor.r, multiplier*fxcolor.g, multiplier*fxcolor.b);
    }
    return res;
  }

private:
  float position;
  float speed;
  CRGB fxcolor;
};

#endif