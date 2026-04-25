#if defined(ARDUINO)

#ifndef COMMON_METAL_H
#define COMMON_METAL_H

#pragma once

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#include "hardware.h"

class Metal : public BoardHardware {
    public:
    
    void pinModeOutput(uint8_t pin) override;
    void pinModeInput(uint8_t pin) override;
    void attachInterrupt(uint8_t pin, void (*intRoutine)(void), int mode) override;
    void digitalWrite(uint8_t pin, uint8_t val) override;
    uint16_t analogRead(uint8_t pin) override;

    void delayMicroseconds(uint32_t us) override;
    void delay(uint32_t ms) override;
    unsigned long millis() override;
};

class Pixel : public LedHardware {
    public:
    void init(int16_t ledPin) override;
    void rgb(uint8_t r, uint8_t g, uint8_t b) override;

    private:
    Adafruit_NeoPixel pixel;
};

#endif // METAL_H
#endif // defined(ARDUINO)
