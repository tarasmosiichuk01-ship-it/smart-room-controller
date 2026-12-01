#pragma once

#include "driver/gpio.h"

class Led {
public:
    explicit Led(gpio_num_t pin);
    ~Led();

    Led(const Led &) = delete;
    Led &operator=(const Led &) = delete;

    void on();
    void off();
    void toggle();
    bool is_on() const;

private:
    gpio_num_t pin_;
    bool is_on_ = false;
};