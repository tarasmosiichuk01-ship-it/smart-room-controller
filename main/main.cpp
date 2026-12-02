#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#include "button.hpp"
#include "debouncer.hpp"
#include "led.hpp"

constexpr gpio_num_t kLedGpio = GPIO_NUM_23;
constexpr gpio_num_t kButtonGpio = GPIO_NUM_13;
constexpr int kPollPeriodMs = 10;
constexpr int kDebounceSamples = 3;
constexpr const char *kTag = "APP";

extern "C" void app_main(void)
{
    Led led(kLedGpio);
    Button button(kButtonGpio);
    Debouncer debouncer(kDebounceSamples);

    while (true) {
        if (debouncer.update(button.is_pressed())) {
            if (debouncer.is_pressed()) {
                led.on();
                ESP_LOGI(kTag, "Button pressed");
            } else {
                led.off();
                ESP_LOGI(kTag, "Button released");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(kPollPeriodMs));
    }
}
