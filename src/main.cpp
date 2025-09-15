/**
 * @file main.cpp
 * @brief Arduino entry point for Sonoff Dual R3 firmware.
 *
 * Responsibilities:
 * - Initialize UART communication and power measurement IC (CSE7761).
 * - Manage device control through relays, LEDs, and physical switches.
 * - Monitor and respond to reset button events.
 * - Periodically read and log voltage, current, and power measurements.
 *
 * Key components used:
 * - DeviceController : Controls relays and LEDs per channel.
 * - Button           : Handles reset button input.
 * - Led              : Manages status LED behavior.
 * - CSE7761          : Reads voltage, current, power, and energy
 *                      from the CSE7761 power metering chip via UART.
 *
 * Workflow in loop():
 * 1. Check if any channel switch is pressed → toggle relay & LED.
 * 2. Check reset button → turn all channels off & blink status LED.
 * 3. Periodically query CSE7761 → print live measurements to Serial Monitor.
 */

#include <Arduino.h>
#include "DeviceController.h"
#include "Button.h"
#include "Led.h"
#include "Config.h"
#include "CSE7761.h"

// ==================== GPIO Mappings ====================
PinNumber relayPins[NUM_CHANNELS] = {RELAY1_PIN, RELAY2_PIN};
PinNumber ledPins[NUM_CHANNELS] = {LED1_PIN, LED2_PIN};
PinNumber switchPins[NUM_CHANNELS] = {SWITCH1_PIN, SWITCH2_PIN};

// ==================== Core Objects ====================
DeviceController device(relayPins, ledPins, switchPins); ///< Controls relays & LEDs
Button resetButton(PUSH_BUTTON_PIN);                     ///< Reset push button
Led statusLed(STATUS_LED_PIN);                           ///< Status LED

// ==================== Power Meter ====================
CSE7761 powerMeter(Serial2, CSE7761_BAUD); ///< CSE7761 instance on UART2

/**
 * @brief Arduino setup function.
 *
 * Initializes serial communication, prints startup message,
 * and starts the power measurement IC (CSE7761).
 */
void setup()
{
    Serial.begin(115200);
    Serial.println("Starting Sonoff Dual R3...");

    // Initialize CSE7761
    powerMeter.begin();
}

/**
 * @brief Arduino main loop.
 *
 * - Checks if any channel switch is pressed and toggles the corresponding channel.
 * - Checks if reset button is pressed: turns all channels off, blinks status LED, and prints a message.
 * - Reads voltage, current, and power values from CSE7761 every second and prints them.
 */
void loop()
{
    // Handle manual switches
    for (size_t i = 0; i < NUM_CHANNELS; ++i)
    {
        if (device.isSwitchPressed(i))
        {
            device.toggleChannel(i);
            delay(250); // debounce for manual switches
        }
    }

    // Handle reset button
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

    // Periodic CSE7761 readings
    static unsigned long lastRead = 0;
    if (millis() - lastRead > 1000)
    {
        lastRead = millis();

        float voltage = powerMeter.getVoltage();
        float currentA = powerMeter.getCurrentA();
        float currentB = powerMeter.getCurrentB();
        float powerA = powerMeter.getPowerA();
        float powerB = powerMeter.getPowerB();

        Serial.print("Voltage: ");
        Serial.print(voltage);
        Serial.println(" V");
        Serial.print("Current A: ");
        Serial.print(currentA);
        Serial.println(" A");
        Serial.print("Current B: ");
        Serial.print(currentB);
        Serial.println(" A");
        Serial.print("Power A: ");
        Serial.print(powerA);
        Serial.println(" W");
        Serial.print("Power B: ");
        Serial.print(powerB);
        Serial.println(" W");
        Serial.println("----------------------------");
    }
}
