#ifndef DISPLAY_H
#define DISPLAY_H

#pragma once

#include "hardware.h"

class Display {
    public:
    Display(DisplayHardware& hardware);
    void init();

    private:
    DisplayHardware& hardware;
};

#endif // DISPLAY_H
