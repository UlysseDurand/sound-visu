#include <Audio.h>
#include "BiQuad.h"
#include "Analyzer.h"
#include "Communication.h"

#include <queue>
#include <array>

// SOUND RELATED VARIABLES

BiQuad filterLP(AUDIO_SAMPLE_RATE_EXACT);
BiQuad filterBP(AUDIO_SAMPLE_RATE_EXACT);
BiQuad filterHP(AUDIO_SAMPLE_RATE_EXACT);
Analyzer analyzerLP(AUDIO_SAMPLE_RATE_EXACT);
Analyzer analyzerBP(AUDIO_SAMPLE_RATE_EXACT);
Analyzer analyzerHP(AUDIO_SAMPLE_RATE_EXACT);
Analyzer analyzerGen(AUDIO_SAMPLE_RATE_EXACT);

AudioInputUSB in;
AudioOutputI2S out;

AudioControlSGTL5000 audioShield;

AudioConnection patchCord0d(in, 0, analyzerGen, 0);
AudioConnection patchCord0a(in, 0, filterLP, 0);
AudioConnection patchCord0b(in, 0, filterBP, 0);
AudioConnection patchCord0c(in, 0, filterHP, 0);
AudioConnection patchCord1a(filterLP, 0, analyzerLP, 0);
AudioConnection patchCord1b(filterBP, 0, analyzerBP, 0);
AudioConnection patchCord1c(filterHP, 0, analyzerHP, 0);


AudioConnection patchCordOut1(filterHP, 0, out, 0);
AudioConnection patchCordOut2(filterHP, 0, out, 1);

void setup() {

  Serial.begin(115200);
  Serial1.begin(115200);

  // SOUND RELATED INITIALIZATIONS

  AudioMemory(24);
  audioShield.enable();
  audioShield.volume(0.2);

  analyzerGen.performBpmDetection = 1;

  filterLP.setResonLp(300, 10, 0.5);
  analyzerLP.setId(0.0f);
  analyzerLP.performBpmDetection = 1;

  filterBP.setResonBp(500, 100, 0.5);
  analyzerBP.setId(1.0f);

  filterHP.setResonHp(700, 10, 0.5);
  analyzerHP.setId(2.0f);
}

void loop() {
  delay(1000 * SAMPLES_PER_ENERGY / AUDIO_SAMPLE_RATE_EXACT);
  logFeatures({
    analyzerLP.bpm / 100.0f,
    analyzerGen.bpm / 100.0f,
    analyzerGen.lastEnergy*30,
    analyzerLP.lastEnergy*40, 
    analyzerBP.lastEnergy*10, 
    analyzerHP.lastEnergy*50,
    10
  });
}