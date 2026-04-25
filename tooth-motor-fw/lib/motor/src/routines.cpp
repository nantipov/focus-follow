#include "routines.h"
#include "routine_types.h"
#include "motor_app_settings.h"


void initCalibration(State &state) {
    state.setRoutine(Routine::CALIBRATE);
    state.getCalibrationRoutineData().phase = CalibrationPhase::FINDING_ZERO;
    state.setMaxStepPosition(__UINT32_MAX__);
    state.setTargetStepPosition(0);
    state.overrideCurrentStepPosition(state.getMaxStepPosition());
    state.setMaxStepsPerSecond(MAX_CALIBRATION_SPEED_STEPS_S);
    state.setCalibrated(false);
}

void calibrate(State &state) {
    CalibrationRoutineData & data = state.getCalibrationRoutineData();
    
    if (data.phase == CalibrationPhase::FINDING_ZERO) {
        if (state.isStepsMismatch() || state.getCurrentStepPosition() == 0) {
            // left boundary is reached
            state.overrideCurrentStepPosition(0 + STEPS_PER_HALL_EFFECT_CHANGE);

            data.phase = CalibrationPhase::FINDING_MAX;
            state.setTargetStepPosition(state.getMaxStepPosition());

            state.resetStepsMismatchStats();
        }
        //todo: implement timeout to prevent infinite loop - switch to FAILED state?
    } else if (data.phase == CalibrationPhase::FINDING_MAX) {
        if (state.isStepsMismatch() || state.getCurrentStepPosition() == state.getMaxStepPosition()) {
            // right boundary is reached
            state.setMaxStepPosition(state.getCurrentStepPosition() - STEPS_PER_HALL_EFFECT_CHANGE);
            data.phase = CalibrationPhase::GOING_TO_MIDDLE;
            state.setTargetStepPosition(state.getMaxStepPosition() / 2);

            state.resetStepsMismatchStats();
        }
        //todo: implement timeout to prevent infinite loop - switch to FAILED state?
    } else if (data.phase == CalibrationPhase::GOING_TO_MIDDLE) {
        if (state.getCurrentStepPosition() == state.getTargetStepPosition()) {
            // calibration is done
            data.phase = CalibrationPhase::DONE;
            state.setRoutine(Routine::IDLE);
            state.setMaxStepsPerSecond(MAX_CRUISE_SPEED_STEPS_S);
            state.setCalibrated(true);
        } else if (state.isStepsMismatch()) {
            // move into "failed" state
            state.setRoutine(Routine::IDLE);
            state.setFailed(true);
        }
        //todo: implement timeout to prevent infinite loop - switch to FAILED state?
    }
}

uint32_t convertUniPositionToMotorSteps(State &state, uint16_t uniPosition) {
    // convert uni position (0-65000) to motor steps
    return (uint32_t) uniPosition * state.getMaxStepPosition() / 65000;
}

void initSteering(State &state, uint16_t targetUniPosition) {
    if (!state.isCalibrated()) {
        return;
    }

    uint32_t motorPosition = convertUniPositionToMotorSteps(state, targetUniPosition);
    state.setTargetStepPosition(motorPosition);
    state.setMaxStepsPerSecond(MAX_CRUISE_SPEED_STEPS_S);
    state.setRoutine(Routine::STEERING);
}

void steer(State &state) {
    if (state.getCurrentStepPosition() == state.getTargetStepPosition()) {
        state.setRoutine(Routine::IDLE);
    } else if (state.isStepsMismatch()) {
        state.setRoutine(Routine::IDLE);
        state.setFailed(true);
    }
}
