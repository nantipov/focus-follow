
#include <math.h>
#include "state.h"
#include "motor_app_settings.h"


State::State() {
    this->currentStepPosition = 0;
    this->totalStepsMoved = 0;
    this->hallEffectCounter = 0;

    this->maxStepPosition = __UINT32_MAX__;
    this->targetStepPosition = 0;
    this->maxStepsPerSecond = MAX_CRUISE_SPEED_STEPS_S;

    this->routine = Routine::IDLE;
    
    this->calibrationRoutineData = CalibrationRoutineData();
    this->calibrationRoutineData.phase = CalibrationPhase::FINDING_ZERO;
}

void State::flipHallEffect() {
    this->hallEffectCounter++;
}

void State::setMotorFault() {
    this->motorFault = true;
}

void State::unsetMotorFault() {
    this->motorFault = false;
}

void State::addSteps(int16_t steps) {
    this->currentStepPosition += steps;
    this->totalStepsMoved += abs(steps);
    if (this->totalStepsMoved > UINT16_MAX) {
        this->resetStepsMismatchStats();
    }
}

void State::setTargetStepPosition(uint32_t targetStepPosition) {
    this->targetStepPosition = targetStepPosition;
}

void State::setMaxStepPosition(uint32_t maxStepPosition) {
    this->maxStepPosition = maxStepPosition;
}

uint32_t State::getCurrentStepPosition() {
    return this->currentStepPosition;
}

uint32_t State::getTargetStepPosition() {
    return this->targetStepPosition;
}

uint32_t State::getMaxStepPosition() {
    return this->maxStepPosition;
}

void State::overrideCurrentStepPosition(uint32_t currentStepPosition) {
    this->currentStepPosition = currentStepPosition;
}

uint32_t State::getMaxStepsPerSecond() {
    return this->maxStepsPerSecond;
}

void State::setMaxStepsPerSecond(uint32_t maxStepsPerSecond) {
    this->maxStepsPerSecond = maxStepsPerSecond;
}

void State::setRoutine(Routine routine) {
    this->routine = routine;
}

Routine State::getRoutine() {
    return this->routine;
}

CalibrationRoutineData & State::getCalibrationRoutineData() {
    return this->calibrationRoutineData;
}

bool State::isStepsMismatch() {
    // we consider it as a steps mismatch if:
    // - motor fault is detected
    // - the total steps moved is more than hall effect changes (with some tolerance)
    return this->motorFault || (
        this->totalStepsMoved >= STEPS_PER_HALL_EFFECT_CHANGE * 2 &&
        this->totalStepsMoved > (this->hallEffectCounter + 2) * STEPS_PER_HALL_EFFECT_CHANGE
    );
}

uint32_t State::getHallEffectCounter() {
    return this->hallEffectCounter;
}


void State::resetStepsMismatchStats() {
    this->hallEffectCounter = 0;
    this->totalStepsMoved = 0;
}

void State::setFailed(bool failed) {
    this->failed = failed;
}

bool State::isFailed() {
    return this->failed;
}

uint32_t State::getTotalStepsMoved() {
    return this->totalStepsMoved;
}

bool State::getMotorFault() {
    return this->motorFault;
}

bool State::isCalibrated() {
    return this->calibrated;
}

void State::setCalibrated(bool calibrated) {
    this->calibrated = calibrated;
}
