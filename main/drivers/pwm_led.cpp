#include "pwm_led.hpp"
#include <algorithm>

namespace {
constexpr ledc_mode_t kSpeedMode = LEDC_LOW_SPEED_MODE;
constexpr ledc_timer_t kTimer = LEDC_TIMER_0;
constexpr ledc_timer_bit_t kResolution = LEDC_TIMER_10_BIT;
constexpr uint32_t kMaxDuty = 1024;
}

void PwmLed::init_timer(uint32_t frequency_hz)
{
    ledc_timer_config_t timer_cfg = {};
    timer_cfg.speed_mode      = kSpeedMode;
    timer_cfg.duty_resolution = kResolution;
    timer_cfg.timer_num       = kTimer;
    timer_cfg.freq_hz         = frequency_hz;
    timer_cfg.clk_cfg         = LEDC_AUTO_CLK;
    timer_cfg.deconfigure     = false;

    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));
}

PwmLed::PwmLed(gpio_num_t pin, ledc_channel_t channel, bool inverted) : pin_(pin), channel_(channel)
{
    ledc_channel_config_t channel_cfg = {};
    channel_cfg.gpio_num   = pin_;
    channel_cfg.speed_mode = kSpeedMode;
    channel_cfg.channel    = channel_;
    channel_cfg.timer_sel  = kTimer;
    channel_cfg.duty       = 0;
    channel_cfg.hpoint     = 0;
    channel_cfg.flags.output_invert = inverted;

    ESP_ERROR_CHECK(ledc_channel_config(&channel_cfg));
}

PwmLed::~PwmLed()
{
    ledc_stop(kSpeedMode, channel_, 0);
    gpio_reset_pin(pin_);
}

void PwmLed::set_brightness(int percent)
{
    percent = std::clamp(percent, 0, 100);

    const uint32_t duty = static_cast<uint32_t>(percent) * kMaxDuty / 100;

    ESP_ERROR_CHECK(ledc_set_duty(kSpeedMode, channel_, duty));
    ESP_ERROR_CHECK(ledc_update_duty(kSpeedMode, channel_));

    brightness_ = percent;
}

int PwmLed::brightness() const
{
    return brightness_;
}
