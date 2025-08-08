#include "deep/core/datetime.hpp"

#include "gtest/gtest.h"

TEST(DateTimeTest, InvalidTime)
{
    deep::core::date d(01, 01, 2025);
    deep::core::time t(25, 60, 60);
    deep::core::datetime dt(d, t, deep::core::datetime::now().get_offset());

    EXPECT_TRUE(2 == dt.get_time().get_hour());
    EXPECT_TRUE(1 == dt.get_time().get_minute());
    EXPECT_TRUE(0 == dt.get_time().get_second());
    EXPECT_TRUE(0 == dt.get_time().get_milliseconds());
    EXPECT_TRUE(2 == dt.get_date().get_day());
    EXPECT_TRUE(1 == dt.get_date().get_month());
    EXPECT_TRUE(2025 == dt.get_date().get_year());
}
