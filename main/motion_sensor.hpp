#pragma once

#include "driver/gpio.h"

class MotionSensor {
public:
    explicit MotionSensor(gpio_num_t pin);
    ~MotionSensor();

    MotionSensor(const MotionSensor &) = delete;
    MotionSensor &operator=(const MotionSensor &) = delete;

    bool is_motion_detected() const;

private:
    gpio_num_t pin_;
};
