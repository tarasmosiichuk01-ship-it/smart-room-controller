#include <cstdint>

#include "dht11.hpp"
#include "esp_timer.h"
#include "freertos/task.h"

namespace {
constexpr int kTimeoutUs = 100;
constexpr int kBitCount = 40;
constexpr int kBitThresholdUs = 40;
constexpr int kStartSignalMs = 20;

int wait_while_level(gpio_num_t pin, int level, int timeout_us)
{
    const int64_t start = esp_timer_get_time();
    while (gpio_get_level(pin) == level) {
        if (esp_timer_get_time() - start > timeout_us) {
            return -1;
        }
    }
    return static_cast<int>(esp_timer_get_time() - start);
}

} // namespace

Dht11::Dht11(gpio_num_t pin) : pin_(pin)
{
    gpio_config_t cfg = {};
    cfg.pin_bit_mask = 1ULL << pin_;
    cfg.mode         = GPIO_MODE_INPUT_OUTPUT_OD;
    cfg.pull_up_en   = GPIO_PULLUP_ENABLE;
    cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
    cfg.intr_type    = GPIO_INTR_DISABLE;
    ESP_ERROR_CHECK(gpio_config(&cfg));

    gpio_set_level(pin_, 1);
}

Dht11::~Dht11()
{
    gpio_reset_pin(pin_);
}

esp_err_t Dht11::read(Dht11Reading &out)
{
    gpio_set_level(pin_, 0);
    vTaskDelay(pdMS_TO_TICKS(kStartSignalMs));

    int response[3];
    int high_us[kBitCount];

    portENTER_CRITICAL(&mux_);

    gpio_set_level(pin_, 1);
    response[0] = wait_while_level(pin_, 1, kTimeoutUs);
    response[1] = wait_while_level(pin_, 0, kTimeoutUs);
    response[2] = wait_while_level(pin_, 1, kTimeoutUs);

    for (int i = 0; i < kBitCount; ++i) {
        wait_while_level(pin_, 0, kTimeoutUs);
        high_us[i] = wait_while_level(pin_, 1, kTimeoutUs);
    }

    portEXIT_CRITICAL(&mux_);

    for (int r : response) {
        if (r == -1) {
            return ESP_ERR_TIMEOUT;
        }
    }
    for (int h : high_us) {
        if (h == -1) {
            return ESP_ERR_TIMEOUT;
        }
    }

    uint8_t data[5] = {};
    for (int i = 0; i < kBitCount; ++i) {
        uint8_t &byte = data[i / 8];
        byte <<= 1;
        if (high_us[i] > kBitThresholdUs) {
            byte |= 1;
        }
    }

    const uint8_t sum = data[0] + data[1] + data[2] + data[3];
    if (sum != data[4]) {
        return ESP_ERR_INVALID_CRC;
    }

    out.humidity_percent = data[0];
    out.temperature_tenths_c = data[2] * 10 + data[3];

    return ESP_OK;
}