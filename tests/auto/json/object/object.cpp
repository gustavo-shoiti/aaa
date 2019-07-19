#include "deep/json/object.hpp"
#include "deep/json/value.hpp"
#include "deep/json/number.hpp"
#include "deep/json/string.hpp"

#include "gtest/gtest.h"

TEST(JsonObjectTest, DefaultConstructedIsEmpty)
{
    deep::json::object obj;

    EXPECT_EQ(obj.size(), 0);
}

TEST(JsonObjectTest, PreserveInsertionOrder)
{
    std::size_t index = 0;
    const char *expected_order[] = {
        "name",
        "value",
        "type"
    };

    deep::json::object obj1;
    deep::json::object obj2;

    obj1.append("name", "my_test");
    obj1.append("value", 42);
    obj1.append("type", "unit_test");

    obj2["name"] = "my_test";
    obj2["value"] = 42;
    obj2["type"] = "unit_test";

    EXPECT_EQ(obj1.size(), 3);

    for(auto &m : obj1) {
        EXPECT_EQ(m.get_name(), expected_order[index]);
        index++;
    }

    index = 0;
    EXPECT_EQ(obj2.size(), 3);

    for(auto &m : obj2) {
        EXPECT_EQ(m.get_name(), expected_order[index]);
        index++;
    }
}

TEST(JsonObjectTest, DuplicatedMemberInsertionChangesTheMemberValue)
{
    deep::json::object obj;

    obj.append("value", "This is the value");

    EXPECT_EQ(obj.size(), 1);
    ASSERT_TRUE(obj.contains("value"));
    EXPECT_TRUE(obj.at("value").is_string());
    EXPECT_EQ(obj.at("value").to_string(), "This is the value");

    obj.append("value", 15);

    EXPECT_EQ(obj.size(), 1);
    ASSERT_TRUE(obj.contains("value"));
    EXPECT_TRUE(obj.at("value").is_number());
    EXPECT_EQ(obj.at("value").to_number().get_int(), 15);

    obj["value"] = ":)";

    EXPECT_EQ(obj.size(), 1);
    ASSERT_TRUE(obj.contains("value"));
    EXPECT_TRUE(obj.at("value").is_string());
    EXPECT_EQ(obj.at("value").to_string(), ":)");
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
