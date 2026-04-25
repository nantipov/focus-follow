#include "communication.h"


Communication::Communication(CommunicationHardware &hardware) : hardware(hardware) {
    this->hardware = hardware;
}

void Communication::init() {
    this->hardware.init();
}

bool Communication::getConnected() {
    return this->hardware.isConnected();
}

bool Communication::getFailed() {
    return this->hardware.isFailed();
}

