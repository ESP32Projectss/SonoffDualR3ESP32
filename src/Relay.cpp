

#include "Relay.h"

Relay::Relay(int pin, bool inverted) : relayPin(pin), inverted(inverted), state(false)
{
    pinMode(relayPin, OUTPUT);
    digitalWrite(relayPin, inverted ? HIGH : LOW);
}

void Relay::turnOn()
{
    digitalWrite(relayPin, inverted ? LOW : HIGH);
    state = true;
}
void Relay::turnOff()
{
    digitalWrite(relayPin, inverted ? HIGH : LOW);
    state = false;
}
void Relay::toggle()
{
    if (state)
        turnOff();

    else
        turnOn();
}
bool Relay::isOn()
{
    return state;
}