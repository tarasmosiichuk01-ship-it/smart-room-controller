#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define LED_GPIO GPIO_NUM_23
static const char *TAG = "APP";

void app_main(void)
{
  const gpio_config_t led_cfg = {
    .pin_bit_mask = 1ULL << LED_GPIO,
    .mode = GPIO_MODE_OUTPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE,
  };

  ESP_ERROR_CHECK(gpio_config(&led_cfg));
  while (1) {
    gpio_set_level(LED_GPIO, 1);
    ESP_LOGI(TAG, "LED ON");
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(LED_GPIO, 0);
    ESP_LOGI(TAG, "LED OFF");
    vTaskDelay(pdMS_TO_TICKS(900));
  }
}
