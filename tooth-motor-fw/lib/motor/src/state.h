#ifndef STATE_H_
#define STATE_H_

#pragma once

#include <stdint.h>
#include "routine_types.h"

class State {
    public:
    State();

    void flipHallEffect();
    void setMotorFault();
    void unsetMotorFault();

    void addSteps(int16_t steps);

    void setTargetStepPosition(uint32_t targetStepPosition);
    void setMaxStepPosition(uint32_t maxStepPosition);
    void overrideCurrentStepPosition(uint32_t currentStepPosition);
    void setMaxStepsPerSecond(uint32_t maxStepsPerSecond);

    uint32_t getCurrentStepPosition();
    uint32_t getMaxStepPosition();
    uint32_t getTargetStepPosition();
    uint32_t getMaxStepsPerSecond();

    uint32_t getHallEffectCounter(); //todo: for test purposes only, remove after testing
    uint32_t getTotalStepsMoved(); //todo: for test purposes only, remove after testing
    bool getMotorFault(); //todo: for test purposes only, remove after testing
    void resetStepsMismatchStats();

    void setRoutine(Routine routine);
    Routine getRoutine();

    CalibrationRoutineData & getCalibrationRoutineData();
    
    bool isStepsMismatch();

    void setFailed(bool failed);
    bool isFailed();

    bool isCalibrated();
    void setCalibrated(bool calibrated);


    private:
    Routine routine;
    CalibrationRoutineData calibrationRoutineData;

    uint32_t currentStepPosition;
    uint32_t maxStepPosition;
    uint32_t targetStepPosition;
    uint32_t maxStepsPerSecond;

    bool motorFault = false;
    uint32_t totalStepsMoved;
    uint32_t hallEffectCounter;

    bool failed = false;
    bool calibrated = false;
};


#endif
