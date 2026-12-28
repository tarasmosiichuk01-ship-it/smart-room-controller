#include <cstdint>

#include "lcd1602.hpp"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {

constexpr uint8_t    kRegisterSelect  = 0x01;
constexpr uint8_t    kEnable          = 0x04;
constexpr uint8_t    kBacklight       = 0x08;
constexpr int        kI2cSpeedHz      = 100000;
constexpr int        kI2cTimeoutMs    = 50;
constexpr int        kInitDelayMs     = 20;

}  // namespace

void Lcd1602::write_nibble(uint8_t high_bits, bool is_data)
{
    uint8_t base = (high_bits & 0xF0) | kBacklight;
    if (is_data) {
        base |= kRegisterSelect;
    }

    const uint8_t frame[] = { static_cast<uint8_t>(base | kEnable), base };

    ESP_ERROR_CHECK_WITHOUT_ABORT(
        i2c_master_transmit(device_, frame, sizeof(frame), kI2cTimeoutMs));
}

void Lcd1602::write_byte(uint8_t value, bool is_data)
{
    write_nibble(value, is_data);
    write_nibble(static_cast<uint8_t>(value << 4), is_data);
}

Lcd1602::Lcd1602(i2c_master_bus_handle_t bus, uint8_t address)
{
    i2c_device_config_t cfg = {};
    cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    cfg.device_address = address;
    cfg.scl_speed_hz = kI2cSpeedHz;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &cfg, &device_));

    vTaskDelay(pdMS_TO_TICKS(50));

    for (int i = 0; i < 3; ++i) {
        write_nibble(0x30, false);
        vTaskDelay(pdMS_TO_TICKS(kInitDelayMs));
    }

    write_nibble(0x20, false);
    vTaskDelay(pdMS_TO_TICKS(kInitDelayMs));

    write_byte(0x28, false);
    write_byte(0x0C, false);
    write_byte(0x06, false);
    clear();
}

Lcd1602::~Lcd1602()
{
    ESP_ERROR_CHECK(i2c_master_bus_rm_device(device_));
}

void Lcd1602::clear()
{
    write_byte(0x01, false);
    vTaskDelay(pdMS_TO_TICKS(kInitDelayMs));
}

void Lcd1602::set_cursor(int row, int column)
{
    write_byte(static_cast<uint8_t>(0x80 | (row * 0x40 + column)), false);
}

void Lcd1602::print(const char *text)
{
    while (*text != '\0') {
        write_byte(static_cast<uint8_t>(*text), true);
        ++text;
    }
}
