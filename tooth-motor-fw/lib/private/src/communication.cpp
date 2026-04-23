#include "communication.h"
#include "settings.h"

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

uint8_t Communication::getMode() {
    return this->hardware.getMode();
}

void Communication::setMode(uint8_t mode) {
    this->hardware.setMode(mode);
}

uint16_t Communication::getPosition() {
    return this->hardware.getPosition();
}
