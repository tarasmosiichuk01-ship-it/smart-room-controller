#pragma once

#include "driver/gpio.h"

#include "pwm_led.hpp"

class RgbLed {
public:
    RgbLed(gpio_num_t red_pin, gpio_num_t green_pin, gpio_num_t blue_pin, bool common_anode);

    void set_color(int red, int green, int blue);

private:
    PwmLed red_;
    PwmLed green_;
    PwmLed blue_;
};
