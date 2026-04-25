#ifndef MOTOR_H_
#define MOTOR_H_

#pragma once

#include "state.h"
#include "hardware.h"

class Motor {

    public:
    Motor(BoardHardware &hardware, int16_t pinEnable, int16_t pinDirection, int16_t pinStep, State &state);

    void init();
    void act();

    private:

    void enable();
    void disable();

    void setDirection(bool forward);
    void step();

    BoardHardware &hardware;
    State &state;

    int16_t pinEnable;
    int16_t pinDirection;
    int16_t pinStep;

    uint32_t stepsMS[2] = {0, 0};

    bool isForwardDirection;
    bool isEnabled;

    uint32_t lastStepDoneMills;

};

bool canStep(uint32_t stepsTimeMS[], uint32_t currentTimeMS, uint32_t velocitySMax, uint32_t accelerationS2Max, uint32_t stepsLeft);

#endif
