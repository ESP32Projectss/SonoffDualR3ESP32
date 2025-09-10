#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

class Button {
private:
    int buttonPin;
    bool inverted;
    bool lastState;
    unsigned long lastDebounceTime;
    const unsigned long debounceDelay = 50; 

public:
    Button(int pin, bool inverted = true);
    bool isPressed();
};

#endif
