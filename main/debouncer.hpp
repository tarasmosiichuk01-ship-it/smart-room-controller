#pragma once

class Debouncer {
public:
    explicit Debouncer(int stable_samples);

    bool update(bool raw_pressed);
    bool is_pressed() const;
    bool is_settling() const;

private:
    int stable_samples_;
    int counter_ = 0;
    bool stable_pressed_ = false;
};
