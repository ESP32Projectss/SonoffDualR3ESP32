#include "Switch.h"

Switch::Switch(int pin, bool inverted) : switchPin(pin), inverted(inverted)
{
    pinMode(switchPin, INPUT_PULLUP);
}

bool Switch::isPressed()
{
    int state = digitalRead(switchPin);
    return inverted ? (state == LOW) : (state == HIGH);
}
