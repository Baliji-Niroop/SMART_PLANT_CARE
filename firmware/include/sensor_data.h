#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

struct SensorData {
  float soilMoisturePercent;  // 0-100%
  float temperatureC;
  float humidityPercent;
  bool tankHasWater;
  bool validReading;
};

inline bool mapSoilMoisturePercent(int rawValue,
                                   int dryReference,
                                   int wetReference,
                                   float& moisturePercent) {
  constexpr int ADC_MAX_VALUE = 4095;
  if (rawValue < 0 || rawValue > ADC_MAX_VALUE ||
      dryReference < 0 || dryReference > ADC_MAX_VALUE ||
      wetReference < 0 || wetReference > ADC_MAX_VALUE ||
      dryReference == wetReference) {
    return false;
  }

  moisturePercent = 100.0f * static_cast<float>(rawValue - dryReference) /
                    static_cast<float>(wetReference - dryReference);
  if (moisturePercent < 0.0f) {
    moisturePercent = 0.0f;
  } else if (moisturePercent > 100.0f) {
    moisturePercent = 100.0f;
  }

  return true;
}

#endif // SENSOR_DATA_H
