#include "CSE7761.h"

CSE7761::CSE7761(HardwareSerial &serialPort, uint32_t baud)
    : uart(serialPort), baudRate(baud) {}

void CSE7761::begin()
{
    uart.begin(baudRate);
    reset();
}

void CSE7761::sendCommand(uint8_t cmd)
{
    uart.write(CSE7761Cmd::SPECIAL);
    uart.write(cmd);
}

uint32_t CSE7761::readRegister(uint8_t reg, uint8_t bytes)
{

    uart.write(0xA5);
    reg = reg & 0x7F;
    uart.write(reg);

    uint8_t response[6];
    int received = uart.readBytes(response, bytes + 1);
    if (received < bytes + 1)
    {
        return 0;
    }

    uint8_t sum = 0;
    sum += 0xA5;
    sum += reg;
    for (uint8_t i = 0; i < bytes; i++)
    {
        sum += response[i];
    }
    uint8_t calcChecksum = ~sum;
    if (response[bytes] != calcChecksum)
    {
        return 0;
    }

    uint32_t value = 0;
    for (uint8_t i = 0; i < bytes; i++)
    {
        value = (value << 8) | response[i];
    }

    return value;
}

void CSE7761::writeRegister(uint8_t reg, uint32_t value, uint8_t bytes)
{
    uint8_t frame[8];
    uint8_t len = 0;

    frame[len++] = 0xA5;
    reg = (reg & 0x7F) | 0x80;
    frame[len++] = reg;

    for (int8_t i = bytes - 1; i >= 0; i--)
    {
        frame[len++] = (value >> (8 * i)) & 0xFF;
    }

    uint8_t sum = 0;
    for (uint8_t i = 0; i < len; i++)
    {
        sum += frame[i];
    }
    frame[len++] = ~sum;

    uart.write(frame, len);
}

float CSE7761::getVoltage()
{
    uint32_t raw = readRegister(CSE7761Reg::RMS_UC, 3);
    return raw * 1.0f;
}

float CSE7761::getCurrentA()
{
    uint32_t raw = readRegister(CSE7761Reg::RMS_IAC, 3);
    return raw * 1.0f;
}

float CSE7761::getCurrentB()
{
    uint32_t raw = readRegister(CSE7761Reg::RMS_IBC, 3);
    return raw * 1.0f;
}

float CSE7761::getPowerA()
{
    uint32_t raw = readRegister(CSE7761Reg::POWER_PAC, 3);
    return raw * 1.0f;
}

float CSE7761::getPowerB()
{
    uint32_t raw = readRegister(CSE7761Reg::POWER_PBC, 3);
    return raw * 1.0f;
}

float CSE7761::getEnergyA()
{
    uint32_t raw = readRegister(CSE7761Reg::ENERGY_AC, 4);
    return raw * 1.0f;
}

float CSE7761::getEnergyB()
{
    uint32_t raw = readRegister(CSE7761Reg::ENERGY_BC, 4);
    return raw * 1.0f;
}

void CSE7761::reset()
{
    sendCommand(CSE7761Cmd::RESET);
}

void CSE7761::selectChannelA()
{
    sendCommand(CSE7761Cmd::CHANNEL_A);
}

void CSE7761::selectChannelB()
{
    sendCommand(CSE7761Cmd::CHANNEL_B);
}

void CSE7761::enableWrite()
{
    sendCommand(CSE7761Cmd::ENABLE_WR);
}

void CSE7761::disableWrite()
{
    sendCommand(CSE7761Cmd::DISABLE_WR);
}
