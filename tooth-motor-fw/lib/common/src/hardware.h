#ifndef HARDWARE_H_
#define HARDWARE_H_

#pragma once

#include <stdint.h>
#include <queue>
#include <functional>
#include <optional>

class BoardHardware {
    public:

    virtual void pinModeOutput(uint8_t pin) = 0;
    virtual void pinModeInput(uint8_t pin) = 0;
    virtual void attachInterrupt(uint8_t pin, void (*intRoutine)(void), int mode) = 0;
    virtual void digitalWrite(uint8_t pin, uint8_t val) = 0;
    virtual uint16_t analogRead(uint8_t pin) = 0;

    virtual void delayMicroseconds(uint32_t us) = 0;
    virtual void delay(uint32_t ms) = 0;
    virtual unsigned long millis() = 0;

};

class LedHardware {
    public:

    virtual void init(int16_t ledPin) = 0;
    virtual void rgb(uint8_t r, uint8_t g, uint8_t b) = 0;
};

const uint8_t MODE_IDLE = 0x00;
const uint8_t MODE_CALIBRATE = 0x01;
const uint8_t MODE_SET_POSITION = 0x02;

class CommunicationHardware {
    public:

    virtual void init() = 0;

    virtual bool isFailed() = 0;
    virtual bool isConnected() = 0;
    
    virtual uint8_t getMode() = 0;
    virtual void setMode(uint8_t mode) = 0;
    virtual uint16_t getPosition() = 0;
};

class DisplayHardware {
    public:

    virtual void init() = 0;
};

#endif
