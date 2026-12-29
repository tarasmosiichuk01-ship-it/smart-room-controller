#pragma once

#include <cstdint>

class LightController {
public:
    void update(bool motion, int light_mv, int64_t now_ms);
    bool is_on() const;

private:
    bool is_on_ = false;
    int64_t last_motion_ms_ = 0;
};
