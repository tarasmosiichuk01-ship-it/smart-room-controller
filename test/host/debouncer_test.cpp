#include "debouncer.hpp"

#include <gtest/gtest.h>

namespace {

constexpr int kSamples = 3;

TEST(DebouncerTest, StartsReleased)
{
    Debouncer debouncer(kSamples);

    EXPECT_FALSE(debouncer.is_pressed());
    EXPECT_FALSE(debouncer.is_settling());
}

TEST(DebouncerTest, ReportsPressAfterStableSamples)
{
    Debouncer debouncer(kSamples);

    EXPECT_FALSE(debouncer.update(true));
    EXPECT_FALSE(debouncer.update(true));
    EXPECT_TRUE(debouncer.update(true));
    EXPECT_TRUE(debouncer.is_pressed());
}

TEST(DebouncerTest, IgnoresShortBounce)
{
    Debouncer debouncer(kSamples);

    EXPECT_FALSE(debouncer.update(true));
    EXPECT_FALSE(debouncer.update(true));
    EXPECT_FALSE(debouncer.update(false));

    EXPECT_FALSE(debouncer.update(true));
    EXPECT_FALSE(debouncer.update(true));

    EXPECT_FALSE(debouncer.is_pressed());
}

TEST(DebouncerTest, ReportsReleaseAfterStableSamples)
{
    Debouncer debouncer(kSamples);

    debouncer.update(true);
    debouncer.update(true);
    ASSERT_TRUE(debouncer.update(true));
    ASSERT_TRUE(debouncer.is_pressed());

    EXPECT_FALSE(debouncer.update(false));
    EXPECT_FALSE(debouncer.update(false));
    EXPECT_TRUE(debouncer.update(false));

    EXPECT_FALSE(debouncer.is_pressed());
}

}  // namespace
