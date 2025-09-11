#ifndef LED_H
#define LED_H

#include "types.h"

/**
 * @class Led
 * @brief Handles LED output.
 *
 * This class abstracts LED output handling for the Sonoff Dual R3 device.
 * It automatically manages the LED logic and supports inverted logic
 * (useful when the LED is wired with pull-up resistors).
 */
class Led
{
private:
    PinNumber ledPin; ///< GPIO pin connected to the LED
    bool inverted;    ///< Whether the LED logic is inverted
    bool state;       ///< Current state of the LED (true = ON, false = OFF)

public:
    /**
     * @brief Construct a new Led object
     * @param pin GPIO pin number connected to the LED
     * @param inverted Set true if LED logic is inverted (default: true)
     */
    Led(PinNumber pin, bool inverted = true);

    /**
     * @brief Turn the LED on.
     */
    void turnOn();

    /**
     * @brief Turn the LED off.
     */
    void turnOff();

    /**
     * @brief Toggle the LED state (on ↔ off).
     */
    void toggle();

    /**
     * @brief Check if the LED is currently on.
     * @return true if the LED is on
     * @return false otherwise
     */
    bool isOn() const;

    /**
     * @brief Blink the LED a given number of times.
     * @param times Number of times to blink
     * @param delayMs Delay in milliseconds between toggles
     */
    void blink(int times, int delayMs);
};

#endif
