#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#include "button_task.hpp"
#include "control_task.hpp"
#include "event.hpp"
#include "sensor_task.hpp"

namespace {

constexpr UBaseType_t kEventQueueLength = 8;

}  // namespace

extern "C" void app_main(void)
{
    QueueHandle_t event_queue = xQueueCreate(kEventQueueLength, sizeof(Event));
    ESP_ERROR_CHECK(event_queue != nullptr ? ESP_OK : ESP_ERR_NO_MEM);

    start_control_task(event_queue);
    start_sensor_task(event_queue);
    start_button_task(event_queue);
}
