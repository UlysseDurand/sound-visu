#ifndef biquad_h
#define biquad_h

#include <math.h>

#include "Arduino.h"
#include "AudioStream.h"
#include "Audio.h"

class BiQuad : public AudioStream {

public:
  BiQuad(int SR);

  void setCoefs(float b0, float b1, float b2, float a1, float a2);
  void setBilinearCoefs(float b2, float b1, float b0, float a1, float a0, float w1);
  void setResonLp(float fc, float Q, float gain); // Resonant Lowpass filter
  void setResonBp(float fc, float Q, float gain); // Resonant Bandpass filter
  void highpassModeOn(); // Called when switching to highpass filter
  void highpassModeOff(); // Called when switching to any filter that is not highpass
  void setResonHp(float fc, float Q, float gain); // Resonant Highpass filter
  void setPeakEq(float Lfx, float fx, float B); // Peak equalizer
  float tick(float input);
  virtual void update(void);


private:
  int SR; // Sampling rate
  float a0;
  float a1;
  float a2;
  float b0;
  float b1;
  float b2;
  float inB1; // Input one tick before
  float inB2; // Input two ticks before
  float outB1; // Output the point before
  float outB2; // Output two points before
  bool highpassMode;
  float gainHp;
};

#endif