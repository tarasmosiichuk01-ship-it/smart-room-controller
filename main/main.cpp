#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

constexpr gpio_num_t kLedGpio = GPIO_NUM_23;
constexpr const char *kTag = "APP";

extern "C" void app_main(void)
{
  const gpio_config_t led_cfg = {
    .pin_bit_mask = 1ULL << kLedGpio,
    .mode = GPIO_MODE_OUTPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE,
  };

  ESP_ERROR_CHECK(gpio_config(&led_cfg));
  while (true) {
    gpio_set_level(kLedGpio, 1);
    ESP_LOGI(kTag, "LED ON");
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(kLedGpio, 0);
    ESP_LOGI(kTag, "LED OFF");
    vTaskDelay(pdMS_TO_TICKS(900));
  }
}
