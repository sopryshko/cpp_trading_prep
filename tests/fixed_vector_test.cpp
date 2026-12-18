#include <gtest/gtest.h>

#include "counted.h"
#include "ctp/fixed_vector.h"

TEST(FixedVector, NewVectorIsEmptyAndConstructsNothing)
{
    Counted::reset();
    ctp::FixedVector<Counted, 4> v;

    EXPECT_EQ(v.size(), 0u); // size() returns std::size_t
    EXPECT_EQ(Counted::constructed(), 0);
}

TEST(FixedVector, ReportsItsCapacity)
{
    ctp::FixedVector<int, 4> v;

    EXPECT_EQ(v.capacity(), 4u); // capacity() returns std::size_t
}

TEST(FixedVector, PushBackAppendsInOrder)
{
    ctp::FixedVector<int, 4> v;

    EXPECT_EQ(v.size(), 0u);

    v.push_back(5);

    EXPECT_EQ(v.size(), 1u);

    v.push_back(7);

    EXPECT_EQ(v.size(), 2u);

    v.push_back(9);

    EXPECT_EQ(v.size(), 3u);

    EXPECT_EQ(v[0], 5);
    EXPECT_EQ(v[1], 7);
    EXPECT_EQ(v[2], 9);
}

TEST(FixedVector, PushBackCopies)
{
    Counted::reset();
    ctp::FixedVector<Counted, 4> v;

    Counted a{4};

    EXPECT_EQ(Counted::constructed(), 1);

    v.push_back(a);

    EXPECT_EQ(Counted::constructed(), 2);
    EXPECT_EQ(v[0].value(), 4);
}

TEST(FixedVector, PopBackDestroysLastElement)
{
    Counted::reset();
    ctp::FixedVector<Counted, 4> v;

    Counted a{4};
    Counted b{6};

    v.push_back(a);
    v.push_back(b);
    v.pop_back();

    EXPECT_EQ(v.size(), 1u);
    EXPECT_EQ(v[0].value(), 4);

    EXPECT_EQ(Counted::constructed(), 4);
    EXPECT_EQ(Counted::destroyed(), 1);
}

TEST(FixedVector, DestructorDestroysLiveElements)
{
    Counted::reset();
    Counted a{4};
    Counted b{6};
    Counted c{8};

    {
        ctp::FixedVector<Counted, 4> v;
        v.push_back(a);
        v.push_back(b);
        v.push_back(c);

        EXPECT_EQ(Counted::constructed(), 6);
        EXPECT_EQ(Counted::destroyed(), 0);
    }

    EXPECT_EQ(Counted::constructed(), 6);
    EXPECT_EQ(Counted::destroyed(), 3);
}

TEST(FixedVector, SubscriptOperationChangesElement)
{
    ctp::FixedVector<int, 4> v;

    v.push_back(5);
    v.push_back(7);

    EXPECT_EQ(v[0], 5);
    EXPECT_EQ(v[1], 7);

    v[0] = 9;

    EXPECT_EQ(v[0], 9);
    EXPECT_EQ(v[1], 7);
}

TEST(FixedVectorDeathTest, DiesWhenPushBackOnFull)
{
#ifdef NDEBUG
    GTEST_SKIP() << "asserts are disabled in this build";
#endif

    ctp::FixedVector<int, 2> v;

    v.push_back(5);
    v.push_back(7);

    EXPECT_DEATH(v.push_back(9), "push_back: vector is full");
}

TEST(FixedVectorDeathTest, DiesWhenPopBackOnEmpty)
{
#ifdef NDEBUG
    GTEST_SKIP() << "asserts are disabled in this build";
#endif

    ctp::FixedVector<int, 2> v;

    EXPECT_DEATH(v.pop_back(), "pop_back: vector is empty");
}
