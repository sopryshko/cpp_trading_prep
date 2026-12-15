#include <gtest/gtest.h>
#include <type_traits>

#include "ctp/max_of.h"

// max_of(-1, 1u) is rejected at compile time by the static_assert

TEST(MaxOf, ReturnsValueWhenEqual)
{
    EXPECT_EQ(ctp::max_of(2, 2), 2);
}

TEST(MaxOf, ReturnsLargerUnsignedInteger)
{
    EXPECT_EQ(ctp::max_of(1u, 2u), 2u);
}

TEST(MaxOf, ReturnsLargerNegativeInteger)
{
    EXPECT_EQ(ctp::max_of(-5, -12), -5);
}

TEST(MaxOf, ReturnsLargerFloat)
{
    EXPECT_EQ(ctp::max_of(2.5f, 3.7f), 3.7f);
}

TEST(MaxOf, ReturnsLargerDouble)
{
    EXPECT_EQ(ctp::max_of(12.0004, 49.999999), 49.999999);
}

TEST(MaxOf, ReturnsLargerChar)
{
    EXPECT_EQ(ctp::max_of('b', 'a'), 'b');
}

TEST(MaxOf, ReturnsDoubleForIntAndDouble)
{
    static_assert(std::is_same_v<decltype(ctp::max_of(1, 2.0)), double>,
                  "max_of(int, double) should return double");

    EXPECT_EQ(ctp::max_of(1, 2.0), 2.0);
}

TEST(MaxOf, ReturnsIntAsDoubleWhenIntIsLarger)
{
    static_assert(std::is_same_v<decltype(ctp::max_of(3, 2.5)), double>,
                  "max_of(int, double) should return double");

    EXPECT_EQ(ctp::max_of(3, 2.5), 3.0);
}

TEST(MaxOf, ReturnsDoubleForUnsignedAndDouble)
{
    static_assert(std::is_same_v<decltype(ctp::max_of(1u, 3.0)), double>,
                  "max_of(unsigned int, double) should return double");

    EXPECT_EQ(ctp::max_of(1u, 3.0), 3.0);
}
