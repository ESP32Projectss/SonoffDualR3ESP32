#include <Arduino.h>
#include "DeviceController.h"
#include "Button.h"
#include "Led.h"
#include "config.h"

/**
 * @brief GPIO pins for relays, LEDs, and switches
 */
PinNumber relayPins[NUM_CHANNELS] = {RELAY1_PIN, RELAY2_PIN};
PinNumber ledPins[NUM_CHANNELS] = {LED1_PIN, LED2_PIN};
PinNumber switchPins[NUM_CHANNELS] = {SWITCH1_PIN, SWITCH2_PIN};

/**
 * @brief Device controller object managing all channels
 */
DeviceController device(relayPins, ledPins, switchPins);

/**
 * @brief Reset button object
 */
Button resetButton(PUSH_BUTTON_PIN);

/**
 * @brief Status LED object
 */
Led statusLed(STATUS_LED_PIN);

/**
 * @brief Arduino setup function.
 *
 * Initializes serial communication and prints startup message.
 */
void setup()
{
    Serial.begin(115200);
    Serial.println("Starting Sonoff Dual R3...");
}

/**
 * @brief Arduino main loop.
 *
 * - Checks if any channel switch is pressed and toggles the corresponding channel.
 * - Checks if reset button is pressed: turns all channels off, blinks status LED, and prints a message.
 */
void loop()
{
    for (size_t i = 0; i < NUM_CHANNELS; ++i)
    {
        if (device.isSwitchPressed(i))
        {
            device.toggleChannel(i);
            delay(250); // debounce for manual switches
        }
    }

    if (resetButton.isPressed())
    {
        if (device.isAnyOn())
        {
            device.turnAllOff();
            statusLed.turnOff();
            Serial.println("All devices turned OFF");
        }

        statusLed.blink(3, 20); // indicate reset button pressed
    }
}