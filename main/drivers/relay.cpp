#include "relay.hpp"
#include "esp_err.h"

namespace {

constexpr int kOnLevel = 0;
constexpr int kOffLevel = 1;

}  // namespace

Relay::Relay(gpio_num_t pin) : pin_(pin)
{
    // Set the OFF level first: the relay is active LOW and would click on start
    gpio_set_level(pin_, kOffLevel);
    const gpio_config_t relay_cfg = {
        .pin_bit_mask = 1ULL << pin_,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&relay_cfg));
}

void Relay::set(bool on)
{
    gpio_set_level(pin_, on ? kOnLevel : kOffLevel);
    is_on_ = on;
}

bool Relay::is_on() const
{
    return is_on_;
}

Relay::~Relay()
{
    set(false);
    gpio_reset_pin(pin_);
}
