#ifndef ROUTINES_H_
#define ROUTINES_H_

#pragma once

#include "state.h"

void initCalibration(State &state);
void calibrate(State &state);

void initSteering(State &state, uint16_t targetUniPosition);
void steer(State &state);

#endif
