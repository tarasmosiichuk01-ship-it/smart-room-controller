#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

void start_sensor_task(QueueHandle_t queue);
