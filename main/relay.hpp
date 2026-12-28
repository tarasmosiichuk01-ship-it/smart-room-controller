#pragma once

#include "driver/gpio.h"

class Relay {
public:
    explicit Relay(gpio_num_t pin);
    ~Relay();

    Relay(const Relay &) = delete;
    Relay &operator=(const Relay &) = delete;

    void set(bool on);
    bool is_on() const;

private:
    gpio_num_t pin_;
    bool is_on_ = false;
};
