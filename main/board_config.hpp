#pragma once

#include <cstdint>

#include "driver/gpio.h"

constexpr gpio_num_t kRedGpio = GPIO_NUM_16;
constexpr gpio_num_t kGreenGpio = GPIO_NUM_17;
constexpr gpio_num_t kBlueGpio = GPIO_NUM_23;
constexpr gpio_num_t kButtonGpio = GPIO_NUM_13;
constexpr gpio_num_t kBuzzerGpio = GPIO_NUM_18;
constexpr gpio_num_t kDhtGpio = GPIO_NUM_4;
constexpr gpio_num_t kLightSensorGpio = GPIO_NUM_34;
constexpr gpio_num_t kMotionSensorGpio = GPIO_NUM_35;
constexpr gpio_num_t kSdaGpio = GPIO_NUM_21;
constexpr gpio_num_t kSclGpio = GPIO_NUM_22;
constexpr gpio_num_t kLightRelayGpio = GPIO_NUM_26;
constexpr gpio_num_t kFanRelayGpio = GPIO_NUM_25;
constexpr uint8_t kLcdAddress = 0x27;
