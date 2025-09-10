#include "Button.h"

Button::Button(int pin, bool inverted)
    : buttonPin(pin), inverted(inverted), lastState(false), lastDebounceTime(0)
{
    pinMode(buttonPin, INPUT_PULLUP);
}

bool Button::isPressed()
{
    int reading = digitalRead(buttonPin);
    if (inverted)
        reading = !reading;

    if (reading != lastState)
    {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay)
    {
        if (reading != lastState)
        {
            lastState = reading;
            if (lastState)
                return true;
        }
    }

    return false;
}
