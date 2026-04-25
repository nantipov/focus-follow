#include <stdint.h>

class HandleAppData {
    public:
    void handleHall1();
    void handleHall2();
    void handleButton1();
    void handleButton2();

    private:
    uint16_t dialPosition = 0;
    uint8_t sliderPosition = 0;

    uint16_t focusPosition = 0;
    uint8_t menuPosition = 0;

    uint16_t counterHall1 = 0;
    uint16_t counterHall2 = 0;

    bool inMenu = false;
};
