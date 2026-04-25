#include "motor_communication.h"

MotorCommunication::MotorCommunication(CommunicationHardware &hardware) : Communication(hardware) {
    
}

uint8_t MotorCommunication::getMode() {
    return this->hardware.getMode();
}

void MotorCommunication::setMode(uint8_t mode) {
    this->hardware.setMode(mode);
}

uint16_t MotorCommunication::getPosition() {
    return this->hardware.getPosition();
}
