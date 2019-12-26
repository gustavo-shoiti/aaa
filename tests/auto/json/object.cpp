#include "deep/json/object.hpp"
#include "deep/json/value.hpp"
#include "deep/json/number.hpp"
#include "deep/json/string.hpp"

#include "gtest/gtest.h"

#include <map>
#include <string>
#include <unordered_map>

TEST(JsonTest, ObjectDefaultConstructedIsEmpty)
{
    deep::json::object o;

    EXPECT_TRUE(o.is_empty());
    EXPECT_EQ(0, o.get_size());
}

TEST(JsonTest, ObjectIterateMembersInTheSameOrderAsItWasAdded)
{
    deep::json::object o;

    o["value"] = 15;
    o["name"] = "aaa";

    std::vector<deep::json::string> names;

    for(auto &m : o) {
        names.push_back(m.get_name());
    }

    ASSERT_EQ(2, names.size());
    EXPECT_EQ(names[0], "value");
    EXPECT_EQ(names[1], "name");
}

TEST(JsonTest, ObjectCanBeConstructedFromInitializerList)
{
    deep::json::object obj{
        { "a", 15 },
        { "z", true },
        { "basjdhjsa", "abc" }
    };

    EXPECT_EQ(3, obj.get_size());

    EXPECT_TRUE(obj.contains("a"));
    EXPECT_EQ(deep::json::value_type::number, obj["a"].get_type());
    EXPECT_EQ(15, obj["a"].to_number().get_integer());

    EXPECT_TRUE(obj.contains("z"));
    EXPECT_EQ(deep::json::value_type::boolean, obj["z"].get_type());
    EXPECT_EQ(true, obj["z"].to_boolean().get_bool());

    EXPECT_TRUE(obj.contains("basjdhjsa"));
    EXPECT_EQ(deep::json::value_type::string, obj["basjdhjsa"].get_type());
    EXPECT_STREQ("abc", obj["basjdhjsa"].to_string().get_data());
}

TEST(JsonTest, ObjectCanBeConstructedAndAssignedFromAStdMap)
{
    std::map<std::string, int> std_map{
        {"test01", 15},
        {"test02", 30},
        {"test03", -45}
    };

    std::unordered_map<std::string, bool> std_umap{
        {"success", true},
        {"failure", false}
    };

    deep::json::object obj(std_map);

    EXPECT_EQ(3, obj.get_size());

    EXPECT_TRUE(obj.contains("test01"));
    EXPECT_EQ(deep::json::value_type::number, obj["test01"].get_type());
    EXPECT_EQ(15, obj["test01"].to_number().get_integer());

    EXPECT_TRUE(obj.contains("test02"));
    EXPECT_EQ(deep::json::value_type::number, obj["test02"].get_type());
    EXPECT_EQ(30, obj["test02"].to_number().get_integer());

    EXPECT_TRUE(obj.contains("test03"));
    EXPECT_EQ(deep::json::value_type::number, obj["test03"].get_type());
    EXPECT_EQ(-45, obj["test03"].to_number().get_integer());

    obj = std_umap;

    EXPECT_EQ(2, obj.get_size());

    EXPECT_TRUE(obj.contains("success"));
    EXPECT_EQ(deep::json::value_type::boolean, obj["success"].get_type());
    EXPECT_TRUE(obj["success"].to_boolean().get_bool());

    EXPECT_TRUE(obj.contains("failure"));
    EXPECT_EQ(deep::json::value_type::boolean, obj["failure"].get_type());
    EXPECT_FALSE(obj["failure"].to_boolean().get_bool());
}
