#include "task_utils.hpp"
#include "esp_err.h"

namespace {

constexpr uint32_t kTaskStackBytes = 4096;

}  // namespace

void start_task(TaskFunction_t function, const char *name, UBaseType_t priority, void *arg)
{
    const BaseType_t created = xTaskCreate(function, name, kTaskStackBytes, arg, priority, nullptr);
    ESP_ERROR_CHECK(created == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
}
