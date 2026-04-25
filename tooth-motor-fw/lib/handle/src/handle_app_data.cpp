#include "handle_app_data.h"

void HandleAppData::handleHall1() {
    this->counterHall1++;
    if (this->counterHall1 > this->counterHall2) {
        if (this->dialPosition == UINT16_MAX) {
            this->dialPosition = UINT16_MAX;
        } else {
            this->dialPosition++;
        }
    }
}

void HandleAppData::handleHall2() {
    this->counterHall2++;
    if (this->counterHall2 > this->counterHall1) {
        if (this->dialPosition == 0) {
            this->dialPosition = 0;
        } else {
            this->dialPosition--;
        }
    }
}

void HandleAppData::handleButton1() {
    // Implementation for handling button 1
}

void HandleAppData::handleButton2() {
    // Implementation for handling button 2
}
