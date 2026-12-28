#pragma once

#include <cstdint>

#include "driver/gpio.h"

class Buzzer {
public:
    explicit Buzzer(gpio_num_t pin);
    ~Buzzer();

    Buzzer(const Buzzer &) = delete;
    Buzzer &operator=(const Buzzer &) = delete;

    void start(uint32_t frequency_hz);
    void stop();
    void beep(uint32_t frequency_hz, uint32_t duration_ms);

private:
    gpio_num_t pin_;
};
