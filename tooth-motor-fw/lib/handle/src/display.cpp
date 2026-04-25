#include "display.h"

Display::Display(DisplayHardware& hardware) : hardware(hardware) {
    this->hardware = hardware;
}

void Display::init() {
    hardware.init();
}


