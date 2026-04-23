
#include "light.h"

#include "settings.h" //todo: remove after testing

Light::Light(LedHardware &hardware, int16_t ledPin, State &state) : hardware(hardware), state(state) {
    this->ledPin = ledPin;
    this->state = state;
}

void Light::init() {
    this->hardware.init(this->ledPin);
}

void Light::off() {
    this->isEnabled = false;
}

void Light::flat() {
    this->isEnabled = true;
    this->isBlinking = false;
}

void Light::blink() {
    this->isEnabled = true;
    this->isBlinking = true;
}

void Light::rgb(uint8_t r, uint8_t g, uint8_t b) {
    this->red = r;
    this->green = g;
    this->blue = b;
}

void Light::fillRed() {
    this->rgb(255, 0, 0);
}

void Light::fillYellow() {
    this->rgb(255, 255, 0);
}

void Light::fillGreen() {
    this->rgb(0, 255, 0);
}

void Light::fillBlue() {
    this->rgb(0, 0, 255);
}

void Light::act() {
    if (this->isEnabled) {
        if (!this->isBlinking) {
            this->hardware.rgb(this->red, this->green, this->blue);
        } else {
            if (this->cycleCounter % 5000 < 2500) {
                this->hardware.rgb(this->red, this->green, this->blue);
            } else {
                this->hardware.rgb(0, 0, 0);
            }
        }
        this->cycleCounter++;
        if (cycleCounter >= 60000) {
            cycleCounter = 0;
        }
    } else {
        this->hardware.rgb(0, 0, 0);
    }
}
