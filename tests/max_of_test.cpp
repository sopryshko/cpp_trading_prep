#include <gtest/gtest.h>

#include "ctp/max_of.h"

TEST(MaxOf, ReturnsValueWhenEqual)
{
    EXPECT_EQ(ctp::max_of(2, 2), 2);
}

TEST(MaxOf, HandlesNegativeNumbers)
{
    EXPECT_EQ(ctp::max_of(-5, -12), -5);
}

TEST(MaxOf, ReturnsLargerFloat)
{
    EXPECT_EQ(ctp::max_of(2.5f, 3.7f), 3.7f);
}

TEST(MaxOf, ReturnsLargerDouble)
{
    double a = 12.0004;
    double b = 49.999999;
    EXPECT_DOUBLE_EQ(ctp::max_of(a, b), b);
}

TEST(MaxOf, ComparesChars)
{
    EXPECT_EQ(ctp::max_of('b', 'a'), 'b');
}
