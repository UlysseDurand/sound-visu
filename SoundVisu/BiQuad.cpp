#include "BiQuad.h"

#define AUDIO_OUTPUTS 1

#define MULT_16 32767
#define DIV_16 0.0000305185

BiQuad::BiQuad(int SR) :
  AudioStream(AUDIO_OUTPUTS, new audio_block_t*[AUDIO_OUTPUTS]),
  SR(SR),
  a1(0),
  a2(0),
  b0(1),
  b1(0),
  b2(0),
  outB1(0),
  outB2(0),
  highpassMode(0) {}

void BiQuad::setCoefs(float b0, float b1, float b2, float a1, float a2) {
  this->a1 = a1 ; this->a2 = a2 ; this->b0 = b0 ; this->b1 = b1 ; this->b2 = b2;
}

void BiQuad::setBilinearCoefs(float b2, float b1, float b0, float a1, float a0, float w1) {
  float c = 1.0f / tanf(0.5f * w1 / SR);
  float csq = c*c;
  float d = a0 + a1 * c + csq;
  this->setCoefs(
    (b0 + b1*c + b2*csq) / d,
    2 * (b0 - b2*csq) / d,
    (b0 - b1*c - b2*csq) / d,
    2 * (a0 - csq) / d,
    (a0 - a1*c + csq) / d
  );
}

void BiQuad::highpassModeOn() {
  highpassMode = 1;
}
void BiQuad::highpassModeOff() {
  highpassMode = 0;
}

void BiQuad::setResonLp(float fc, float Q, float gain) {
  float wc = 2*PI*fc;
  float a1 = 1/Q;
  float a0 = 1;
  float b2 = 0;
  float b1 = 0;
  float b0 = gain;
  this->setBilinearCoefs(b2, b1, b0, a1, a0, wc);
  highpassModeOff();
}

void BiQuad::setResonBp(float fc, float Q, float gain) {
  this->setBilinearCoefs(0, gain, 0, 1/Q, 1, 2*PI*fc);
  highpassModeOff();
}

void BiQuad::setResonHp(float fc, float Q, float gain) {
  this->setResonLp(fc, Q, gain);
  this->gainHp = gain;
  this->highpassModeOn();
}

float db2linear(float x) {
  return pow(10.0f, (x / 40.0f));
}

void BiQuad::setPeakEq(float Lfx, float fx, float B) {
  float T = 1.0f / SR;
  float wx = 2.0f * PI * fx;
  float Bw = B*T / sinf(wx*T);
  float a1 = PI * Bw;
  float g = db2linear(fabsf(Lfx));
  float b1 = g * a1;

  float b1s;
  float a1s;
  if (Lfx > 0) {
    b1s = b1;
    a1s = a1;
  }
  else {
    b1s = a1;
    a1s = b1;
  }
  this->setBilinearCoefs(1, b1s, 1, a1s, 1, wx);
  highpassModeOff();
}

float BiQuad::tick(float input) {
  float output = b0*input + b1*inB1 + b2*inB2 - a1*outB1 - a2*outB2;
  inB2 = inB1; // update x[t-2]
  inB1 = input; // update x[t-1]
  outB2 = outB1; // update y[t-2]
  outB1 = output; // update y[t-1]
  if (highpassMode) { // When Highpass, applies this formula to output
    output = input * gainHp - output;
  }
  return output;
}

void BiQuad::update(void) {
  audio_block_t* inBlock[AUDIO_OUTPUTS];
  audio_block_t* outBlock[AUDIO_OUTPUTS];
  inBlock[0] = receiveReadOnly(0);
  outBlock[0] = allocate();
  if (outBlock[0]) {
    for (int i=0; i<AUDIO_BLOCK_SAMPLES; i++) {
      float currentSample = 0;
      if (inBlock[0]) currentSample = inBlock[0]->data[i] * DIV_16;
      currentSample = tick(currentSample);
      currentSample = max(-1,min(1,currentSample));
      outBlock[0]->data[i] = currentSample * MULT_16;
    }
    transmit(outBlock[0], 0);
    if(inBlock[0]) release(inBlock[0]);
    release(outBlock[0]);
  }
}