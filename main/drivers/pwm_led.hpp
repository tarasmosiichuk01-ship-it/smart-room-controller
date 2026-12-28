#pragma once

#include <cstdint>

#include "driver/gpio.h"
#include "driver/ledc.h"

class PwmLed {
public:
    static void init_timer(uint32_t frequency_hz);

    PwmLed(gpio_num_t pin, ledc_channel_t channel, bool inverted = false);
    ~PwmLed();

    PwmLed(const PwmLed &) = delete;
    PwmLed &operator=(const PwmLed &) = delete;

    void set_brightness(int percent);
    int brightness() const;

private:
    gpio_num_t pin_;
    ledc_channel_t channel_;
    int brightness_ = 0;
};
