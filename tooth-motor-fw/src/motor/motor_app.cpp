#if defined(ARDUINO) && defined(APP_MOTOR)

#include "app.h"

#include <Arduino.h>

#include "motor_app_settings.h"
#include "state.h"
#include "motor.h"
#include "light.h"
#include "motor_communication.h"
#include "routines.h"
#include "../common/common_metal.h"
#include "motor_metal.h"


namespace {
  Metal metal;
  Pixel pixel;
  Bluetooth bluetooth;

  State state;

  Motor motor(metal, PIN_MOTOR_ENABLE, PIN_MOTOR_DIR, PIN_MOTOR_STEP, state);
  Light light(pixel, PIN_LED, state);
  MotorCommunication communication(bluetooth);
}

void readCommunication(State &state, MotorCommunication &communication) {
  switch (communication.getMode()) {
    case MODE_CALIBRATE:
      if (state.getRoutine() != Routine::CALIBRATE) {
        initCalibration(state);
      }
      break;
    case MODE_SET_POSITION:
      if (state.getRoutine() != Routine::CALIBRATE) {
        initSteering(state, communication.getPosition());
      }
      break;
    }
}

void routines(State &state, MotorCommunication &communication) {
  switch (state.getRoutine()) {
    case Routine::CALIBRATE:
      calibrate(state);
      break;
    case Routine::STEERING:
      steer(state);
      break;
    case Routine::IDLE:
      communication.setMode(MODE_IDLE);
      break;
  }
}

void illumination(State &state, MotorCommunication &communication, Light &light) {
  if (state.isFailed() || communication.getFailed()) {
    light.fillRed();
    light.blink();
  } else if (state.getRoutine() == Routine::CALIBRATE) {
    light.fillYellow();
    light.blink();
  } else if (state.getRoutine() == Routine::STEERING) {
    light.fillGreen();
    light.flat();
  } else if (!communication.getConnected()) {
    light.fillBlue();
    light.blink();
  } else {
    light.off();
  }
}

void handleHallEffect() {
  state.flipHallEffect();
}

void handleMotorFaultLOW() {
  state.setMotorFault();
}

void handleMotorFaultHIGH() {
  state.unsetMotorFault();
}

void appInit() {
  light.init();
  motor.init();
  communication.init();

  metal.pinModeInput(PIN_HALL_EFFECT);
  metal.pinModeInput(PIN_MOTOR_FAULT);

  metal.attachInterrupt(digitalPinToInterrupt(PIN_HALL_EFFECT), handleHallEffect, CHANGE);
  metal.attachInterrupt(digitalPinToInterrupt(PIN_MOTOR_FAULT), handleMotorFaultLOW, LOW);
  metal.attachInterrupt(digitalPinToInterrupt(PIN_MOTOR_FAULT), handleMotorFaultHIGH, HIGH);

  initCalibration(state); // calibrate on startup
}

void appMainLoop() {
  // read & decide  
  readCommunication(state, communication);

  routines(state, communication);
  illumination(state, communication, light);

  // act & write
  light.act();
  motor.act();
}


#endif // ARDUINO && APP_MOTOR



