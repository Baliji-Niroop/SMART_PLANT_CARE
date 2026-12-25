#define UNIT_TEST 1

#include <unity.h>

#include "../include/config.h"
#include "../include/irrigation.h"
#include "../include/sensor_data.h"

unsigned long mock_millis_val = 0;

SensorData validDryReading() {
  SensorData data{};
  data.soilMoisturePercent = SOIL_DRY_THRESHOLD_PERCENT - 10.0f;
  data.temperatureC = (TEMP_MIN_C + TEMP_MAX_C) / 2.0f;
  data.humidityPercent = (HUMIDITY_MIN_PERCENT + HUMIDITY_MAX_PERCENT) / 2.0f;
  data.tankHasWater = true;
  data.validReading = true;
  return data;
}

void testSoilMoistureMapping() {
  float moisture = -1.0f;
  TEST_ASSERT_TRUE(mapSoilMoisturePercent(3950, 3950, 1650, moisture));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, moisture);
  TEST_ASSERT_TRUE(mapSoilMoisturePercent(1650, 3950, 1650, moisture));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 100.0f, moisture);
  TEST_ASSERT_TRUE(mapSoilMoisturePercent(4095, 3950, 1650, moisture));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, moisture);
  TEST_ASSERT_TRUE(mapSoilMoisturePercent(0, 3950, 1650, moisture));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 100.0f, moisture);
  TEST_ASSERT_FALSE(mapSoilMoisturePercent(2000, 1000, 1000, moisture));
  TEST_ASSERT_FALSE(mapSoilMoisturePercent(4096, 3950, 1650, moisture));
}

void testInvalidReadingHoldsPump() {
  IrrigationController controller;
  SensorData data = validDryReading();
  data.validReading = false;

  TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
}

void testWetSoilHoldsPump() {
  IrrigationController controller;
  SensorData data = validDryReading();
  data.soilMoisturePercent = SOIL_DRY_THRESHOLD_PERCENT;

  TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
}

void testDryReadingMustPassDebounce() {
  IrrigationController controller;
  const SensorData data = validDryReading();
  mock_millis_val = PUMP_COOLDOWN_MS + 1;

  for (uint8_t i = 1; i < DECISION_DEBOUNCE_READINGS; ++i) {
    TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
  }
  TEST_ASSERT_TRUE(controller.evaluate(data).shouldWater);
}

void testUnsafeTemperatureHoldsPump() {
  IrrigationController controller;
  SensorData data = validDryReading();
  data.temperatureC = TEMP_MAX_C + 1.0f;
  mock_millis_val = PUMP_COOLDOWN_MS + 1;

  for (uint8_t i = 0; i < DECISION_DEBOUNCE_READINGS; ++i) {
    TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
  }
}

void testUnsafeHumidityHoldsPump() {
  IrrigationController controller;
  SensorData data = validDryReading();
  data.humidityPercent = HUMIDITY_MIN_PERCENT - 1.0f;
  mock_millis_val = PUMP_COOLDOWN_MS + 1;

  for (uint8_t i = 0; i < DECISION_DEBOUNCE_READINGS; ++i) {
    TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
  }
}

void testEmptyTankHoldsPump() {
  IrrigationController controller;
  SensorData data = validDryReading();
  data.tankHasWater = false;
  mock_millis_val = PUMP_COOLDOWN_MS + 1;

  for (uint8_t i = 0; i < DECISION_DEBOUNCE_READINGS; ++i) {
    TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
  }
}

void testCooldownHoldsPump() {
  IrrigationController controller;
  const SensorData data = validDryReading();
  mock_millis_val = 1;
  TEST_ASSERT_TRUE(controller.startPump());
  mock_millis_val += PUMP_ON_DURATION_MS;
  controller.update();

  TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
}

void testEarlyStopStartsCooldown() {
  IrrigationController controller;
  const SensorData data = validDryReading();
  mock_millis_val = 1;
  TEST_ASSERT_TRUE(controller.startPump());
  mock_millis_val += PUMP_ON_DURATION_MS / 2;
  controller.stopPump();

  TEST_ASSERT_TRUE(controller.inCooldown());
  for (uint8_t i = 0; i < DECISION_DEBOUNCE_READINGS; ++i) {
    TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
  }
  mock_millis_val += PUMP_COOLDOWN_MS;
  TEST_ASSERT_TRUE(controller.evaluate(data).shouldWater);
}

void testStoppingIdlePumpDoesNotStartCooldown() {
  IrrigationController controller;
  mock_millis_val = 1000;
  controller.stopPump();

  TEST_ASSERT_FALSE(controller.inCooldown());
}

void testWatchdogStopsAndLocksPump() {
  IrrigationController controller;
  mock_millis_val = 1;
  TEST_ASSERT_TRUE(controller.startPump());
  mock_millis_val += PUMP_WATCHDOG_MS;
  controller.update();

  TEST_ASSERT_FALSE(controller.isRunning());
  TEST_ASSERT_EQUAL(PUMP_WATCHDOG_TRIGGERED, controller.state());
}

void testAllConditionsAllowWatering() {
  IrrigationController controller;
  const SensorData data = validDryReading();
  mock_millis_val = PUMP_COOLDOWN_MS + 1;

  for (uint8_t i = 1; i < DECISION_DEBOUNCE_READINGS; ++i) {
    TEST_ASSERT_FALSE(controller.evaluate(data).shouldWater);
  }
  TEST_ASSERT_TRUE(controller.evaluate(data).shouldWater);
}

void setUp() { mock_millis_val = 0; }

void tearDown() {}

int main() {
  UNITY_BEGIN();
  RUN_TEST(testSoilMoistureMapping);
  RUN_TEST(testInvalidReadingHoldsPump);
  RUN_TEST(testWetSoilHoldsPump);
  RUN_TEST(testDryReadingMustPassDebounce);
  RUN_TEST(testUnsafeTemperatureHoldsPump);
  RUN_TEST(testUnsafeHumidityHoldsPump);
  RUN_TEST(testEmptyTankHoldsPump);
  RUN_TEST(testCooldownHoldsPump);
  RUN_TEST(testEarlyStopStartsCooldown);
  RUN_TEST(testStoppingIdlePumpDoesNotStartCooldown);
  RUN_TEST(testWatchdogStopsAndLocksPump);
  RUN_TEST(testAllConditionsAllowWatering);
  return UNITY_END();
}
