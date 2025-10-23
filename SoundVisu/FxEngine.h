#ifndef fxengine_h
#define fxengine_h

#include <FastLED.h>
#include <ArduinoQueue.h>

#include "MPSCQueue.h"
#include "AllerSimple.h"

#include <vector>
#include <queue>
#include <array>

typedef std::array<float, 5> event_type;
typedef MPSCQueue<event_type, 20>* event_channel_type;


template<int NUM_LEDS>
class FxEngine {
public:
  typedef std::array<CRGB, NUM_LEDS> led_strip;
  FxEngine(event_channel_type event_channel) {
    lastTime = millis() / 1000.0f;
    this->event_channel = event_channel;
  }

  led_strip update(float time) {
    // Processes new events from event_channel
    event_type event;
    while (event_channel->pop(event)){
      handleEvent(event);
    }
    
    // Plays all the effects
    float dt = time - lastTime;
    lastTime = time;
    led_strip res;
    for (AllerSimple<NUM_LEDS> effect : effects) {
      led_strip effect_leds = effect.display(time, dt);
      for (int i=0; i<NUM_LEDS; i++) {
        res[i] += effect_leds[i];
      }
    }

    return res;
  };

  void addEffect(AllerSimple<NUM_LEDS> effect) {
    effects.push_back(effect);
  }

private:
  std::vector<AllerSimple<NUM_LEDS>> effects;
  event_channel_type event_channel;
  float lastTime;

  void handleEvent(event_type event) {
    float emitterId = event[0];
    CRGB fxColor(0, 0, 0);
    float pos = 0;
    float speed = 0;
    if (emitterId == 0.0f) {speed = 80.0f; fxColor = CRGB(128,0,0);} 
    if (emitterId == 1.0f) {speed = 140.0f; fxColor = CRGB(0,64,0);} 
    if (emitterId == 2.0f) {speed = 200.0f; fxColor = CRGB(0,0,64);} 
    addEffect(AllerSimple<NUM_LEDS>(pos, speed, fxColor));
  }
};

#endif