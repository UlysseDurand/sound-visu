#include <Audio.h>
#include <FastLED.h>
#include "fl/screenmap.h"

using namespace fl;

#include "BiQuad.h"
#include "Analyzer.h"
#include "FxEngine.h"
#include "MPSCQueue.h"

#include <queue>
#include <array>

// PARAMETERS

#define LED_PIN     2
#define COLOR_ORDER GRB
#define CHIPSET     WS2811
#define NUM_LEDS 200
#define BRIGHTNESS  128
#define FRAMES_PER_SECOND 10

// COMMUNICATION

typedef std::array<float, 5> event_type;
typedef MPSCQueue<event_type, 20>* event_channel_type;

event_channel_type event_channel;

// SOUND RELATED VARIABLES

BiQuad filterLP(AUDIO_SAMPLE_RATE_EXACT);
BiQuad filterBP(AUDIO_SAMPLE_RATE_EXACT);
BiQuad filterHP(AUDIO_SAMPLE_RATE_EXACT);
Analyzer analyzerLP;
Analyzer analyzerBP;
Analyzer analyzerHP;

AudioInputUSB in;
AudioOutputI2S out;

AudioControlSGTL5000 audioShield;

AudioConnection patchCord0a(in, 0, filterLP, 0);
AudioConnection patchCord0b(in, 0, filterBP, 0);
AudioConnection patchCord0c(in, 0, filterHP, 0);
AudioConnection patchCord1a(filterLP, 0, analyzerLP, 0);
AudioConnection patchCord1b(filterBP, 0, analyzerBP, 0);
AudioConnection patchCord1c(filterHP, 0, analyzerHP, 0);

AudioConnection patchCordOut1(filterHP, 0, out, 0);
AudioConnection patchCordOut2(filterHP, 0, out, 1);

// LED RELATED VARIABLES


CRGB leds[NUM_LEDS];


FxEngine<NUM_LEDS>* fxengine;

void setup() {

  event_channel = new MPSCQueue<event_type, 20>();

  // SOUND RELATED INITIALIZATIONS

  AudioMemory(18);
  audioShield.enable();
  audioShield.volume(0.2);

  filterLP.setResonLp(150, 10, 0.5);
  filterBP.setResonBp(500, 10, 0.5);
  filterHP.setResonHp(500, 10, 0.5);

  analyzerLP.addEventChannel(event_channel);
  analyzerLP.setId(0.0f);
  analyzerBP.addEventChannel(event_channel);
  analyzerBP.setId(1.0f);
  analyzerHP.addEventChannel(event_channel);
  analyzerHP.setId(2.0f);

  // LEDS RELATED INITIALIZATIONS
  
  ScreenMap screenMap = ScreenMap::DefaultStrip(NUM_LEDS, 1.5, .4);
  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS)
    .setCorrection(TypicalLEDStrip)
    .setScreenMap(screenMap)
    .setRgbw();
  FastLED.setBrightness(BRIGHTNESS);

  fxengine = new FxEngine<NUM_LEDS>(event_channel);
}

void loop() {
  auto leds_array = fxengine->update(millis()/1000.0f);
  std::copy(leds_array.begin(), leds_array.end(), leds);
  FastLED.show(millis()); // display this frame
  FastLED.delay(1000 / FRAMES_PER_SECOND);  
}