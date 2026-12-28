#include "button_task.hpp"

#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/task.h"

#include "board_config.hpp"
#include "button.hpp"
#include "debouncer.hpp"
#include "event.hpp"
#include "task_utils.hpp"

namespace {

constexpr char kTag[] = "BUTTON";
constexpr UBaseType_t kButtonTaskPriority = 6;
constexpr int kPollPeriodMs = 10;
constexpr int kDebounceSamples = 3;

void IRAM_ATTR button_isr(void *arg)
{
    TaskHandle_t task = static_cast<TaskHandle_t>(arg);
    BaseType_t task_woken = pdFALSE;
    vTaskNotifyGiveFromISR(task, &task_woken);
    portYIELD_FROM_ISR(task_woken);
}

void button_task(void *arg)
{
    QueueHandle_t queue = static_cast<QueueHandle_t>(arg);

    Button button(kButtonGpio);
    Debouncer debouncer(kDebounceSamples);

    ESP_ERROR_CHECK(gpio_set_intr_type(kButtonGpio, GPIO_INTR_ANYEDGE));
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(kButtonGpio, button_isr, xTaskGetCurrentTaskHandle()));

    while (true) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        do {
            vTaskDelay(pdMS_TO_TICKS(kPollPeriodMs));
            if (debouncer.update(button.is_pressed()) && debouncer.is_pressed()) {
                Event event = {};
                event.type = EventType::kButtonPressed;
                if (xQueueSend(queue, &event, 0) != pdTRUE) {
                    ESP_LOGW(kTag, "Event queue is full");
                }
            }
        } while (debouncer.is_settling());
    }
}

}  // namespace

void start_button_task(QueueHandle_t queue)
{
    start_task(button_task, "button", kButtonTaskPriority, queue);
}
