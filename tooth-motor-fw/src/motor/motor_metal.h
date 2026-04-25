#if defined(ARDUINO) && defined(APP_MOTOR)

#ifndef MOTOR_METAL_H
#define MOTOR_METAL_H

#pragma once

#include <Arduino.h>

#include <Adafruit_NeoPixel.h>

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#include "hardware.h"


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


#endif // MOTOR_METAL_H

#endif // ARDUINO && APP_MOTOR
