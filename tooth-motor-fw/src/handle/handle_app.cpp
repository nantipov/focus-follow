#if defined(ARDUINO) && defined(APP_HANDLE)

#include "app.h"

#include <Arduino.h>
#include "handle_app_settings.h"
#include "handle_app_data.h"
#include "handle_metal.h"
#include "../common/common_metal.h"


namespace {
    HandleAppData appData;
    Metal metal;
}

void handleHallEffect1() {
    appData.handleHall1();
}

void handleHallEffect2() {
    appData.handleHall2();
}

void handleButton2() {
    appData.handleButton2();
}

void handleButton1() {
    appData.handleButton1();
}

void appInit() {
  metal.attachInterrupt(digitalPinToInterrupt(PIN_HALL_EFFECT_1), handleHallEffect1, HIGH);
  metal.attachInterrupt(digitalPinToInterrupt(PIN_HALL_EFFECT_2), handleHallEffect2, HIGH);
  metal.attachInterrupt(digitalPinToInterrupt(PIN_BUTTON_1), handleButton1, HIGH);
  metal.attachInterrupt(digitalPinToInterrupt(PIN_BUTTON_2), handleButton2, HIGH);
}

void appMainLoop() {

}


#endif // defined(ARDUINO) && defined(APP_HANDLE)
