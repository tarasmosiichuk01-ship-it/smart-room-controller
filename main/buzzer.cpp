#include "buzzer.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

namespace {
constexpr ledc_mode_t kSpeedMode = LEDC_LOW_SPEED_MODE;
constexpr ledc_timer_t kTimer = LEDC_TIMER_1;
constexpr ledc_channel_t kChannel = LEDC_CHANNEL_3;
constexpr ledc_timer_bit_t kResolution = LEDC_TIMER_10_BIT;
constexpr uint32_t kHalfDuty = 512;
constexpr uint32_t kInitialFrequencyHz = 1000;
}

Buzzer::Buzzer(gpio_num_t pin) : pin_(pin)
{
    ledc_timer_config_t timer_cfg = {};
    timer_cfg.speed_mode      = kSpeedMode;
    timer_cfg.duty_resolution = kResolution;
    timer_cfg.timer_num       = kTimer;
    timer_cfg.freq_hz         = kInitialFrequencyHz;
    timer_cfg.clk_cfg         = LEDC_AUTO_CLK;
    timer_cfg.deconfigure     = false;
    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));

    ledc_channel_config_t channel_cfg = {};
    channel_cfg.gpio_num   = pin_;
    channel_cfg.speed_mode = kSpeedMode;
    channel_cfg.channel    = kChannel;
    channel_cfg.timer_sel  = kTimer;
    channel_cfg.duty       = 0;
    channel_cfg.hpoint     = 0;
    ESP_ERROR_CHECK(ledc_channel_config(&channel_cfg));
}

Buzzer::~Buzzer()
{
    ledc_stop(kSpeedMode, kChannel, 0);
    gpio_reset_pin(pin_);
}

void Buzzer::start(uint32_t frequency_hz)
{
    ESP_ERROR_CHECK(ledc_set_freq(kSpeedMode, kTimer, frequency_hz));
    ESP_ERROR_CHECK(ledc_set_duty(kSpeedMode, kChannel, kHalfDuty));
    ESP_ERROR_CHECK(ledc_update_duty(kSpeedMode, kChannel));
}

void Buzzer::stop()
{
    ESP_ERROR_CHECK(ledc_set_duty(kSpeedMode, kChannel, 0));
    ESP_ERROR_CHECK(ledc_update_duty(kSpeedMode, kChannel));
}

void Buzzer::beep(uint32_t frequency_hz, uint32_t duration_ms)
{
    start(frequency_hz);
    vTaskDelay(pdMS_TO_TICKS(duration_ms));
    stop();
}
