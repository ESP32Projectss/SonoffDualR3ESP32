/**
 * @file Config.h
 * @brief Contains global project configuration constants and pin assignments.
 *
 * This file defines:
 * - Project version string
 * - Hardware pin mappings for status LED, push button, relays, LEDs, and switches
 * - Number of supported channels
 */
#ifndef CONFIG_H
#define CONFIG_H

#define PROJECT_VERSION "v1.0.0"

#define STATUS_LED_PIN 13
#define PUSH_BUTTON_PIN 0
#define RELAY1_PIN 27
#define LED1_PIN 27
#define RELAY2_PIN 14
#define LED2_PIN 14
#define SWITCH1_PIN 32
#define SWITCH2_PIN 33

#define NUM_CHANNELS 2

#endif
