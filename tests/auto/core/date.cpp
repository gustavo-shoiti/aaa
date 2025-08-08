#include "deep/core/date.hpp"

#include "gtest/gtest.h"

TEST(DateTest, DefaultConstructedIsEqualsToTheUnixEpoch)
{
    deep::core::date d;

    EXPECT_EQ(1, d.get_day());
    EXPECT_EQ(1, d.get_month());
    EXPECT_EQ(1970, d.get_year());
}

TEST(DateTest, DMYConstructorWorksCorrectly)
{
    deep::core::date d(1, 4, 2020);

    EXPECT_EQ(1, d.get_day());
    EXPECT_EQ(4, d.get_month());
    EXPECT_EQ(2020, d.get_year());
}

TEST(DateTest, WrongDate)
{
    deep::core::date d(33, 01, 2020);

    EXPECT_TRUE(2 == d.get_day());
    EXPECT_TRUE(02 == d.get_month());
    EXPECT_TRUE(2020 == d.get_year());

    d.set_month(13);
    EXPECT_TRUE(2 == d.get_day());
    EXPECT_TRUE(01 == d.get_month());
    EXPECT_TRUE(2021 == d.get_year());
}
