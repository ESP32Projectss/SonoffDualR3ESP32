#include "Channel.h"

Channel::Channel(int relayPin, int ledPin, int switchPin,
                 bool relayInverted, bool ledInverted, bool buttonInverted)
    : relay(relayPin, relayInverted),
      led(ledPin, ledInverted),
      switchButton(switchPin, buttonInverted) {}

void Channel::turnOn()
{
    relay.turnOn();
    led.turnOn();
}


void Channel::turnOff()
{
    relay.turnOff();
    led.turnOff();
}


void Channel::toggle()
{
    relay.toggle();
    if (relay.isOn())
        led.turnOn();
    else
        led.turnOff();
}


bool Channel::isOn()
{
    return relay.isOn();
}


bool Channel::isSwitchPressed()
{
    return switchButton.isPressed();
}
