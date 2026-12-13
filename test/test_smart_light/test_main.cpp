#include <Arduino.h>
#include <unity.h>
#include "SmartLight.h"

static const uint8_t TEST_PIR_PIN = D5;
static const uint8_t TEST_LDR_PIN = A0;
static const uint8_t TEST_RELAY_PIN = D2;

void setUp(void) {}
void tearDown(void) {}

void test_initial_state_is_off(void) {
  MockSensorReader mock(false, 500);
  SmartLight light(TEST_PIR_PIN, TEST_LDR_PIN, TEST_RELAY_PIN, 450, 10000, false, false, 0, &mock);
  light.begin();

  TEST_ASSERT_FALSE(light.isLightOn());
  TEST_ASSERT_TRUE(light.isEnabled());
  TEST_ASSERT_EQUAL(0, light.getRemainingTime(1000));
}

void test_presence_delay_before_turning_on(void) {
  MockSensorReader mock(true, 200);
  SmartLight light(TEST_PIR_PIN, TEST_LDR_PIN, TEST_RELAY_PIN, 450, 900000UL, false, false, 10000UL, &mock);
  light.begin();

  light.updateAt(1000UL);
  TEST_ASSERT_TRUE(light.isTrackingPresence());
  TEST_ASSERT_EQUAL(0UL, light.getPresenceElapsedTime(1000UL));
  TEST_ASSERT_FALSE(light.isLightOn());

  light.updateAt(10999UL);
  TEST_ASSERT_EQUAL(9999UL, light.getPresenceElapsedTime(10999UL));
  TEST_ASSERT_FALSE(light.isLightOn());

  light.updateAt(11000UL);
  TEST_ASSERT_TRUE(light.isLightOn());
  TEST_ASSERT_EQUAL(900000UL, light.getRemainingTime(11000UL));
}

void test_presence_delay_resets_when_motion_stops_early(void) {
  MockSensorReader mock(true, 200);
  SmartLight light(TEST_PIR_PIN, TEST_LDR_PIN, TEST_RELAY_PIN, 450, 900000UL, false, false, 10000UL, &mock);
  light.begin();

  light.updateAt(1000UL);
  TEST_ASSERT_TRUE(light.isTrackingPresence());

  mock.setMotion(false);
  light.updateAt(7000UL);
  TEST_ASSERT_FALSE(light.isTrackingPresence());
  TEST_ASSERT_FALSE(light.isLightOn());

  mock.setMotion(true);
  light.updateAt(8000UL);
  TEST_ASSERT_EQUAL(0UL, light.getPresenceElapsedTime(8000UL));
  TEST_ASSERT_FALSE(light.isLightOn());

  light.updateAt(17000UL);
  TEST_ASSERT_FALSE(light.isLightOn());

  light.updateAt(18000UL);
  TEST_ASSERT_TRUE(light.isLightOn());
}

void test_hold_duration_15_minutes_auto_off(void) {
  MockSensorReader mock(true, 100);
  const unsigned long fifteenMinMs = 15UL * 60UL * 1000UL;
  SmartLight light(TEST_PIR_PIN, TEST_LDR_PIN, TEST_RELAY_PIN, 400, fifteenMinMs, false, false, 0, &mock);
  light.begin();

  light.updateAt(1000UL);
  TEST_ASSERT_TRUE(light.isLightOn());
  mock.setMotion(false);

  light.updateAt(1000UL + fifteenMinMs - 1UL);
  TEST_ASSERT_TRUE(light.isLightOn());
  TEST_ASSERT_EQUAL(1UL, light.getRemainingTime(1000UL + fifteenMinMs - 1UL));

  light.updateAt(1000UL + fifteenMinMs);
  TEST_ASSERT_FALSE(light.isLightOn());
  TEST_ASSERT_EQUAL(0UL, light.getRemainingTime(1000UL + fifteenMinMs));
}

void test_runtime_config_changes_in_loop(void) {
  MockSensorReader mock(true, 600);
  SmartLight light(TEST_PIR_PIN, TEST_LDR_PIN, TEST_RELAY_PIN, 450, 30000UL, false, false, 10000UL, &mock);
  light.begin();

  light.updateAt(1000UL);
  light.updateAt(12000UL);
  TEST_ASSERT_FALSE(light.isLightOn());

  light.setLightThreshold(700);
  light.setPresenceDelay(5000UL);
  light.setHoldDuration(60000UL);

  light.updateAt(20000UL);
  light.updateAt(24999UL);
  TEST_ASSERT_FALSE(light.isLightOn());

  light.updateAt(25000UL);
  TEST_ASSERT_TRUE(light.isLightOn());
  TEST_ASSERT_EQUAL(60000UL, light.getRemainingTime(25000UL));

  light.setEnabled(false);
  TEST_ASSERT_FALSE(light.isEnabled());
  TEST_ASSERT_FALSE(light.isLightOn());
}

void setup() {
  delay(2000);
  UNITY_BEGIN();

  RUN_TEST(test_initial_state_is_off);
  RUN_TEST(test_presence_delay_before_turning_on);
  RUN_TEST(test_presence_delay_resets_when_motion_stops_early);
  RUN_TEST(test_hold_duration_15_minutes_auto_off);
  RUN_TEST(test_runtime_config_changes_in_loop);

  UNITY_END();
}

void loop() {}