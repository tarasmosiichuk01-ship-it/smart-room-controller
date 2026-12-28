#include "rgb_led.hpp"

RgbLed::RgbLed(gpio_num_t red_pin, gpio_num_t green_pin, gpio_num_t blue_pin, bool common_anode)
    : red_(red_pin, LEDC_CHANNEL_0, common_anode),
      green_(green_pin, LEDC_CHANNEL_1, common_anode),
      blue_(blue_pin, LEDC_CHANNEL_2, common_anode)
{
}

void RgbLed::set_color(int red, int green, int blue)
{
    red_.set_brightness(red);
    green_.set_brightness(green);
    blue_.set_brightness(blue);
}
