#ifndef analyzer_h
#define analuzer_h

#include "Arduino.h"
#include "AudioStream.h"
#include "Audio.h"

#include "BPMDetect.h"
#include "Meaner.h"
#include "BufferFiller.h"
#include "MPSCQueue.h"

#include <array>
#include <queue>
#include <vector>

#define SAMPLES_PER_ENERGY 2000
#define BEAT_DETECT_ENERGY_MEAN 20

typedef std::array<float, AUDIO_BLOCK_SAMPLES> block_buffer_type;
typedef std::array<float, SAMPLES_PER_ENERGY> samples_buffer_type;
typedef std::array<float, 5> event_type;
typedef MPSCQueue<event_type, 20>* event_channel_type;


class Analyzer : public AudioStream {
public:
  Analyzer();
  ~Analyzer();

  float lastEnergy;
  float meanEnergy;
  bool isBeat;

  void setId(float newId);
  void addEventChannel(event_channel_type channel);
  virtual void update(void);

private:
  float id;
  std::vector<event_channel_type> event_channels;
  Meaner<BEAT_DETECT_ENERGY_MEAN> energyMeaner;
  BufferFiller<AUDIO_BLOCK_SAMPLES, SAMPLES_PER_ENERGY> bufferFiller;
  BPMDetect bpmdetect;

  void onFullSampleBuffer(samples_buffer_type buffer);
  void onNewBeat(float time);
};


#endif