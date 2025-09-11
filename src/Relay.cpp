#include "Relay.h"

/**
 * @brief Relay constructor.
 *
 * Initializes the relay pin as an output and sets its initial state to OFF.
 */
Relay::Relay(PinNumber pin, bool inverted)
    : relayPin(pin), inverted(inverted), state(false)
{
    pinMode(relayPin, OUTPUT);
    digitalWrite(relayPin, inverted ? HIGH : LOW); // OFF state
}

/**
 * @brief Turn the relay on.
 */
void Relay::turnOn()
{
    digitalWrite(relayPin, inverted ? LOW : HIGH);
    state = true;
}

/**
 * @brief Turn the relay off.
 */
void Relay::turnOff()
{
    digitalWrite(relayPin, inverted ? HIGH : LOW);
    state = false;
}

/**
 * @brief Toggle the relay state.
 */
void Relay::toggle()
{
    state ? turnOff() : turnOn();
}

/**
 * @brief Check if the relay is currently ON.
 * @return true if ON, false if OFF
 */
bool Relay::isOn() const
{
    return state;
}
