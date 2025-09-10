
#ifndef LED_H
#define LED_H

#include <Arduino.h>
class Led
{
private:
    int ledPin;
    bool inverted;
    bool state;

public:
    Led(int pin, bool inverted =true);
    void turnOn();
    void turnOff();
    void toggle();
    bool isOn();
};

#endif
