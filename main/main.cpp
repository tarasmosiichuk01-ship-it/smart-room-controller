#include <iterator>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#include "button.hpp"
#include "buzzer.hpp"
#include "debouncer.hpp"
#include "dht11.hpp"
#include "light_sensor.hpp"
#include "motion_sensor.hpp"
#include "pwm_led.hpp"
#include "rgb_led.hpp"

constexpr gpio_num_t kRedGpio = GPIO_NUM_16;
constexpr gpio_num_t kGreenGpio = GPIO_NUM_17;
constexpr gpio_num_t kBlueGpio = GPIO_NUM_23;
constexpr gpio_num_t kButtonGpio = GPIO_NUM_13;
constexpr gpio_num_t kBuzzerGpio = GPIO_NUM_18;
constexpr gpio_num_t kDhtGpio = GPIO_NUM_4;
constexpr gpio_num_t kLightSensorGpio = GPIO_NUM_34;
constexpr gpio_num_t kMotionSensorGpio = GPIO_NUM_35;
constexpr int kSensorPeriodMs = 2000;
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

static void IRAM_ATTR button_isr(void *arg)
{
    TaskHandle_t task = static_cast<TaskHandle_t>(arg);
    BaseType_t task_woken = pdFALSE;
    vTaskNotifyGiveFromISR(task, &task_woken);
    portYIELD_FROM_ISR(task_woken);
}

extern "C" void app_main(void)
{
    PwmLed::init_timer(kLedcFrequencyHz);
    RgbLed led(kRedGpio, kGreenGpio, kBlueGpio, true);
    Button button(kButtonGpio);
    Buzzer buzzer(kBuzzerGpio);
    LightSensor light_sensor(kLightSensorGpio);
    MotionSensor motion_sensor(kMotionSensorGpio);
    Debouncer debouncer(kDebounceSamples);
    Dht11 dht(kDhtGpio);

    buzzer.beep(kNoteC5Hz, 120);
    buzzer.beep(kNoteE5Hz, 120);
    buzzer.beep(kNoteG5Hz, 200);

    ESP_ERROR_CHECK(gpio_set_intr_type(kButtonGpio, GPIO_INTR_ANYEDGE));
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(kButtonGpio, button_isr, xTaskGetCurrentTaskHandle()));

    size_t color_index = std::size(kColors) - 1;

    bool last_motion = false;

    Dht11Reading reading;
    dht.read(reading); // the first read returns old data — discard it

    while (true) {
        if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(kSensorPeriodMs)) == 0) {
            const esp_err_t err = dht.read(reading);
            if (err == ESP_OK) {
                ESP_LOGI(kTag, "Climate: %d %%, %d.%d C",
                    reading.humidity_percent,
                    reading.temperature_tenths_c / 10,
                    reading.temperature_tenths_c % 10);
            } else {
                ESP_LOGW(kTag, "DHT11 read failed: %s", esp_err_to_name(err));
            }
            ESP_LOGI(kTag, "Light: %d mV", light_sensor.read_millivolts());
            const bool motion = motion_sensor.is_motion_detected();
            if (motion != last_motion) {
                last_motion = motion;
                ESP_LOGI(kTag, "Motion: %s", motion ? "detected" : "cleared");
            }
            continue;
        }

        do {
            vTaskDelay(pdMS_TO_TICKS(kPollPeriodMs));
            if (debouncer.update(button.is_pressed()) && debouncer.is_pressed()) {
                color_index = (color_index + 1) % std::size(kColors);
                const Color &color = kColors[color_index];
                led.set_color(color.red, color.green, color.blue);
                ESP_LOGI(kTag, "Color: %s", color.name);
                buzzer.beep(kClickFrequencyHz, kClickDurationMs);
            }
        } while (debouncer.is_settling());
    }
}
