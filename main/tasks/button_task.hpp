#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

void start_button_task(QueueHandle_t queue);
