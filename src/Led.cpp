#include "Led.h"

/**
 * @brief LED constructor.
 *
 * Initializes the LED pin as an output and sets its initial state to OFF.
 */
Led::Led(PinNumber pin, bool inverted)
    : ledPin(pin), inverted(inverted), state(false)
{
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, inverted ? HIGH : LOW); // OFF state
}

/**
 * @brief Turn the LED on.
 */
void Led::turnOn()
{
    digitalWrite(ledPin, inverted ? LOW : HIGH);
    state = true;
}

/**
 * @brief Turn the LED off.
 */
void Led::turnOff()
{
    digitalWrite(ledPin, inverted ? HIGH : LOW);
    state = false;
}

/**
 * @brief Toggle the LED state.
 */
void Led::toggle()
{
    state ? turnOff() : turnOn();
}

/**
 * @brief Check if the LED is currently ON.
 * @return true if ON, false if OFF
 */
bool Led::isOn() const
{
    return state;
}

/**
 * @brief Blink the LED multiple times.
 *
 * This method toggles the LED state back and forth
 * with a delay between each toggle.
 *
 * @param times Number of times to blink
 * @param delayMs Delay in milliseconds between toggles
 */
void Led::blink(int times, int delayMs)
{
    for (int i = 0; i < times; i++)
    {
        toggle();
        delay(delayMs);
    }
}
