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
