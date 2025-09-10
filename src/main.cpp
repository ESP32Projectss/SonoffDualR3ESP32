#include <Arduino.h>
#include "DeviceController.h"
#include "Button.h"
#include "Led.h"
#include "config.h"

int relayPins[2] = {RELAY1_PIN, RELAY2_PIN};
int ledPins[2] = {LED1_PIN, LED2_PIN};
int switchPins[2] = {SWITCH1_PIN, SWITCH2_PIN};

DeviceController device(relayPins, ledPins, switchPins);
Button button(PUSH_BUTTON_PIN);
Led statusLed(STATUS_LED_PIN);

void setup()
{
    Serial.begin(115200);
    Serial.println("Starting Sonoff Dual R3...");
}

void loop()
{

    if (device.isSwitchPressed(0))
    {
        device.toggleChannel(0);
        delay(250);
    }

    if (device.isSwitchPressed(1))
    {
        device.toggleChannel(1);
        delay(250);
    }
    if (button.isPressed())
    {
        if (device.isAnyOn())
        {
            device.turnAllOff();
            statusLed.turnOff();
            Serial.println("All devices turned OFF");
        }
        for (int i = 0; i < 3; i++)
        {
            statusLed.toggle();
            delay(20);
        }
    }
}