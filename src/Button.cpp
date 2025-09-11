#include "Button.h"

/**
 * @brief Button constructor.
 *
 * Initializes the button pin as an input with pull-up resistor if required.
 */
Button::Button(PinNumber pin, bool inverted)
    : buttonPin(pin), inverted(inverted), lastState(false), lastDebounceTime(0)
{
    pinMode(buttonPin, INPUT_PULLUP);
}

/**
 * @brief Check if the button is pressed (with debounce).
 *
 * This method applies a debounce algorithm to filter out noise when
 * pressing or releasing the button. It returns `true` only on a 
 * valid button press event.
 */
bool Button::isPressed()
{
    bool reading = digitalRead(buttonPin);

    // Invert logic if the button is wired with pull-up
    if (inverted)
        reading = !reading;

    // Check if state has changed
    if (reading != lastState)
    {
        lastDebounceTime = millis();
    }

    // If stable for longer than debounce delay, confirm change
    if ((millis() - lastDebounceTime) > debounceDelay)
    {
        if (reading != lastState)
        {
            lastState = reading;
            if (lastState)
                return true;  // Return true only when pressed
        }
    }

    return false;
}
