#ifndef DEVICECONTROLLER_H
#define DEVICECONTROLLER_H

#include "Channel.h"

class DeviceController
{
private:
    Channel channel[2];

public:
    DeviceController(int relayPins[], int ledPins[], int switchPins[]);

    void turnAllOn();
    void turnAllOff();
    void toggleChannel(int index);

    bool isAnyOn();
    bool getChannelStatus(int index);
    bool isSwitchPressed(int index);
};

#endif
