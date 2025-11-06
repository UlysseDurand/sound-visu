#ifndef analyzer_h
#define analyzer_h

#include "Arduino.h"
#include "AudioStream.h"
#include "Audio.h"

#include "Meaner.h"
#include "BufferFiller.h"
#include "MPSCQueue.h"
#include "Logger.h"
#include "AutoCorrelation.h"

#include <array>
#include <queue>
#include <vector>

#define SAMPLES_PER_ENERGY 1024
#define BPM_MIN_DETECT 80
#define BPM_MAX_DETECT 210

#define BEAT_DETECT_ENERGY_MEAN 40

typedef std::array<float, AUDIO_BLOCK_SAMPLES> block_buffer_type;
typedef std::array<float, SAMPLES_PER_ENERGY> samples_buffer_type;
typedef std::array<float, 5> event_type;
typedef MPSCQueue<event_type, 20>* event_channel_type;


class Analyzer : public AudioStream {
public:
  Analyzer(int SR);
  ~Analyzer();

  float lastEnergy;
  float meanEnergy;
  float bpm;
  bool isBeat;
  bool performBpmDetection;

  void setId(float newId);
  void addEventChannel(event_channel_type channel);
  virtual void update(void);

private:
  int SR;
  float id;
  std::vector<event_channel_type> event_channels;
  Meaner<BEAT_DETECT_ENERGY_MEAN> energyMeaner;
  BufferFiller<AUDIO_BLOCK_SAMPLES, SAMPLES_PER_ENERGY> bufferFiller;
  Autocorrelation<200> autocorrel;

  void onFullSampleBuffer(samples_buffer_type buffer);
  void onNewBeat(float time);
};


#endif