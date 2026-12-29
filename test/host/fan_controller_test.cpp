#include "fan_controller.hpp"

#include <gtest/gtest.h>

namespace {

TEST(FanControllerTest, StartsOffInAutoMode)
{
    FanController fan;

    EXPECT_EQ(fan.mode(), FanMode::kAuto);
    EXPECT_FALSE(fan.is_on());
}

TEST(FanControllerTest, TurnsOnAtUpperThreshold)
{
    FanController fan;

    fan.update_temperature(259);
    EXPECT_FALSE(fan.is_on());
    fan.update_temperature(260);
    EXPECT_TRUE(fan.is_on());
}

TEST(FanControllerTest, StaysOnBetweenThresholds)
{
    FanController fan;

    fan.update_temperature(260);
    EXPECT_TRUE(fan.is_on());
    fan.update_temperature(250);
    EXPECT_TRUE(fan.is_on());
    fan.update_temperature(241);
    EXPECT_TRUE(fan.is_on());
}

TEST(FanControllerTest, TurnsOffAtLowerThreshold)
{
    FanController fan;

    fan.update_temperature(260);
    ASSERT_TRUE(fan.is_on());
    fan.update_temperature(240);
    EXPECT_FALSE(fan.is_on());
}

TEST(FanControllerTest, ButtonCyclesModes)
{
    FanController fan;

    fan.next_mode();
    EXPECT_EQ(fan.mode(), FanMode::kOn);
    fan.next_mode();
    EXPECT_EQ(fan.mode(), FanMode::kOff);
    fan.next_mode();
    EXPECT_EQ(fan.mode(), FanMode::kAuto);
}

TEST(FanControllerTest, ManualModesIgnoreTemperature)
{
    FanController fan;

    fan.next_mode();
    ASSERT_EQ(fan.mode(), FanMode::kOn);
    fan.update_temperature(200);
    EXPECT_TRUE(fan.is_on());

    fan.next_mode();
    ASSERT_EQ(fan.mode(), FanMode::kOff);
    fan.update_temperature(300);
    EXPECT_FALSE(fan.is_on());
}

}  // namespace
