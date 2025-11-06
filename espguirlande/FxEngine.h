#ifndef fxengine_h
#define fxengine_h

#include <FastLED.h>
#include <ArduinoQueue.h>

#include "AllerSimple.h"
#include "Effect.h"
#include "EffectUnlimited.h"
#include "AllerRetour.h"

#include <vector>
#include <queue>
#include <array>
#include <memory>

typedef std::array<float, 5> event_type;

template<int NUM_LEDS>
class FxEngine {
public:
  typedef std::array<CRGB, NUM_LEDS> led_strip;
  FxEngine() {
    lastTime = millis() / 1000.0f;
    addUnlimitedEffect(new AllerRetour<NUM_LEDS>(CRGB(0, 255, 255)));
  }

  led_strip update(float time) {
    float dt = time - lastTime;
    lastTime = time;

    // Plays all the effects
    led_strip res;
    for (Effect<NUM_LEDS>* effect : limitedeffects) {
      led_strip effect_leds = effect->display(time, dt);
      for (int i=0; i<NUM_LEDS; i++) {
        res[i] += effect_leds[i];
      }
    }
    for (EffectUnlimited<NUM_LEDS>* effect : unlimitedeffects) {
      led_strip effect_leds = effect->display(time, dt);
      for (int i=0; i<NUM_LEDS; i++) {
        res[i] += effect_leds[i];
      }
    }

    return res;
  };

  void addLimitedEffect(Effect<NUM_LEDS>* effect) {
    if (limitedeffects.size() >= 30) {
      limitedeffects.erase(limitedeffects.begin());
    }
    limitedeffects.push_back(effect);
  }
  void addUnlimitedEffect(EffectUnlimited<NUM_LEDS>* effect) {
    unlimitedeffects.push_back(effect);
  }

  int effectCount() {
    return limitedeffects.size() + unlimitedeffects.size();
  }

  void setBpm(float newBpm) {
    for (EffectUnlimited<NUM_LEDS>* effect: unlimitedeffects) {
      effect->setBpm(newBpm);
    }
  }

  void setLoopsBrightness(float newBrightness) {
    // new brightness given between 0 and 1
    for (EffectUnlimited<NUM_LEDS>* effect: unlimitedeffects) {
      effect->setBrightness(newBrightness);
    }
  }

  void setLoopsColor(CRGB newColor) {
    // new brightness given between 0 and 1
    for (EffectUnlimited<NUM_LEDS>* effect: unlimitedeffects) {
      effect->setColor(newColor);
    }
  }

  void handleEvent(event_type event) {
    float emitterId = event[0];
    CRGB fxColor(0, 255, 255);
    float pos = 0;
    float speed = 0;
    if (emitterId < 0.5f) {speed = 80.0f; fxColor = CRGB(32,0,0);} 
    else if (emitterId < 1.5f) {speed = 140.0f; fxColor = CRGB(0,32,0);} 
    else if (emitterId < 2.5f) {speed = 200.0f; fxColor = CRGB(0,0,32);} 
    addLimitedEffect(new AllerSimple<NUM_LEDS>(pos, speed, fxColor));
  }

private:
  std::vector<Effect<NUM_LEDS>*> limitedeffects;
  std::vector<EffectUnlimited<NUM_LEDS>*> unlimitedeffects;
  float lastTime;
};

#endif