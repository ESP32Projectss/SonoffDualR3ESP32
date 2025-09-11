#ifndef BUTTON_H
#define BUTTON_H

#include "types.h"

/**
 * @class Button
 * @brief Handles button input with debounce support.
 *
 * This class abstracts button input handling for the Sonoff Dual R3 device.
 * It automatically manages debounce logic and supports inverted logic 
 * (useful when the button is wired with pull-up resistors).
 */
class Button
{
private:
    PinNumber buttonPin;              ///< GPIO pin connected to the button
    bool inverted;                    ///< Whether the button logic is inverted
    bool lastState;                   ///< Last stable state of the button
    unsigned long lastDebounceTime;   ///< Last time the button input was toggled
    const unsigned long debounceDelay = 50; ///< Debounce delay in milliseconds

public:
    /**
     * @brief Construct a new Button object
     * @param pin GPIO pin number connected to the button
     * @param inverted Set true if button logic is inverted (default: true)
     */
    Button(PinNumber pin, bool inverted = true);

    /**
     * @brief Check if the button has been pressed.
     *
     * Handles debouncing internally. Returns true only once per press 
     * when the button transitions from not pressed to pressed.
     *
     * @return true if the button was pressed
     * @return false otherwise
     */
    bool isPressed();
};

#endif
