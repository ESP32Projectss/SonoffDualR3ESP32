#include "DeviceController.h"

/**
 * @brief DeviceController constructor.
 *
 * Initializes all channels using the provided relay, LED, and switch pins.
 */
DeviceController::DeviceController(PinNumber relayPins[], PinNumber ledPins[], PinNumber switchPins[])
{
    for (size_t i = 0; i < NUM_CHANNELS; ++i)
    {
        channel.emplace_back(relayPins[i], ledPins[i], switchPins[i]);
    }
}

/**
 * @brief Turn all channels ON.
 */
void DeviceController::turnAllOn()
{
    for (size_t i = 0; i < NUM_CHANNELS; ++i)
        channel[i].turnOn();
}

/**
 * @brief Turn all channels OFF.
 */
void DeviceController::turnAllOff()
{
    for (size_t i = 0; i < NUM_CHANNELS; ++i)
        channel[i].turnOff();
}

/**
 * @brief Toggle a specific channel.
 */
void DeviceController::toggleChannel(size_t index)
{
    if (index >= NUM_CHANNELS)
        return;
    channel[index].toggle();
}

/**
 * @brief Check if any channel is ON.
 */
bool DeviceController::isAnyOn() const
{
    for (size_t i = 0; i < NUM_CHANNELS; ++i)
        if (channel[i].isOn())
            return true;
    return false;
}

/**
 * @brief Get the status of a specific channel.
 */
bool DeviceController::getChannelStatus(size_t index) const
{
    if (index >= NUM_CHANNELS)
        return false;
    return channel[index].isOn();
}

/**
 * @brief Check if a switch of a specific channel is pressed.
 */
bool DeviceController::isSwitchPressed(size_t index) const
{
    if (index >= NUM_CHANNELS)
        return false;
    return channel[index].isSwitchPressed();
}
