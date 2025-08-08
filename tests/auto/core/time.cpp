#include "deep/core/time.hpp"

#include "gtest/gtest.h"

TEST(TimeTest, InvalidTime)
{
    deep::core::time t(37, 100, 100);

    EXPECT_TRUE(38 == t.get_hour());
    EXPECT_TRUE(41 == t.get_minute());
    EXPECT_TRUE(40 == t.get_second());
    EXPECT_TRUE(0 == t.get_milliseconds());
}

TEST(TimeTest, FromString)
{
    deep::core::result::stack rs;
    deep::core::from_string<deep::core::time>("00:60:00", rs);
    EXPECT_TRUE(rs.has_failed()) << "Máximo: 59 minutos";

    rs.reset();
    deep::core::from_string<deep::core::time>("00:00:60", rs);
    EXPECT_TRUE(rs.has_failed()) << "Máximo: 59 segundos";

    rs.reset();
    deep::core::from_string<deep::core::time>("00:000:00", rs);
    EXPECT_TRUE(rs.has_failed()) << "Minutos com >2 caracteres";

    rs.reset();
    deep::core::from_string<deep::core::time>("00:00:000", rs);
    EXPECT_TRUE(rs.has_failed())<< "Segundos com >2 caracteres";

    rs.reset();
    deep::core::from_string<deep::core::time>("00:00:00.123456789", rs);
    EXPECT_TRUE(rs.has_failed()) << "Milissegundos com no máximo 8 caracteres";

    rs.reset();
    auto time = deep::core::from_string<deep::core::time>("1:2:9.123", rs);
    EXPECT_TRUE(!rs.has_failed()) << "1:2:9.123";
    EXPECT_EQ(1, time.get_hour()) << "1:2:9.123";
    EXPECT_EQ(2, time.get_minute()) << "1:2:9.123";
    EXPECT_EQ(9, time.get_second()) << "1:2:9.123";
    EXPECT_EQ(123, time.get_milliseconds()) << "1:2:9.123";

    time = deep::core::from_string<deep::core::time>("01:02:09", rs);
    EXPECT_TRUE(!rs.has_failed()) << "01:02:09";
    EXPECT_EQ(1, time.get_hour()) << "01:02:09";
    EXPECT_EQ(2, time.get_minute()) << "01:02:09";
    EXPECT_EQ(9, time.get_second()) << "01:02:09";
    EXPECT_EQ(0, time.get_milliseconds()) << "01:02:09";

    time = deep::core::from_string<deep::core::time>("01:59", rs);
    EXPECT_TRUE(!rs.has_failed()) << "01:59";
    EXPECT_EQ(1, time.get_hour()) << "01:59";
    EXPECT_EQ(59, time.get_minute()) << "01:59";
    EXPECT_EQ(0, time.get_second()) << "01:59";
    EXPECT_EQ(0, time.get_milliseconds()) << "01:59";
}
