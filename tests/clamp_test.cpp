#include <gtest/gtest.h>

#include "ctp/clamp.h"

TEST(Clamp, ReturnsLowWhenBelowRange)
{
    EXPECT_EQ(ctp::clamp(-7, -5, 10), -5);
}

TEST(Clamp, ReturnsHighWhenAboveRange)
{
    EXPECT_EQ(ctp::clamp(55, -3, 23), 23);
}

TEST(Clamp, ReturnsValueWhenInsideRange)
{
    EXPECT_EQ(ctp::clamp(3, 1, 9), 3);
}

TEST(Clamp, ReturnsValueWhenEqualToLow)
{
    EXPECT_EQ(ctp::clamp(55, 55, 99), 55);
}

TEST(Clamp, ReturnsValueWhenEqualToHigh)
{
    EXPECT_EQ(ctp::clamp(-5, -19, -5), -5);
}

TEST(Clamp, ReturnsValueForDoubleInsideRange)
{
    EXPECT_EQ(ctp::clamp(22.375, 9.34, 55.628), 22.375);
}

TEST(Clamp, ReturnsHighForCharAboveRange)
{
    EXPECT_EQ(ctp::clamp('z', 'a', 'm'), 'm');
}

TEST(ClampDeathTest, DiesWhenLowGreaterThanHigh)
{
    EXPECT_DEBUG_DEATH(ctp::clamp('z', 'm', 'a'),
                       "'lo' value is greater than 'hi' value");
}
