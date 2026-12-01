#include "led.hpp"

Led::Led(gpio_num_t pin) : pin_(pin)
{
    const gpio_config_t led_cfg = {
        .pin_bit_mask = 1ULL << pin_,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&led_cfg));
    gpio_set_level(pin_, 0);
}

Led::~Led()
{
    off();
    gpio_reset_pin(pin_);
}

void Led::on()
{
    gpio_set_level(pin_, 1);
    is_on_ = true;
}

void Led::off()
{
    gpio_set_level(pin_, 0);
    is_on_ = false;
}

void Led::toggle()
{
    if (is_on_) {
        off();
    } else {
        on();
    }
}

bool Led::is_on() const
{
    return is_on_;
}