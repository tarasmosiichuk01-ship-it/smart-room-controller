#include "motion_sensor.hpp"
#include "esp_err.h"

MotionSensor::MotionSensor(gpio_num_t pin) : pin_(pin)
{
    const gpio_config_t motion_cfg = {
        .pin_bit_mask = 1ULL << pin_,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&motion_cfg));
}

MotionSensor::~MotionSensor()
{
    gpio_reset_pin(pin_);
}

bool MotionSensor::is_motion_detected() const
{
    return gpio_get_level(pin_) == 1;
}
