#ifndef LIGHT_H_
#define LIGHT_H_

#pragma once

#include "hardware.h"
#include "state.h"

class Light {
    
    public:
    Light(LedHardware &hardware, int16_t ledPin, State &state);

    void init();

    void off();
    void flat();
    void blink();
    void rgb(uint8_t r, uint8_t g, uint8_t b);

    void fillRed();
    void fillYellow();
    void fillGreen();
    void fillBlue();

    void act();

    private:
    int16_t ledPin;
    LedHardware &hardware;
    State &state;

    bool isEnabled = false;
    bool isBlinking = false;

    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;

    uint16_t cycleCounter;
};

#endif
