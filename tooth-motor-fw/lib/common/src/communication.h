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

    protected:
    CommunicationHardware &hardware;
};


#endif
