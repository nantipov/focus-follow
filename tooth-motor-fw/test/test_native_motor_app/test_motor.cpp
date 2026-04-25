#include <unity.h>

#include <motor.h>



void test_miss_step_moving_too_fast() {
  uint32_t maxVSec = 100; // 100 steps per second => 1 step per 10ms
  uint32_t maxWSec2 = 50; // 50 steps per second^2
  uint32_t stepsTimeMS[3] = {10, 15};
  uint32_t currentTimeMS = 20;
  uint32_t stepsLeft = 10000;
  TEST_ASSERT_FALSE(canStep(stepsTimeMS, currentTimeMS, maxVSec, maxWSec2, stepsLeft));
}

void test_allow_step_velocity_within_limit() {
  uint32_t maxVSec = 100; // 100 steps per second => 1 step per 10ms
  uint32_t maxWSec2 = 50; // 50 steps per second^2
  uint32_t stepsTimeMS[3] = {10, 0};
  uint32_t currentTimeMS = 30;
  // v1 = 1 step per 20 ms => 50 steps per second - fine
  uint32_t stepsLeft = 10000;
  TEST_ASSERT_TRUE(canStep(stepsTimeMS, currentTimeMS, maxVSec, maxWSec2, stepsLeft));
}

void test_miss_step_accelrating_too_fast() {
  uint32_t maxVSec = 100; // 100 steps per second => 1 step per 10ms
  uint32_t maxWSec2 = 50; // 50 steps per second^2
  uint32_t stepsTimeMS[3] = {10, 60};
  // v1 = 1 step per 50 ms => 20 steps per second - fine
  uint32_t currentTimeMS = 70;
  // v2 = 1 step per 10 ms => 100 steps per second - fine
  // w = (100 - 20) / (70 - 60) = 80 / 10 = 8 steps per ms => 8000 steps per second^2 - too fast
  uint32_t stepsLeft = 10000;
  TEST_ASSERT_FALSE(canStep(stepsTimeMS, currentTimeMS, maxVSec, maxWSec2, stepsLeft));
}

void test_allow_step_acceleration_within_limit() {
  uint32_t maxVSec = 100; // 100 steps per second => 1 step per 10ms
  uint32_t maxWSec2 = 50; // 50 steps per second^2
  uint32_t stepsTimeMS[3] = {10, 110};
  // v1 = 1 step per 100 ms => 10 steps per second - fine
  uint32_t currentTimeMS = 200;
  // v2 = 1 step per 90 ms => 11 steps per second - fine
  // w = (11 - 10) / 90ms = 11.1 steps per second^2 - fine
  uint32_t stepsLeft = 10000;
  TEST_ASSERT_TRUE(canStep(stepsTimeMS, currentTimeMS, maxVSec, maxWSec2, stepsLeft));
}

void test_miss_step_braking() {
  uint32_t maxVSec = 100; // 100 steps per second => 1 step per 10ms
  uint32_t maxWSec2 = 50; // 50 steps per second^2
  uint32_t stepsTimeMS[3] = {10, 20};
  uint32_t currentTimeMS = 30;
  uint32_t stepsLeft = 10;
  // constant speed of 100 steps per second
  // but need to stop in 10 steps
  // with speed of 100 steps per second, it will take 100 ms
  // w = |(0 - 100)| / 0.1s = 1000 steps per second^2 - too fast
  TEST_ASSERT_FALSE(canStep(stepsTimeMS, currentTimeMS, maxVSec, maxWSec2, stepsLeft));
}

