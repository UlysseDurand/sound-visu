#ifndef meaner_h
#define meaner_h

#include <array>

// Add a new value with addValue, returns the mean of the N previous values

template <int N>
class Meaner {
public:
  Meaner() {
    lasts.fill(0.0f);
  }
  ~Meaner() {}

  float res;
  float addValue(float newVal) {
    index++;
    res -= lasts[index%N];
    res += newVal;
    lasts[index%N] = newVal;
    return res / N;
  }
  void allValue(float newVal) {
    lasts.fill(newVal);
  }

private:
  std::array<float, N> lasts;
  int index;
};

#endif