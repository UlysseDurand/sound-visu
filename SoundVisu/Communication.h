#ifndef communication_h
#define communication_h

#include <Arduino.h>
#include <vector>

typedef std::array<float, 5> event_type;

inline void logFeatures(std::vector<float> features) {
  for (size_t i=0; i<features.size(); i++) {
    Serial.print(max(min(features[i], 10), 0));
    Serial1.print(max(min(features[i], 10), 0));
    if (i < features.size()-1) {Serial.print(",");Serial1.print(",");}
  }
  Serial.println();
  Serial1.println();
}

inline void logEvent(event_type event) {
  Serial.print("Event:");
  Serial1.print("Event:");
  for (size_t i=0; i<5; i++) {
    Serial.print(event[i]);
    Serial1.print(event[i]);
    if (i < 4) {Serial.print(",");Serial1.print(",");}
  }
  Serial.println();
  Serial1.println();
}


#endif