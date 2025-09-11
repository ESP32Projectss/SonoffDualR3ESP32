#include "Channel.h"

/**
 * @brief Channel constructor.
 *
 * Initializes relay, LED, and switch objects with the provided pin numbers
 * and inversion settings.
 */
Channel::Channel(PinNumber relayPin, PinNumber ledPin, PinNumber switchPin,
                 bool relayInverted, bool ledInverted, bool switchInverted)
    : relay(relayPin, relayInverted),
      led(ledPin, ledInverted),
      switchButton(switchPin, switchInverted) {}

/**
 * @brief Turn the channel ON (relay + LED).
 */
void Channel::turnOn()
{
    relay.turnOn();
    led.turnOn();
}

/**
 * @brief Turn the channel OFF (relay + LED).
 */
void Channel::turnOff()
{
    relay.turnOff();
    led.turnOff();
}

/**
 * @brief Toggle the channel state.
 *
 * Relay state is toggled and LED updated accordingly.
 */
void Channel::toggle()
{
    relay.toggle();
    relay.isOn() ? led.turnOn() : led.turnOff();
}

/**
 * @brief Check if the channel is ON.
 * @return true if relay is ON
 */
bool Channel::isOn() const
{
    return relay.isOn();
}

/**
 * @brief Check if the switch is pressed.
 * @return true if pressed, false otherwise
 */
bool Channel::isSwitchPressed() const
{
    return switchButton.isPressed();
}
