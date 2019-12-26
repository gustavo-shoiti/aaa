#include "deep/json/value.hpp"

#include "gtest/gtest.h"

TEST(JsonTest, ValueDefaultConstructedIsNull)
{
    deep::json::value v;

    EXPECT_EQ(deep::json::value_type::null, v.get_type());
}

TEST(JsonTest, ValueSwitchToCorrectTypeOnAssignment)
{
    deep::json::value v;

    v = "test";

    EXPECT_EQ(deep::json::value_type::string, v.get_type());
    EXPECT_STREQ("test", v.to_string().get_data());

    v = { 10, "str", true };

    {
        auto a = v.to_array();

        EXPECT_EQ(deep::json::value_type::array, v.get_type());
        EXPECT_EQ(3, a.get_size());
    }

    v = nullptr;

    EXPECT_EQ(deep::json::value_type::null, v.get_type());

    v = { {"test01", 1}, {"abc", "def"}, {"Z^", false} };

    {
        auto o = v.to_object();

        EXPECT_EQ(deep::json::value_type::object, v.get_type());
        EXPECT_EQ(3, o.get_size());
        EXPECT_TRUE(o.contains("test01"));
        EXPECT_TRUE(o.contains("abc"));
        EXPECT_TRUE(o.contains("Z^"));
    }
}
