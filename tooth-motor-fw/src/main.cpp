#if defined(ARDUINO)

#include "app.h"

void setup() {
  appInit();
}

void loop() {
  appMainLoop();
}

#endif // ARDUINO


#if !defined(ARDUINO)

int main() {
    // do nothing
    return 0;
}

#endif // not ARDUINO
