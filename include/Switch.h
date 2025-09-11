#ifndef SWITCH_H
#define SWITCH_H

#include "types.h"

/**
 * @class Switch
 * @brief Handles switch input.
 *
 * This class provides a simple abstraction for reading the state
 * of a switch. It supports inverted logic, which is useful when
 * the switch is wired with pull-up resistors.
 */
class Switch
{
private:
    PinNumber switchPin; ///< GPIO pin connected to the switch
    bool inverted;       ///< Whether the switch logic is inverted

public:
    /**
     * @brief Construct a new Switch object
     * @param pin GPIO pin number connected to the switch
     * @param inverted Set true if switch logic is inverted (default: true)
     */
    Switch(PinNumber pin, bool inverted = true);

    /**
     * @brief Check if the switch is currently pressed.
     * @return true if pressed,
     * @return false otherwise
     */
    bool isPressed() const;
};

#endif
