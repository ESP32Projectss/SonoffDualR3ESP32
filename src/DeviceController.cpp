#include "DeviceController.h"

DeviceController::DeviceController(int relayPins[], int ledPins[], int switchPins[])
    : channel{
          Channel(relayPins[0], ledPins[0], switchPins[0]),
          Channel(relayPins[1], ledPins[1], switchPins[1])}
{
}

void DeviceController::turnAllOn()
{
    channel[0].turnOn();
    channel[1].turnOn();
}

void DeviceController::turnAllOff()
{
    channel[0].turnOff();
    channel[1].turnOff();
}

void DeviceController::toggleChannel(int index)
{
    if (index < 0 || index >= 2)
        return;

    channel[index].toggle();
}

bool DeviceController::isAnyOn()
{
    return channel[0].isOn() || channel[1].isOn();
}

bool DeviceController::getChannelStatus(int index)
{
    if (index < 0 || index >= 2)
        return false;
    else
        return channel[index].isOn();
}
bool DeviceController::isSwitchPressed(int index)
{
    if (index < 0 || index >= 2)
        return false;
    else
        return channel[index].isSwitchPressed();
}