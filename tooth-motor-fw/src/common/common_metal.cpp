#if defined(ARDUINO)

#include "common_metal.h"

void Metal::pinModeOutput(uint8_t pin) {
    ::pinMode(pin, OUTPUT);
}

void Metal::pinModeInput(uint8_t pin) {
    ::pinMode(pin, INPUT);
}

void Metal::attachInterrupt(uint8_t pin, void (*intRoutine)(void), int mode) {
    ::attachInterrupt(digitalPinToInterrupt(pin), intRoutine, mode);
}

void Metal::digitalWrite(uint8_t pin, uint8_t val) {
    ::digitalWrite(pin, val);
}

uint16_t Metal::analogRead(uint8_t pin) {
    return ::analogRead(pin);
}

void Metal::delayMicroseconds(uint32_t us) {
    ::delayMicroseconds(us);
}

void Metal::delay(uint32_t ms) {
    ::delay(ms);
}

unsigned long Metal::millis() {
    return ::millis();
}

void Pixel::init(int16_t ledPin) {
    this->pixel = Adafruit_NeoPixel(1, ledPin, NEO_RGB + NEO_KHZ800);
    this->pixel.begin();
    this->pixel.setBrightness(20);
}

void Pixel::rgb(uint8_t r, uint8_t g, uint8_t b) {
    this->pixel.setPixelColor(0, this->pixel.Color(r, g, b));
    this->pixel.show();
}

#endif // defined(ARDUINO)
