#include <cstdio>
#include <iterator>

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_log.h"

#include "button.hpp"
#include "buzzer.hpp"
#include "debouncer.hpp"
#include "dht11.hpp"
#include "lcd1602.hpp"
#include "light_sensor.hpp"
#include "motion_sensor.hpp"
#include "pwm_led.hpp"
#include "relay.hpp"
#include "rgb_led.hpp"

constexpr gpio_num_t kRedGpio = GPIO_NUM_16;
constexpr gpio_num_t kGreenGpio = GPIO_NUM_17;
constexpr gpio_num_t kBlueGpio = GPIO_NUM_23;
constexpr gpio_num_t kButtonGpio = GPIO_NUM_13;
constexpr gpio_num_t kBuzzerGpio = GPIO_NUM_18;
constexpr gpio_num_t kDhtGpio = GPIO_NUM_4;
constexpr gpio_num_t kLightSensorGpio = GPIO_NUM_34;
constexpr gpio_num_t kMotionSensorGpio = GPIO_NUM_35;
constexpr gpio_num_t kSdaGpio = GPIO_NUM_21;
constexpr gpio_num_t kSclGpio = GPIO_NUM_22;
constexpr gpio_num_t kLightRelayGpio = GPIO_NUM_26;
constexpr gpio_num_t kFanRelayGpio = GPIO_NUM_25;
constexpr uint8_t kLcdAddress = 0x27;
constexpr int kLineBufferSize = 32;
constexpr int kSensorPeriodMs = 2000;
constexpr uint32_t kTaskStackBytes = 4096;
constexpr UBaseType_t kSensorTaskPriority = 5;
constexpr UBaseType_t kControlTaskPriority = 4;
constexpr UBaseType_t kEventQueueLength = 8;
constexpr UBaseType_t kButtonTaskPriority = 6;
constexpr int kPollPeriodMs = 10;
constexpr int kDebounceSamples = 3;
constexpr const char *kTag = "APP";
constexpr uint32_t kLedcFrequencyHz = 1000;
constexpr uint32_t kClickFrequencyHz = 3000;
constexpr uint32_t kClickDurationMs = 30;
constexpr uint32_t kNoteC5Hz = 523;
constexpr uint32_t kNoteE5Hz = 659;
constexpr uint32_t kNoteG5Hz = 784;

struct Color {
    const char *name;
    int red;
    int green;
    int blue;
};

constexpr Color kColors[] = {
    {"red",     100,   0,   0},
    {"green",     0, 100,   0},
    {"blue",      0,   0, 100},
    {"yellow",  100, 100,   0},
    {"cyan",      0, 100, 100},
    {"magenta", 100,   0, 100},
    {"white",   100, 100, 100},
    {"off",       0,   0,   0},
};

struct SensorData {
    bool climate_valid;
    Dht11Reading climate;
    int light_mv;
    bool motion;
};

enum class EventType {
    kSensorData,
    kButtonPressed,
};

struct Event {
    EventType type;
    SensorData sensors;  // valid only for kSensorData
};

static void show_climate(Lcd1602 &lcd, const Dht11Reading &reading)
{
    char line[kLineBufferSize];

    snprintf(line, sizeof(line), "Temp:  %2d.%d C",
        reading.temperature_tenths_c / 10,
        reading.temperature_tenths_c % 10);
    lcd.set_cursor(0, 0);
    lcd.print(line);

    snprintf(line, sizeof(line), "Humid: %3d %%", reading.humidity_percent);
    lcd.set_cursor(1, 0);
    lcd.print(line);
}

static void IRAM_ATTR button_isr(void *arg)
{
    TaskHandle_t task = static_cast<TaskHandle_t>(arg);
    BaseType_t task_woken = pdFALSE;
    vTaskNotifyGiveFromISR(task, &task_woken);
    portYIELD_FROM_ISR(task_woken);
}

static void sensor_task(void *arg)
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

static void button_task(void *arg)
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

static void control_task(void *arg)
{
    QueueHandle_t queue = static_cast<QueueHandle_t>(arg);

    Relay light_relay(kLightRelayGpio);

    i2c_master_bus_config_t bus_cfg = {};
    bus_cfg.i2c_port          = I2C_NUM_0;
    bus_cfg.sda_io_num        = kSdaGpio;
    bus_cfg.scl_io_num        = kSclGpio;
    bus_cfg.clk_source        = I2C_CLK_SRC_DEFAULT;
    bus_cfg.glitch_ignore_cnt = 7;

    i2c_master_bus_handle_t bus = nullptr;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    Lcd1602 lcd(bus, kLcdAddress);
    lcd.print("Smart Room");

    bool last_motion = false;
    Event event;

    RgbLed led(kRedGpio, kGreenGpio, kBlueGpio, true);
    Buzzer buzzer(kBuzzerGpio);
    Relay fan_relay(kFanRelayGpio);

    buzzer.beep(kNoteC5Hz, 120);
    buzzer.beep(kNoteE5Hz, 120);
    buzzer.beep(kNoteG5Hz, 200);

    size_t color_index = std::size(kColors) - 1;

    while (true) {
        xQueueReceive(queue, &event, portMAX_DELAY);

        switch (event.type) {
        case EventType::kSensorData: {
            const SensorData &data = event.sensors;
            if (data.climate_valid) {
                ESP_LOGI(kTag, "Climate: %d %%, %d.%d C",
                    data.climate.humidity_percent,
                    data.climate.temperature_tenths_c / 10,
                    data.climate.temperature_tenths_c % 10);
                show_climate(lcd, data.climate);
            }
            ESP_LOGI(kTag, "Light: %d mV", data.light_mv);
            if (data.motion != last_motion) {
                last_motion = data.motion;
                ESP_LOGI(kTag, "Motion: %s", data.motion ? "detected" : "cleared");
                light_relay.set(data.motion);
            }
            break;
        }
        case EventType::kButtonPressed: {
            color_index = (color_index + 1) % std::size(kColors);
            const Color &color = kColors[color_index];
            led.set_color(color.red, color.green, color.blue);
            ESP_LOGI(kTag, "Color: %s", color.name);
            buzzer.beep(kClickFrequencyHz, kClickDurationMs);
            fan_relay.set(!fan_relay.is_on());
            ESP_LOGI(kTag, "Fan relay: %s", fan_relay.is_on() ? "on" : "off");
            break;
        }
        }
    }
}

static void start_task(TaskFunction_t function, const char *name, UBaseType_t priority, void *arg)
{
    const BaseType_t created = xTaskCreate(function, name, kTaskStackBytes, arg, priority, nullptr);
    ESP_ERROR_CHECK(created == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
}

extern "C" void app_main(void)
{
    PwmLed::init_timer(kLedcFrequencyHz);

    QueueHandle_t event_queue = xQueueCreate(kEventQueueLength, sizeof(Event));
    ESP_ERROR_CHECK(event_queue != nullptr ? ESP_OK : ESP_ERR_NO_MEM);

    start_task(control_task, "control", kControlTaskPriority, event_queue);
    start_task(sensor_task, "sensors", kSensorTaskPriority, event_queue);
    start_task(button_task, "button", kButtonTaskPriority, event_queue);
}
