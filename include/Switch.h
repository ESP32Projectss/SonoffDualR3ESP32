#ifndef SWITCH_H
#define SWITCH_H

#include <Arduino.h>
class Switch
{
private:
    int switchPin;
    bool inverted;

public:
    Switch(int pin, bool inverted = true);
    bool isPressed();
};

#endif
