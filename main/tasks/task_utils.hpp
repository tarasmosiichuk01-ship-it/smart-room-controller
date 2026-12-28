#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void start_task(TaskFunction_t function, const char *name, UBaseType_t priority, void *arg);
