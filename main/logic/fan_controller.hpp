#pragma once

enum class FanMode {
    kAuto,
    kOn,
    kOff,
};

class FanController {
public:
    void update_temperature(int tenths_c);
    void next_mode();

    FanMode mode() const;
    bool is_on() const;

private:
    FanMode mode_ = FanMode::kAuto;
    bool auto_on_ = false;
};
