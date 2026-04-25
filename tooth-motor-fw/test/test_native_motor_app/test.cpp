#include <unity.h>
#include "test_motor.h"
#include "test_state.h"

void setUp(void) {
  // set stuff up here
}

void tearDown(void) {
  // clean stuff up here
}


int runUnityTests(void) {
  UNITY_BEGIN();
  
  // motor
  RUN_TEST(test_miss_step_moving_too_fast);
  RUN_TEST(test_allow_step_velocity_within_limit);
  RUN_TEST(test_miss_step_accelrating_too_fast);
  RUN_TEST(test_allow_step_acceleration_within_limit);
  RUN_TEST(test_miss_step_braking);

  // state
  RUN_TEST(test_step_mismatch_does_not_occur_on_low_number_of_steps);
  RUN_TEST(test_step_mismatch_occurs);
  RUN_TEST(test_step_mismatch_occurs_with_negative_direction);
  RUN_TEST(test_step_mismatch_does_not_occur);
  RUN_TEST(test_step_mismatch_does_not_occur_with_negative_direction);
  
  return UNITY_END();
}

int main(void) { 
  return runUnityTests();
}
