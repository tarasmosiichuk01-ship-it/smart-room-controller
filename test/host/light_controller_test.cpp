#include "light_controller.hpp"

#include <gtest/gtest.h>

namespace {

constexpr int kDarkMv = 2600;
constexpr int kBrightMv = 1000;

TEST(LightControllerTest, StartsOff)
{
    LightController light;

    EXPECT_FALSE(light.is_on());
}

TEST(LightControllerTest, TurnsOnWithMotionInDark)
{
    LightController light;

    light.update(true, kDarkMv, 1000);
    EXPECT_TRUE(light.is_on());
}

TEST(LightControllerTest, TurnsOffAfterHoldTime)
{
    LightController light;

    light.update(true, kDarkMv, 1000);
    light.update(false, kDarkMv, 60999);
    EXPECT_TRUE(light.is_on());
    light.update(false, kDarkMv, 61000);
    EXPECT_FALSE(light.is_on());
}

TEST(LightControllerTest, StaysOffWithMotionInBrightRoom)
{
    LightController light;

    light.update(true, kBrightMv, 1000);
    EXPECT_FALSE(light.is_on());
}

TEST(LightControllerTest, StaysOffInDarkWithoutMotion)
{
    LightController light;

    light.update(false, kDarkMv, 1000);
    EXPECT_FALSE(light.is_on());
}

TEST(LightControllerTest, IgnoresLightLevelWhileOn)
{
    LightController light;

    light.update(true, kDarkMv, 1000);
    light.update(false, kBrightMv, 3000);
    EXPECT_TRUE(light.is_on());
}

TEST(LightControllerTest, NewMotionRestartsHoldTime)
{
    LightController light;

    light.update(true, kDarkMv, 1000);
    light.update(true, kBrightMv, 50000);
    light.update(false, kDarkMv, 61000);
    EXPECT_TRUE(light.is_on());
    light.update(false, kDarkMv, 110000);
    EXPECT_FALSE(light.is_on());
}

}  // namespace
