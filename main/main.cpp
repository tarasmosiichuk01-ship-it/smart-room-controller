#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "led.hpp"

constexpr gpio_num_t kLedGpio = GPIO_NUM_23;
constexpr const char *kTag = "APP";

extern "C" void app_main(void)
{
    Led led(kLedGpio);

    while (true) {
      led.on();
      ESP_LOGI(kTag, "LED ON");
      vTaskDelay(pdMS_TO_TICKS(100));
      led.off();
      ESP_LOGI(kTag, "LED OFF");
      vTaskDelay(pdMS_TO_TICKS(900));
    }
}
