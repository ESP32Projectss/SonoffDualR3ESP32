#ifndef RELAY_H
#define RELAY_H

#include "types.h"

/**
 * @class Relay
 * @brief Controls a relay output.
 *
 * This class abstracts relay output handling for the Sonoff Dual R3 device.
 * It supports inverted logic (useful when the relay is active-low) and
 * provides methods to turn the relay on, off, or toggle its state.
 */
class Relay
{
private:
    PinNumber relayPin; ///< GPIO pin connected to the relay
    bool inverted;      ///< Whether the relay logic is inverted
    bool state;         ///< Current state of the relay (true = ON, false = OFF)

public:
    /**
     * @brief Construct a new Relay object
     * @param pin GPIO pin number connected to the relay
     * @param inverted Set true if relay logic is inverted (default: true)
     */
    Relay(PinNumber pin, bool inverted = true);

    /**
     * @brief Turn the relay on.
     */
    void turnOn();

    /**
     * @brief Turn the relay off.
     */
    void turnOff();

    /**
     * @brief Toggle the relay state (on ↔ off).
     */
    void toggle();

    /**
     * @brief Check if the relay is currently on.
     * @return true if the relay is on
     * @return false otherwise
     */
    bool isOn() const;
};

#endif
