#ifndef allersimple_h
#define allersimple_h

#include <FastLED.h>

template<int NUM_LEDS>
class AllerSimple {
public:
  typedef std::array<CRGB, NUM_LEDS> led_strip;
  AllerSimple(float pos, float sp, CRGB thecolor) :
    position(pos),
    speed(sp),
    fxcolor(thecolor)
  {}

  led_strip display(float t, float dt) {
    position += speed * dt;
    led_strip res;
    for (int i=0; i<NUM_LEDS; i++ ) {
      float brightness = max(0, (1 - abs(position - (float)i) / 20)) / 2;
      res[i] = fxcolor.scale8(brightness * 256);
    }
    return res;
  }

private:
  float position;
  float speed;
  CRGB fxcolor;
};

#endif