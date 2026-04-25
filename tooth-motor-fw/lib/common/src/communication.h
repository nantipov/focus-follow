#ifndef COMMUNICATION_H_
#define COMMUNICATION_H_

#pragma once

#include "hardware.h"

class Communication {
    public:
    Communication(CommunicationHardware &hardware);
    
    void init();

    bool getConnected();
    bool getFailed();

    uint8_t getMode();
    void setMode(uint8_t mode);
    uint16_t getPosition();

    private:
    CommunicationHardware &hardware;
};


#endif
