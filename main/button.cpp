#include "button.hpp"

Button::Button(gpio_num_t pin) : pin_(pin)
{
    const gpio_config_t button_cfg = {
        .pin_bit_mask = 1ULL << pin_,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&button_cfg));
}

Button::~Button()
{
    gpio_reset_pin(pin_);
}

bool Button::is_pressed() const
{
    return gpio_get_level(pin_) == 0;
}
