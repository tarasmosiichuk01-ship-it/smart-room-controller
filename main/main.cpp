#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#include "led.hpp"

constexpr gpio_num_t kLedGpio = GPIO_NUM_23;
constexpr gpio_num_t kButtonGpio = GPIO_NUM_13;
constexpr int kPollPeriodMs = 10;
constexpr const char *kTag = "APP";

extern "C" void app_main(void)
{
    Led led(kLedGpio);

    const gpio_config_t button_cfg = {
        .pin_bit_mask = 1ULL << kButtonGpio,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&button_cfg));

    bool last_pressed = false;

    while (true) {
        const bool pressed = gpio_get_level(kButtonGpio) == 0;
        if (pressed != last_pressed) {
            if (pressed) {
                led.on();
                ESP_LOGI(kTag, "Button pressed");
            } else {
                led.off();
                ESP_LOGI(kTag, "Button released");
            }
            last_pressed = pressed;
        }
        vTaskDelay(pdMS_TO_TICKS(kPollPeriodMs));
    }
}
