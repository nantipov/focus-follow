
#include <math.h>

#include "motor.h"
#include "motor_app_settings.h"
#include "hardware.h"

Motor::Motor(BoardHardware &hardware, int16_t pinEnable, int16_t pinDirection, int16_t pinStep, State &state) : hardware(hardware), state(state) {
    this->hardware = hardware;
    this->pinEnable = pinEnable;
    this->pinDirection = pinDirection;
    this->pinStep = pinStep;
    this->state = state;
}

void Motor::init() {
    this->hardware.pinModeOutput(pinEnable);
    this->hardware.pinModeOutput(pinDirection);
    this->hardware.pinModeOutput(pinStep);
    this->disable();
}

void Motor::enable() {
    this->hardware.digitalWrite(this->pinEnable, 0);
    this->isEnabled = true;
}

void Motor::disable() {
    this->hardware.digitalWrite(this->pinEnable, 1);
    this->isEnabled = false;
}

void Motor::setDirection(bool forward) {
    this->hardware.digitalWrite(this->pinDirection, forward ? 1 : 0);
    this->isForwardDirection = forward;
}

void Motor::step() {
    this->hardware.digitalWrite(this->pinStep, 1);
    this->hardware.delayMicroseconds(2);
    this->hardware.digitalWrite(this->pinStep, 0);
    this->hardware.delayMicroseconds(2);    
}

void Motor::act() {
    if (
        (
            this->state.getRoutine() == Routine::CALIBRATE ||
            this->state.getRoutine() == Routine::STEERING
        ) && this->state.getCurrentStepPosition() != this->state.getTargetStepPosition()
    ) {
        bool isHeadingForward = this->state.getCurrentStepPosition() < this->state.getTargetStepPosition();

        if (!this->isEnabled) {
            this->enable();
        }
        if (this->isForwardDirection != isHeadingForward) {
            this->setDirection(isHeadingForward);
        }

        uint32_t stepsLeft = 0;
        if (state.getTargetStepPosition() > state.getCurrentStepPosition()) {
            stepsLeft = state.getTargetStepPosition() - state.getCurrentStepPosition();
        } else {
            stepsLeft = state.getCurrentStepPosition() - state.getTargetStepPosition();
        }

        uint32_t currentTime = this->hardware.millis();
        if (canStep(this->stepsMS, currentTime, state.getMaxStepsPerSecond(), MAX_ACCELERATION_STEPS_S_2, stepsLeft)) {
            this->step();

            state.addSteps(isHeadingForward ? 1 : -1);
            this->lastStepDoneMills = currentTime;

            if (this->stepsMS[0] == 0) {
                this->stepsMS[0] = currentTime;
            } else if (this->stepsMS[1] == 0) {
                this->stepsMS[1] = currentTime;
            } else {
                this->stepsMS[0] = this->stepsMS[1];
                this->stepsMS[1] = currentTime;
            }
        }
    } else {
        this->stepsMS[0] = 0;
        this->stepsMS[1] = 0;
        if (this->isEnabled && this->hardware.millis() - this->lastStepDoneMills > MAX_MOTOR_IDLE_TIME_MS) {
            this->disable();
        }
    }
}

bool canStep(uint32_t stepsTimeMS[], uint32_t currentTimeMS, uint32_t velocitySMax, uint32_t accelerationS2Max, uint32_t stepsLeft) {
    // first measurement, always allow to step
    if (stepsTimeMS[0] == 0) {
        return true;
    }
    
    // second measurement, check whether
    // - velocity exceed max threshold, and
    // - acceleration exceed max threshold againt zero velocity at previous step
    if (stepsTimeMS[1] == 0) {
        uint32_t timeDelta = currentTimeMS - stepsTimeMS[0];
        float_t v1sec = 1000 / timeDelta;
        float_t wsec2 = v1sec / timeDelta; // v1 against 0
        return v1sec <= velocitySMax && wsec2 <= accelerationS2Max;
    }

    // normal acceleration, check v2 and w as acceleration v2 against v1

    float_t v2sec = 1000 / (currentTimeMS - stepsTimeMS[1]);
    if (v2sec > velocitySMax) {
        return false;
    }

    float_t v1sec = 1000 / (stepsTimeMS[1] - stepsTimeMS[0]);
    float_t wsec2 = (v2sec - v1sec) * 1000 / (currentTimeMS - stepsTimeMS[1]);
    if (wsec2 > accelerationS2Max) {
        return false;
    }

    // check if it is time to brake
    float_t secondsToStop = stepsLeft / v2sec;
    float_t wsec2brake = v2sec / secondsToStop; // v2 against 0
    if (wsec2brake > accelerationS2Max) {
        return false;
    }

    // all checks passed, allow to step
    return true;
}
