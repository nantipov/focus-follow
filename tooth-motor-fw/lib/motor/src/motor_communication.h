#include "communication.h"

class MotorCommunication : public Communication {
    public:
    MotorCommunication(CommunicationHardware &hardware);

    uint8_t getMode();
    void setMode(uint8_t mode);
    uint16_t getPosition();
};
