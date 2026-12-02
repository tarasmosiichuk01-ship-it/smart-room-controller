#include "debouncer.hpp"

Debouncer::Debouncer(int stable_samples) : stable_samples_(stable_samples)
{
}

bool Debouncer::update(bool raw_pressed)
{
    if (raw_pressed == stable_pressed_) {
        counter_ = 0;
        return false;
    }

    ++counter_;

    if (counter_ >= stable_samples_) {
        stable_pressed_ = raw_pressed;
        counter_ = 0;
        return true;
    }

    return false;
}

bool Debouncer::is_pressed() const
{
    return stable_pressed_;
}

bool Debouncer::is_settling() const
{
    return counter_ != 0;
}
