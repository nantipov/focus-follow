#if defined(ARDUINO) && defined(APP_HANDLE)

#ifndef HANDLE_APP_SETTINGS_H
#define HANDLE_APP_SETTINGS_H

#pragma once

// ------- pins -------

/*
                +-----------+
           5V  -|           |- 21
           GND -|           |- 20
           3V3 -|           |- 19
           0   -|           |- 18
           1   -|           |- 10 - LED
  SLIDER - 2   -|           |-  9 - I2C SCL
  HALL 1 - 3   -|           |-  8 - I2C SDA
  HALL 2 - 4   -|           |-  7 - BUTTON 1
           5   -|           |-  6 - BUTTON 2
                +-----------+

*/

#define PIN_BUTTON_1 7
#define PIN_BUTTON_2 6
#define PIN_HALL_EFFECT_1 3
#define PIN_HALL_EFFECT_2 4
#define PIN_SLIDER 2
#define PIN_I2C_SCL 9
#define PIN_I2C_SDA 8
#define PIN_LED   10   // Pin connected to the WS2812 data input

#endif // HANDLE_APP_SETTINGS_H
#endif // defined(ARDUINO) && defined(APP_HANDLE)
