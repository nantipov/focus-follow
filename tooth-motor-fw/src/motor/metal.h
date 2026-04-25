#if defined(ARDUINO) && defined(APP_MOTOR)

#ifndef METAL_H
#define METAL_H

#pragma once

#include <Arduino.h>

#include <Adafruit_NeoPixel.h>

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#include "hardware.h"

class Metal : public BoardHardware {
    public:
    
    void pinModeOutput(uint8_t pin) override;
    void pinModeInput(uint8_t pin) override;
    void attachInterrupt(uint8_t pin, void (*intRoutine)(void), int mode) override;
    void digitalWrite(uint8_t pin, uint8_t val) override;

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

class Bluetooth : public CommunicationHardware {
    public:
    void init() override;

    bool isFailed() override;
    bool isConnected() override;

    uint8_t getMode() override;
    void setMode(uint8_t mode) override;
    uint16_t getPosition() override;

    void setFailed(bool failed);
    void setConnected(bool connected);

    private:
    bool failed = false;
    bool connected = false;

    BLECharacteristic *pPositionCharacteristic;
    BLECharacteristic *pModeCharacteristic;
};

class ServerCallBacks : public BLEServerCallbacks {
    public:
    ServerCallBacks(Bluetooth &bluetooth);
    void onConnect(BLEServer* pServer) override;
    void onDisconnect(BLEServer* pServer) override;

    private:
    Bluetooth &bluetooth;
};


#endif // METAL_H

#endif // ARDUINO && APP_MOTOR
