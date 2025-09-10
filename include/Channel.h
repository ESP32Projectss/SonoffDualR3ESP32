#ifndef CHANNEL_H
#define CHANNEL_H

#include "Relay.h"
#include "Led.h"
#include "Switch.h"

class Channel
{
private:
    Relay relay;
    Led led;
    Switch switchButton;

public:
    Channel(int relayPin, int ledPin, int switchPin,
            bool relayInverted = false, bool ledInverted = false, bool switchInverted = true);

    void turnOn();
    void turnOff();
    void toggle();

    bool isOn();
    bool isSwitchPressed();
};

#endif
