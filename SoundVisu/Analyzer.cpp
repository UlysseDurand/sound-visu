#include "Analyzer.h"

#define AUDIO_OUTPUTS 1

#define MULT_16 32767
#define DIV_16 0.0000305185


float calculateEnergy(samples_buffer_type buffer) {
  float energy = 0;
  for (int i=0;i<SAMPLES_PER_ENERGY; i++) {
    energy += buffer[i]*buffer[i];
  }
  return energy / SAMPLES_PER_ENERGY;
}

Analyzer::Analyzer(int SR) :
  AudioStream(AUDIO_OUTPUTS, new audio_block_t*[AUDIO_OUTPUTS]),
  lastEnergy(0),
  meanEnergy(0),
  bpm(120),
  isBeat(0),
  performBpmDetection(0),
  SR(SR),
  id(-1.0f),
  event_channels(),
  energyMeaner(),
  bufferFiller(),
  autocorrel(
    SR / SAMPLES_PER_ENERGY * 60 / BPM_MAX_DETECT, 
    SR / SAMPLES_PER_ENERGY * 60 / BPM_MIN_DETECT
  )
{}

Analyzer::~Analyzer() {}

void Analyzer::update(void) {
  audio_block_t* inBlock = receiveReadOnly(0);
  audio_block_t* outBlock;
  outBlock = allocate();
  if (outBlock) {
    if (inBlock) {
      block_buffer_type inBuffer;
      for (int i=0; i<AUDIO_BLOCK_SAMPLES; i++) {
        float currentSample = inBlock->data[i]*DIV_16;
        inBuffer[i] = currentSample;
        outBlock->data[i] = inBlock->data[i];
      }
      // inBuffer contains the floats (between -1 and 1) of the input source

      // When SAMPLES_PER_ENERGY samples have been collected, does calculation
      for (samples_buffer_type samples : bufferFiller.fillIn(inBuffer)) {
        onFullSampleBuffer(samples);
      }
    }
    transmit(outBlock, 0);
    if (inBlock) release(inBlock);
    release(outBlock);  
  }
}

void Analyzer::addEventChannel(event_channel_type channel) {
  event_channels.push_back(channel);
}

void Analyzer::setId(float newId) {
  id = newId;
}

void Analyzer::onFullSampleBuffer(samples_buffer_type buffer) {
  lastEnergy = calculateEnergy(buffer);
  meanEnergy = energyMeaner.addValue(lastEnergy);
  if (performBpmDetection) {
    float lag = autocorrel.addValue(lastEnergy);
    bpm = 60 / (lag / (SR / SAMPLES_PER_ENERGY));
  }
  // Beat detection
  bool wasBeat = isBeat;
  isBeat = lastEnergy > 1.7 * meanEnergy;
  if (isBeat && !wasBeat) onNewBeat(millis()/1000.0f);
}

void Analyzer::onNewBeat(float time) {
  event_type event = {id, 0, 0, 0, 0};
  logEvent(event);
  for (event_channel_type event_channel : event_channels) {
    event_channel->push(event);
  }
}