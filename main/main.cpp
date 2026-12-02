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

static void IRAM_ATTR button_isr(void *arg)
{
    TaskHandle_t task = static_cast<TaskHandle_t>(arg);
    BaseType_t task_woken = pdFALSE;
    vTaskNotifyGiveFromISR(task, &task_woken);
    portYIELD_FROM_ISR(task_woken);
}

extern "C" void app_main(void)
{
    Led led(kLedGpio);
    Button button(kButtonGpio);
    Debouncer debouncer(kDebounceSamples);

    ESP_ERROR_CHECK(gpio_set_intr_type(kButtonGpio, GPIO_INTR_ANYEDGE));
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(kButtonGpio, button_isr, xTaskGetCurrentTaskHandle()));

    while (true) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        do {
            vTaskDelay(pdMS_TO_TICKS(kPollPeriodMs));
            if (debouncer.update(button.is_pressed())) {
                if (debouncer.is_pressed()) {
                    led.on();
                    ESP_LOGI(kTag, "Button pressed");
                } else {
                    led.off();
                    ESP_LOGI(kTag, "Button released");
                }
            }
        } while (debouncer.is_settling());
    }
}
