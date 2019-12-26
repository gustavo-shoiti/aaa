#include "deep/json/boolean.hpp"

#include "gtest/gtest.h"

TEST(JsonTest, BooleanDefaultContructedIsFalse)
{
    EXPECT_FALSE(deep::json::boolean());
}

TEST(JsonTest, BooleanCannotBeAssignedFromIntegral)
{
    EXPECT_TRUE((std::is_assignable<deep::json::boolean &, bool>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::boolean &, const bool>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::boolean &, void *>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::boolean &, int>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::boolean &, unsigned int>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::boolean &, unsigned int &>::value));
}

TEST(JsonTest, BooleanIsExplicitlyConvertibleToBool)
{
    deep::json::boolean b1 = true;
    deep::json::boolean b2 = false;

    EXPECT_FALSE((std::is_convertible<deep::json::boolean, bool>::value));
    EXPECT_TRUE(static_cast<bool>(b1));
    EXPECT_FALSE(static_cast<bool>(b2));
}

TEST(JsonTest, BooleanComparsionWorks)
{
    deep::json::boolean b1 = true;
    deep::json::boolean b2 = false;

    EXPECT_TRUE(b1 == b1);
    EXPECT_FALSE(b1 == b2);
    EXPECT_TRUE(b1 == true);
    EXPECT_FALSE(b1 == false);
    EXPECT_FALSE(b2 == b1);
    EXPECT_TRUE(true == b1);
    EXPECT_FALSE(false == b1);

    EXPECT_FALSE(b1 != b1);
    EXPECT_TRUE(b1 != b2);
    EXPECT_FALSE(b1 != true);
    EXPECT_TRUE(b1 != false);
    EXPECT_TRUE(b2 != b1);
    EXPECT_FALSE(true != b1);
    EXPECT_TRUE(false != b1);

    EXPECT_FALSE(b1 < b1);
    EXPECT_FALSE(b1 < b2);
    EXPECT_FALSE(b1 < true);
    EXPECT_FALSE(b1 < false);
    EXPECT_TRUE(b2 < b1);
    EXPECT_FALSE(true < b1);
    EXPECT_TRUE(false < b1);

    EXPECT_TRUE(b1 <= b1);
    EXPECT_FALSE(b1 <= b2);
    EXPECT_TRUE(b1 <= true);
    EXPECT_FALSE(b1 <= false);
    EXPECT_TRUE(b2 <= b1);
    EXPECT_TRUE(true <= b1);
    EXPECT_TRUE(false <= b1);

    EXPECT_FALSE(b1 > b1);
    EXPECT_TRUE(b1 > b2);
    EXPECT_FALSE(b1 > true);
    EXPECT_TRUE(b1 > false);
    EXPECT_FALSE(b2 > b1);
    EXPECT_FALSE(true > b1);
    EXPECT_FALSE(false > b1);

    EXPECT_TRUE(b1 >= b1);
    EXPECT_TRUE(b1 >= b2);
    EXPECT_TRUE(b1 >= true);
    EXPECT_TRUE(b1 >= false);
    EXPECT_FALSE(b2 >= b1);
    EXPECT_TRUE(true >= b1);
    EXPECT_FALSE(false >= b1);
}
