#pragma once

#include "driver/gpio.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_oneshot.h"

class LightSensor {
public:
    explicit LightSensor(gpio_num_t pin);
    ~LightSensor();

    LightSensor(const LightSensor &) = delete;
    LightSensor &operator=(const LightSensor &) = delete;

    int read_millivolts() const;

private:
    adc_channel_t channel_;
    adc_oneshot_unit_handle_t adc_handle_ = nullptr;
    adc_cali_handle_t cali_handle_ = nullptr;
};
