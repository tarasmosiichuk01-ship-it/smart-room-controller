#include "light_sensor.hpp"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_err.h"

namespace {
constexpr adc_atten_t kAtten = ADC_ATTEN_DB_12;
constexpr adc_bitwidth_t kBitwidth = ADC_BITWIDTH_12;
constexpr uint32_t kDefaultVrefMv = 1100;
} // namespace

LightSensor::LightSensor(gpio_num_t pin)
{
    adc_unit_t unit;
    ESP_ERROR_CHECK(adc_oneshot_io_to_channel(pin, &unit, &channel_));

    adc_oneshot_unit_init_cfg_t unit_cfg = {};
    unit_cfg.unit_id = unit;
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc_handle_));

    adc_oneshot_chan_cfg_t chan_cfg = {};
    chan_cfg.atten = kAtten;
    chan_cfg.bitwidth = kBitwidth;
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle_, channel_, &chan_cfg));

    adc_cali_line_fitting_config_t cali_cfg = {};
    cali_cfg.unit_id = unit;
    cali_cfg.atten = kAtten;
    cali_cfg.bitwidth = kBitwidth;
    cali_cfg.default_vref = kDefaultVrefMv;
    ESP_ERROR_CHECK(adc_cali_create_scheme_line_fitting(&cali_cfg, &cali_handle_));
}

LightSensor::~LightSensor()
{
    adc_cali_delete_scheme_line_fitting(cali_handle_);
    adc_oneshot_del_unit(adc_handle_);
}

int LightSensor::read_millivolts() const
{
    int raw;
    ESP_ERROR_CHECK(adc_oneshot_read(adc_handle_, channel_, &raw));
    int voltage_mv;
    ESP_ERROR_CHECK(adc_cali_raw_to_voltage(cali_handle_, raw, &voltage_mv));
    return voltage_mv;
}
