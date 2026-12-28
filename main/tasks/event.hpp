#pragma once

#include "dht11.hpp"

struct SensorData {
    bool climate_valid;
    Dht11Reading climate;
    int light_mv;
    bool motion;
};

enum class EventType {
    kSensorData,
    kButtonPressed,
};

struct Event {
    EventType type;
    SensorData sensors;  // valid only for kSensorData
};
