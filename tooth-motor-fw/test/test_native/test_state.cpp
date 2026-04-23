#include <unity.h>

#include <state.h>


void test_step_mismatch_does_not_occur_on_low_number_of_steps() {
  State state = State();
  for (int f = 0; f < 50; f++) {
    state.addSteps(1);
  }
  TEST_ASSERT_FALSE(state.isStepsMismatch());
}

void test_step_mismatch_occurs() {
  State state = State();
  for (int f = 0; f < 1600; f++) {
    state.addSteps(1);
  }
  TEST_ASSERT_TRUE(state.isStepsMismatch());
}

void test_step_mismatch_occurs_with_negative_direction() {
  State state = State();
  for (int f = 0; f < 1600; f++) {
    if (f > 800) {
      state.addSteps(-1);
    } else {
      state.addSteps(1);
    }
  }
  TEST_ASSERT_TRUE(state.isStepsMismatch());
}

void test_step_mismatch_does_not_occur() {
  State state = State();
  for (int f = 0; f < 1600; f++) {
    state.addSteps(1);
    if (f % 100 == 0) {
      state.flipHallEffect();
    }
  }
  TEST_ASSERT_FALSE(state.isStepsMismatch());
}

void test_step_mismatch_does_not_occur_with_negative_direction() {
  State state = State();
  for (int f = 0; f < 1600; f++) {
    if (f > 800) {
      state.addSteps(-1);
    } else {
      state.addSteps(1);
    }
    if (f % 100 == 0) {
      state.flipHallEffect();
    }
  }
  TEST_ASSERT_FALSE(state.isStepsMismatch());
}
