#ifndef allerretour_h
#define allerretour_h

#include <FastLED.h>

#include "EffectUnlimited.h"

template<int NUM_LEDS>
class AllerRetour : public EffectUnlimited<NUM_LEDS> {
public:
  typedef std::array<CRGB, NUM_LEDS> led_strip;
  AllerRetour(CRGB thecolor) :
    sineTime(0.0f),
    fxcolor(thecolor),
    bpm(90.0f),
    brightness(1)
  {}

  led_strip display(float t, float dt) override {
    int num_repet = 10;
    float repet_width = NUM_LEDS / num_repet;

    float speed = PI * bpm / 60;
    sineTime += speed * dt;
    // Calculates the position of the first repetition and then copies it
    float position = 0.5f * (1+sin(sineTime)) * repet_width ;

    float w = 5;
    led_strip res;
    for (int i=0; i<(int)repet_width; i++ ) {
      float dist = abs(position - (float)i) / w;
      float multiplier = max(0.0f, (1.0f - dist)) * brightness;
      for (int j=0; j<num_repet; j++) {
        int localindex = (j%2 == 0) ? i : (int)repet_width - i;
        res[j*(int)repet_width + localindex] = CRGB(multiplier*fxcolor.r, multiplier*fxcolor.g, multiplier*fxcolor.b);
      }
    }
    return res;
  }

  void setBpm(float newBpm) override {bpm = newBpm;}
  void setBrightness(float newBrightness) override {brightness = newBrightness;}
  void setColor(CRGB newColor) override {fxcolor = newColor;}

private:
  float sineTime;
  CRGB fxcolor;
  float bpm;
  float brightness;
};

#endif