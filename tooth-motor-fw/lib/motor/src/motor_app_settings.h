#ifndef MOTOR_SETTINGS_H_
#define MOTOR_SETTINGS_H_

//todo: move to app


#pragma once


// ------- pins -------

/*
                +-----------+
           5V  -|           |- 21
           GND -|           |- 20
           3V3 -|           |- 19
           0   -|           |- 18
           1   -|           |- 10 - LED
           2   -|           |-  9 - M_FAULT
           3   -|           |-  8 - M_STEP
    HALL - 4   -|           |-  7 - M_DIR
           5   -|           |-  6 - M_ENABLE
                +-----------+

*/

#define PIN_MOTOR_DIR 7
#define PIN_MOTOR_STEP 8
#define PIN_MOTOR_ENABLE 6
#define PIN_MOTOR_FAULT 9
#define PIN_HALL_EFFECT 4

#define PIN_LED   10   // Pin connected to the WS2812 data input

// --------------------

// expose name
#define BLUETHOOTH_DEVICE_NAME "Focus Follow"

// steps per rotation of the motor - 200 steips per rotation, 8 microstepping
// 1600?
#define STEPS_PER_ROTATION 1600

// number of hall effect states per rotation of the motor (8 magnets + 8 gaps)
// 16?
#define HALL_EFFECT_CHANGES_PER_ROTATION 16

// steps per hall effect change
// STEPS_PER_ROTATION / HALL_EFFECT_CHANGES_PER_ROTATION
// 100?
#define STEPS_PER_HALL_EFFECT_CHANGE 100

// disbale motor if idle for more than this time (ms)
#define MAX_MOTOR_IDLE_TIME_MS 5000

// max calibration speed (steps/s)
#define MAX_CALIBRATION_SPEED_STEPS_S STEPS_PER_ROTATION

// max cruise speed (steps/s)
#define MAX_CRUISE_SPEED_STEPS_S STEPS_PER_ROTATION

// max acceleration step (steps/s^2)
#define MAX_ACCELERATION_STEPS_S_2 3000


#endif
