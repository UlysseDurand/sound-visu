#ifndef autocorrelation_h
#define autocorrelation_h

#include <array>

// Calculates best autocorrelation of a signal

template <int N>
class Autocorrelation {
public:
  Autocorrelation(int miL, int maL) {
    minLag = miL; maxLag = maL;
    lasts.fill(0.0f);
    index = 0;
    mean = 0.0f;
  }
  ~Autocorrelation() {}

  float bestLag;

  float addValue(float newVal) {
    index++;
    mean -= lasts[index%N]/N;
    mean += newVal/N;
    lasts[index%N] = newVal;

    std::array<float, N> centered = lasts;
    //for (int i=0; i<N; i++) centered[i] -= mean;

    bestLag = calcBestLag(centered);
    return bestLag;
  }

private:
  std::array<float, N> lasts;
  int index;
  float mean;
  int minLag;
  int maxLag;

  float calcBestLag(const std::array<float, N> &centered) {
    float res = minLag;
    float bestCorr = -1e9;

    for (int lag = minLag; lag <= maxLag; lag++) {
      float sum = autoCorrel(centered, lag);
      if (sum > bestCorr) {bestCorr = sum; res = lag;}
    }
    return res;
  }

  float autoCorrel(const std::array<float, N> &centered, int lag) {
    float sum = 0;
    for (int i=0; i<N-lag; i++) {
      sum += centered[i] * centered[i + lag];
    }
    return sum;
  }
};

#endif