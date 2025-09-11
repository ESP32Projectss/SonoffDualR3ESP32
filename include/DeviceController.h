#ifndef DEVICECONTROLLER_H
#define DEVICECONTROLLER_H

#include <vector>
#include "Channel.h"
#include "config.h"

/**
 * @class DeviceController
 * @brief Manages multiple channels of a Sonoff Dual R3 device.
 *
 * This class controls all channels of the device, allowing
 * batch operations (turn all on/off), toggle individual channels,
 * and read the status of relays and switches.
 */
class DeviceController
{
private:
    std::vector<Channel> channel; ///< Vector holding all channels

public:
    /**
     * @brief Construct a new DeviceController object.
     *
     * Initializes all channels with the given pins.
     *
     * @param relayPins Array of GPIO pins for the relays
     * @param ledPins Array of GPIO pins for the LEDs
     * @param switchPins Array of GPIO pins for the switches
     */
    DeviceController(PinNumber relayPins[], PinNumber ledPins[], PinNumber switchPins[]);

    /**
     * @brief Turn all channels ON (relay + LED)
     */
    void turnAllOn();

    /**
     * @brief Turn all channels OFF (relay + LED)
     */
    void turnAllOff();

    /**
     * @brief Toggle a specific channel.
     *
     * @param index Index of the channel to toggle
     */
    void toggleChannel(size_t index);

    /**
     * @brief Check if any channel is ON.
     * @return true if at least one channel is ON
     * @return false if all channels are OFF
     */
    bool isAnyOn() const;

    /**
     * @brief Get the status of a specific channel.
     * @param index Index of the channel
     * @return true if the channel is ON
     * @return false if the channel is OFF or index is invalid
     */
    bool getChannelStatus(size_t index) const;

    /**
     * @brief Check if the switch of a specific channel is pressed.
     * @param index Index of the channel
     * @return true if the switch is pressed, false otherwise
     */
    bool isSwitchPressed(size_t index) const;
};

#endif
