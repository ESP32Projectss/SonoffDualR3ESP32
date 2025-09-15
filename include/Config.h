/**
 * @file Config.h
 * @brief Contains global project configuration constants, pin assignments,
 *        and CSE7761 register/command definitions.
 *
 * This file defines:
 * - Project version string
 * - Hardware pin mappings for status LED, push button, relays, LEDs, and switches
 * - Number of supported channels
 * - CSE7761 register addresses for UART communication
 * - CSE7761 special command constants
 */
#include <cstdint>
#ifndef CONFIG_H
#define CONFIG_H

#define PROJECT_VERSION "v1.0.0"

// ==================== Hardware Pin Assignments ====================
#define STATUS_LED_PIN 13
#define PUSH_BUTTON_PIN 0
#define RELAY1_PIN 27
#define LED1_PIN 27
#define RELAY2_PIN 14
#define LED2_PIN 14
#define SWITCH1_PIN 32
#define SWITCH2_PIN 33
#define UART_RX_PIN 26
#define UART_TX_PIN 25

#define CSE7761_BAUD 38400
#define NUM_CHANNELS 2

// ==================== CSE7761 Register Addresses ====================
namespace CSE7761Reg
{
    constexpr uint8_t COEFF_CHKSUM = 0x6F;
    constexpr uint8_t RMS_IAC = 0x70;
    constexpr uint8_t RMS_IBC = 0x71;
    constexpr uint8_t RMS_UC = 0x72;
    constexpr uint8_t POWER_PAC = 0x73;
    constexpr uint8_t POWER_PBC = 0x74;
    constexpr uint8_t POWER_SC = 0x75;
    constexpr uint8_t ENERGY_AC = 0x76;
    constexpr uint8_t ENERGY_BC = 0x77;
}

// =================== Special Commands ===================
namespace CSE7761Cmd
{
    constexpr uint8_t SPECIAL = 0xEA;
    constexpr uint8_t ENABLE_WR = 0xE5;
    constexpr uint8_t DISABLE_WR = 0xDC;
    constexpr uint8_t CHANNEL_A = 0x5A;
    constexpr uint8_t CHANNEL_B = 0xA5;
    constexpr uint8_t RESET = 0x96;
}

#endif
