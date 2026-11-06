#ifndef TEST_STUBS_H
#define TEST_STUBS_H

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2

using String = std::string;

extern unsigned long mock_millis_val;

inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t, uint8_t) {}
inline int analogRead(uint8_t) { return 0; }
inline int constrain(int value, int low, int high) {
  return std::max(low, std::min(value, high));
}
inline float constrain(float value, float low, float high) {
  return std::max(low, std::min(value, high));
}
inline unsigned long millis() {
  return mock_millis_val;
}
inline bool isnan(float value) {
  return std::isnan(value);
}
inline bool isnan(double value) {
  return std::isnan(value);
}

#endif
