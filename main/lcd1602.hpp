#pragma once

#include <cstdint>

#include "driver/i2c_master.h"

class Lcd1602 {
public:
    Lcd1602(i2c_master_bus_handle_t bus, uint8_t address);
    ~Lcd1602();

    Lcd1602(const Lcd1602 &) = delete;
    Lcd1602 &operator=(const Lcd1602 &) = delete;

    void clear();
    void set_cursor(int row, int column);
    void print(const char *text);

private:
    void write_nibble(uint8_t high_bits, bool is_data);
    void write_byte(uint8_t value, bool is_data);

    i2c_master_dev_handle_t device_ = nullptr;
};
