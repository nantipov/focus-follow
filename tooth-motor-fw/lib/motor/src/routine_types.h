#ifndef ROUTINE_TYPES_H_
#define ROUTINE_TYPES_H_

#pragma once

enum class Routine {
    CALIBRATE,
    STEERING,
    IDLE
};

enum class CalibrationPhase {
    FINDING_ZERO,
    FINDING_MAX,
    GOING_TO_MIDDLE,
    DONE
};

class CalibrationRoutineData {
    public:
    CalibrationPhase phase;
};

#endif
