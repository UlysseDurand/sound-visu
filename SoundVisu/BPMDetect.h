#ifndef bpmdetect_h
#define bpmdetect_h

#include "Arduino.h"

#include "Meaner.h"

class BPMDetect {
public:
  BPMDetect();
  ~BPMDetect();
  void newBeat(float time);

private:
  float lastTimeBeat;
  float mean;
  Meaner<30> meanBPM;
};

#endif