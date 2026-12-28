#pragma once

#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"

struct Dht11Reading {
    int humidity_percent;
    int temperature_tenths_c; // 207 means 20.7 °C
};

class Dht11 {
public:
    explicit Dht11(gpio_num_t pin);
    ~Dht11();

    Dht11(const Dht11 &) = delete;
    Dht11 &operator=(const Dht11 &) = delete;

    esp_err_t read(Dht11Reading &out);

private:
    gpio_num_t pin_;
    portMUX_TYPE mux_ = portMUX_INITIALIZER_UNLOCKED;
};
