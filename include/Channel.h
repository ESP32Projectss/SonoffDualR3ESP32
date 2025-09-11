#ifndef CHANNEL_H
#define CHANNEL_H

#include "Relay.h"
#include "Led.h"
#include "Switch.h"

/**
 * @class Channel
 * @brief Represents a control channel consisting of a relay, LED, and switch.
 *
 * A Channel abstracts one controllable unit of the Sonoff Dual R3 device.
 * Each channel includes:
 * - A relay to switch power on/off.
 * - An LED to indicate the channel state.
 * - A switch to manually control the channel.
 *
 * The Channel class synchronizes the relay and LED states
 * and provides methods to interact with the hardware.
 */
class Channel
{
private:
    Relay relay;         ///< Relay controlling the load
    Led led;             ///< LED indicating channel state
    Switch switchButton; ///< Switch to control the channel manually

public:
    /**
     * @brief Construct a new Channel object.
     *
     * @param relayPin GPIO pin connected to the relay
     * @param ledPin GPIO pin connected to the LED
     * @param switchPin GPIO pin connected to the switch
     * @param relayInverted True if relay logic is inverted (default: false)
     * @param ledInverted True if LED logic is inverted (default: false)
     * @param switchInverted True if switch logic is inverted (default: true)
     */
    Channel(PinNumber relayPin, PinNumber ledPin, PinNumber switchPin,
            bool relayInverted = false, bool ledInverted = false, bool switchInverted = true);

    /**
     * @brief Turn the channel on (relay + LED).
     */
    void turnOn();

    /**
     * @brief Turn the channel off (relay + LED).
     */
    void turnOff();

    /**
     * @brief Toggle the channel state.
     *
     * Relay is toggled and LED is updated to match the relay state.
     */
    void toggle();

    /**
     * @brief Check if the channel is currently on.
     * @return true if relay is ON, false otherwise
     */
    bool isOn() const;

    /**
     * @brief Check if the switch is pressed.
     * @return true if pressed, false otherwise
     */
    bool isSwitchPressed() const;
};

#endif
