#include "BPMDetect.h"

BPMDetect::BPMDetect() : 
  lastTimeBeat(millis()/1000.0f),
  mean(60.0f/90.0f),
  meanBPM()
{
  meanBPM.allValue(60.0f/90.0f);
}

BPMDetect::~BPMDetect(){}

void BPMDetect::newBeat(float time) {
  float delta = time - lastTimeBeat;
  lastTimeBeat = time;
  float deltaBPM = 60.0f / delta;
  mean = meanBPM.addValue(deltaBPM);
}