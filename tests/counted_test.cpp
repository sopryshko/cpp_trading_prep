#include <gtest/gtest.h>

#include "counted.h"

TEST(Counted, CountsConstructionsAndDestructions)
{
    Counted::reset();
    {
        Counted a{1};

        EXPECT_EQ(Counted::constructed(), 1);

        Counted b{2};

        EXPECT_EQ(Counted::constructed(), 2);
        EXPECT_EQ(Counted::destroyed(), 0);
    } // ← b's destructor runs, then a's

    EXPECT_EQ(Counted::destroyed(), 2);
    EXPECT_EQ(Counted::alive(), 0);
}

TEST(Counted, CountsCopies)
{
    Counted::reset();
    {
        Counted a{5};

        EXPECT_EQ(Counted::constructed(), 1);

        Counted b = a; // copy constructor

        EXPECT_EQ(Counted::constructed(), 2);

        Counted c{a}; // copy constructor

        EXPECT_EQ(Counted::constructed(), 3);
        EXPECT_EQ(Counted::destroyed(), 0);
    }

    EXPECT_EQ(Counted::destroyed(), 3);
    EXPECT_EQ(Counted::alive(), 0);
}

TEST(Counted, CopyKeepsValue)
{
    Counted a{5};

    EXPECT_EQ(a.value(), 5);

    Counted b = a; // copy constructor

    EXPECT_EQ(b.value(), 5);
}
