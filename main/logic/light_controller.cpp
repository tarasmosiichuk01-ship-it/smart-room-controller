#include "light_controller.hpp"

namespace {

constexpr int kDarkThresholdMv = 2200;
constexpr int64_t kHoldTimeMs = 60000;

} // namespace

void LightController::update(bool motion, int light_mv, int64_t now_ms)
{
    if (is_on_) {
        if (motion) {
            last_motion_ms_ = now_ms;
        } else if ((now_ms - last_motion_ms_) >= kHoldTimeMs) {
            is_on_ = false;
        }
    } else if (motion && (light_mv > kDarkThresholdMv)) {
        is_on_ = true;
        last_motion_ms_ = now_ms;
    }
}

bool LightController::is_on() const
{
    return is_on_;
}
