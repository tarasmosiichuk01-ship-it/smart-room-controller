#include "fan_controller.hpp"

namespace {

constexpr int kTurnOnTenthsC = 260;
constexpr int kTurnOffTenthsC = 240;

} // namespace

void FanController::update_temperature(int tenths_c)
{
    if (tenths_c >= kTurnOnTenthsC) {
        auto_on_ = true;
    } else if (tenths_c <= kTurnOffTenthsC) {
        auto_on_ = false;
    }
}

void FanController::next_mode()
{
    switch (mode_) {
    case FanMode::kAuto:
        mode_ = FanMode::kOn;
        break;
    case FanMode::kOn:
        mode_ = FanMode::kOff;
        break;
    case FanMode::kOff:
        mode_ = FanMode::kAuto;
        break;
    }
}

FanMode FanController::mode() const
{
    return mode_;
}

bool FanController::is_on() const
{
    switch (mode_) {
    case FanMode::kOn:
        return true;
    case FanMode::kOff:
        return false;
    case FanMode::kAuto:
        break;
    }
    return auto_on_;
}
