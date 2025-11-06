#ifndef communication_h
#define communication_h

typedef std::array<float, 5> event_type;

void logFeatures(std::vector<float> features);
void logEvent(event_type event);

#endif