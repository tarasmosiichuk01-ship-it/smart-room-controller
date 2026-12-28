#include "sensor_task.hpp"

#include "esp_err.h"
#include "esp_log.h"
#include "freertos/task.h"

#include "board_config.hpp"
#include "dht11.hpp"
#include "event.hpp"
#include "light_sensor.hpp"
#include "motion_sensor.hpp"
#include "task_utils.hpp"

namespace {

constexpr char kTag[] = "SENSOR";
constexpr UBaseType_t kSensorTaskPriority = 5;
constexpr int kSensorPeriodMs = 2000;

void sensor_task(void *arg)
{
    QueueHandle_t queue = static_cast<QueueHandle_t>(arg);

    LightSensor light_sensor(kLightSensorGpio);
    MotionSensor motion_sensor(kMotionSensorGpio);
    Dht11 dht(kDhtGpio);

    Dht11Reading reading;
    dht.read(reading); // the first read returns old data — discard it

    TickType_t last_wake = xTaskGetTickCount();

    while (true) {
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(kSensorPeriodMs));

        Event event = {};
        event.type = EventType::kSensorData;
        SensorData &data = event.sensors;
        const esp_err_t err = dht.read(data.climate);
        data.climate_valid = (err == ESP_OK);
        if (err != ESP_OK) {
            ESP_LOGW(kTag, "DHT11 read failed: %s", esp_err_to_name(err));
        }
        data.light_mv = light_sensor.read_millivolts();
        data.motion = motion_sensor.is_motion_detected();

        if (xQueueSend(queue, &event, 0) != pdTRUE) {
            ESP_LOGW(kTag, "Event queue is full");
        }
    }
}

}  // namespace

void start_sensor_task(QueueHandle_t queue)
{
    start_task(sensor_task, "sensors", kSensorTaskPriority, queue);
}
