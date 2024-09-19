#include "deep/core/string_converter.hpp"
#include "deep/core/datetime.hpp"

#include "gtest/gtest.h"

TEST(StringConverterTest, datetime)
{
    deep::core::result::stack rs;

    deep::core::date a(10, 06, 2019);
    deep::core::time b(6, 44, 36);
    deep::core::datetime c(a, b, -7200);

    std::string datetime = deep::core::to_string(c, rs);

    EXPECT_FALSE(rs.has_failed());

    auto d = deep::core::from_string<deep::core::datetime>(datetime, rs);

    EXPECT_FALSE(rs.has_failed());

    deep::core::chars_converter<deep::core::datetime> converter;
    converter.format_ = "ddMMyyyy";

    a = deep::core::date(01, 02, 2024);
    b = deep::core::time(13, 02, 03);
    c = deep::core::datetime(a, b, -10800);

    datetime = deep::core::to_string(converter, c, rs);
    EXPECT_EQ(datetime, "01022024");

    converter.format_ = "yy-MM-dd";
    datetime = deep::core::to_string(converter, c, rs);
    EXPECT_EQ(datetime, "24-02-01");

    converter.format_ = "'yy-MM-dd'";
    datetime = deep::core::to_string(converter, c, rs);
    EXPECT_EQ(datetime, "yy-MM-dd");

    converter.format_ = "hh:mm:ss.zzz";
    datetime = deep::core::to_string(converter, c, rs);
    EXPECT_EQ(datetime, "13:02:03.000");

    converter.format_ = "hh:mm:ss.zzz AP";
    datetime = deep::core::to_string(converter, c, rs);
    EXPECT_EQ(datetime, "01:02:03.000 PM");

    converter.format_ = "hh:mm:ss.zzzt AP";
    datetime = deep::core::to_string(converter, c, rs);
    EXPECT_EQ(datetime, "01:02:03.000-03:00 PM");
}

TEST(StringConverterTest, time)
{
    deep::core::result::stack rs;

    deep::core::time a(6, 44, 36);

    std::string time = deep::core::to_string(a, rs);

    EXPECT_FALSE(rs.has_failed());

    auto b = deep::core::from_string<deep::core::time>(time, rs);

    EXPECT_FALSE(rs.has_failed());
}

TEST(StringConverterTest, date)
{
    deep::core::result::stack rs;

    deep::core::date a(10, 06, 2019);

    std::string date = deep::core::to_string(a, rs);

    EXPECT_FALSE(rs.has_failed());

    auto b = deep::core::from_string<deep::core::date>(date, rs);

    EXPECT_FALSE(rs.has_failed());
}

TEST(StringConverterTest, integer) {

    deep::core::result::stack rs;
    std::string str;

    int number = 0;
    deep::core::to_string(str, rs);

    EXPECT_FALSE(rs.has_failed());

    /* to_chars */
    auto s = deep::core::chars_converter<int>();
    s.base_ = 8;
    s.minimum_ = 12;

    number = 21654;
    str = deep::core::to_string(s, number, rs);

    EXPECT_FALSE(rs.has_failed());

    /* to_value */
    auto ss = deep::core::value_converter<int>();
    ss.base_ = 8;

    auto number2 = deep::core::from_string<int>(ss, str, rs);

    EXPECT_FALSE(rs.has_failed());

    EXPECT_EQ(number, number2);
}
