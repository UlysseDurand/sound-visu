#ifndef logger_h
#define logger_h

#include <Arduino.h>
#include <vector>

// Two types of Serial messages:
// - regular: "val1,val2,...,"
// - events: "Event:id,val1,val2,...,val5"

void logFeatures(std::vector<float> features) {
  for (size_t i=0; i<features.size(); i++) {
    Serial.print(max(min(features[i], 10), 0));
    Serial1.print(max(min(features[i], 10), 0));
    if (i < features.size()-1) {Serial.print(",");Serial1.print(",");}
  }
  Serial.println();
  Serial1.println();
}

void logEvent(event_type event) {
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