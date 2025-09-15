#ifndef CSE7761_H
#define CSE7761_H

#include <Arduino.h>
#include "Config.h"
#include "types.h"
class CSE7761
{
public:
    CSE7761(HardwareSerial &serialPort, uint32_t baud = 38400);

    void begin();
    void reset();
    void selectChannelA();
    void selectChannelB();
    void enableWrite();
    void disableWrite();

    uint32_t readRegister(uint8_t reg, uint8_t bytes = 3);
    void writeRegister(uint8_t reg, uint32_t value, uint8_t bytes);

    float getVoltage();
    float getCurrentA();
    float getCurrentB();
    float getPowerA();
    float getPowerB();
    float getEnergyA();
    float getEnergyB();

private:
    HardwareSerial &uart;
    uint32_t baudRate;

    void sendCommand(uint8_t cmd);
};

#endif
