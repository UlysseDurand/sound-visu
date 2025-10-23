#ifndef meaner_h
#define meaner_h

#include <array>

template <int N>
class Meaner {
public:
  Meaner() {
    for (int i = 0; i < N; i++) lasts[i] = 0;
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
    for (int i=0;i<N; i++) {
      lasts[i] = newVal;
    }
  }

private:
  std::array<float, N> lasts;
  int index;
};

#endif