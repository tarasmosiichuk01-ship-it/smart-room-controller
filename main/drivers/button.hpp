#pragma once

#include "driver/gpio.h"

class Button {
public:
    explicit Button(gpio_num_t pin);
    ~Button();

    Button(const Button &) = delete;
    Button &operator=(const Button &) = delete;

    bool is_pressed() const;

private:
    gpio_num_t pin_;
};
