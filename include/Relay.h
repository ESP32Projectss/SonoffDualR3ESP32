

#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>
class Relay
{
private:
    int relayPin;
    bool inverted;
    bool state;

public:
    Relay(int pin, bool inverted = true);
    void turnOn();
    void turnOff();
    void toggle();
    bool isOn();
};

#endif
