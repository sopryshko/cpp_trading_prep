#include <array>
#include <gtest/gtest.h>
#include <string>
#include <vector>

#include "ctp/contains.h"

TEST(Contains, ReturnsTrueWhenValuePresent)
{
    std::vector<int> v{0, 1, 2, 3};
    EXPECT_TRUE(ctp::contains(v, 3));
}

TEST(Contains, FindsIntInVectorOfDoubles)
{
    std::vector<double> v{-3.4, 4.4, -2.0};
    EXPECT_TRUE(ctp::contains(v, -2));
}

TEST(Contains, ReturnsFalseWhenValueAbsent)
{
    std::vector<int> v{0, 1, 2, 3};
    EXPECT_FALSE(ctp::contains(v, 5));
}

TEST(Contains, ReturnsFalseForEmptyVector)
{
    std::vector<int> v;
    EXPECT_FALSE(ctp::contains(v, 5));
}

TEST(Contains, FindsValueInStdArray)
{
    std::array<int, 7> a{40, 15, 30, -10, 8, 95, -32};
    EXPECT_TRUE(ctp::contains(a, -32));
}

TEST(Contains, FindsDoubleInStdArray)
{
    std::array<double, 5> a{-3.4, 4.4, -2.3, -13.0, 22.5};
    EXPECT_TRUE(ctp::contains(a, -2.3));
}

TEST(Contains, ReturnsTrueWhenValuePresentInCArray)
{
    int ca[6] = {-3, -5, 4, 9, 2, 1};
    EXPECT_TRUE(ctp::contains(ca, 4));
}

TEST(Contains, ReturnsFalseWhenAbsentFromCArray)
{
    int ca[6] = {-3, -5, 4, 9, 2, 1};
    EXPECT_FALSE(ctp::contains(ca, 0));
}

TEST(Contains, FindsCharInString)
{
    std::string s = "uzumymw";
    EXPECT_TRUE(ctp::contains(s, 'm'));
}
