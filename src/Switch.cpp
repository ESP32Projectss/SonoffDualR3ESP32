#include "Switch.h"

/**
 * @brief Switch constructor.
 *
 * Initializes the switch pin as an input with pull-up enabled.
 */
Switch::Switch(PinNumber pin, bool inverted)
    : switchPin(pin), inverted(inverted)
{
    pinMode(switchPin, INPUT_PULLUP);
}

/**
 * @brief Check if the switch is pressed.
 *
 * Reads the pin state and applies inversion if needed.
 *
 * @return true if the switch is pressed
 * @return false otherwise
 */
bool Switch::isPressed() const
{
    bool state = digitalRead(switchPin);
    return inverted ? !state : state;
}
