#include "deep/json/array.hpp"
#include "deep/json/value.hpp"
#include "deep/json/number.hpp"
#include "deep/json/string.hpp"

#include "gtest/gtest.h"

#include <vector>

TEST(JsonArrayTest, DefaultConstructedIsEmpty)
{
    deep::json::array a;

    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());
}

TEST(JsonArrayTest, PreserveOrderWhenCopied)
{
    deep::json::array a1;

    a1.push_back("AAA");
    a1.push_back(5);
    a1.push_back("BBB");
    a1.push_back(10);

    deep::json::array a2 = a1;

    ASSERT_EQ(a1.size(), 4);
    ASSERT_EQ(a2.size(), 4);

    EXPECT_TRUE(a1[0].is_string());
    EXPECT_EQ(a1[0].to_string(), "AAA");
    EXPECT_TRUE(a1[1].is_number());
    EXPECT_EQ(a1[1].to_number().get_int(), 5);
    EXPECT_TRUE(a1[2].is_string());
    EXPECT_EQ(a1[2].to_string(), "BBB");
    EXPECT_TRUE(a1[3].is_number());
    EXPECT_EQ(a1[3].to_number().get_int(), 10);

    EXPECT_TRUE(a2[0].is_string());
    EXPECT_EQ(a2[0].to_string(), "AAA");
    EXPECT_TRUE(a2[1].is_number());
    EXPECT_EQ(a2[1].to_number().get_int(), 5);
    EXPECT_TRUE(a2[2].is_string());
    EXPECT_EQ(a2[2].to_string(), "BBB");
    EXPECT_TRUE(a2[3].is_number());
    EXPECT_EQ(a2[3].to_number().get_int(), 10);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
