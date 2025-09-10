
#include "Led.h"

Led::Led(int pin, bool inverted) : ledPin(pin), inverted(inverted), state(false)
{
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, inverted ? HIGH : LOW);
}

void Led::turnOn()
{
    digitalWrite(ledPin, inverted ? LOW : HIGH);
    state = true;
}
void Led::turnOff()
{
    digitalWrite(ledPin, inverted ? HIGH : LOW);
    state = false;
}
void Led::toggle()
{
    if (state)
        turnOff();

    else
        turnOn();
}
bool Led::isOn()
{
    return state;
}