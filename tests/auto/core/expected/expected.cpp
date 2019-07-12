#include "deep/core/expected.hpp"

#include "gtest/gtest.h"

#include <type_traits>
#include <string>

DEEPBASE_REGISTER_EXPECTED_TYPE(int)
DEEPBASE_REGISTER_EXPECTED_TYPE(std::string)

TEST(ExpectedTest, CanBeDefaultConstructedOnlyWhenTIsVoid)
{
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<void>>::value);
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<const void>>::value);
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<volatile void>>::value);
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<const volatile void>>::value);

    EXPECT_FALSE(std::is_default_constructible<deep::core::expected<void *>>::value);
    EXPECT_FALSE(std::is_default_constructible<deep::core::expected<int>>::value);
    EXPECT_FALSE(std::is_default_constructible<deep::core::expected<std::string>>::value);
}

TEST(ExpectedTest, DefaultConstructedDoesNotHoldAnError)
{
    deep::core::expected<void> e1;
    deep::core::expected<const void> e2;
    deep::core::expected<volatile void> e3;
    deep::core::expected<const volatile void> e4;

    EXPECT_FALSE(e1.has_error());
    EXPECT_FALSE(e2.has_error());
    EXPECT_FALSE(e3.has_error());
    EXPECT_FALSE(e4.has_error());
}

TEST(ExpectedTest, GetValueReturnsNullptrIfCurrentlyHoldingAnError)
{
    deep::core::expected<std::string> e1("abcd");
    deep::core::expected<std::string> e2 = deep::core::make_unexpected<int>(10);
    deep::core::expected<std::string> e3 = deep::core::make_unexpected<std::string>("def");

    ASSERT_FALSE(e1.has_error());
    ASSERT_NE(e1.get_value(), nullptr);
    EXPECT_EQ(*e1.get_value(), "abcd");

    EXPECT_TRUE(e2.has_error());
    EXPECT_EQ(e2.get_value(), nullptr);

    EXPECT_TRUE(e3.has_error());
    EXPECT_EQ(e3.get_value(), nullptr);
}

TEST(ExpectedTest, ErrorsAreStoredCorrectly)
{
    deep::core::expected<std::string> e1("abcd");
    deep::core::expected<std::string> e2 = deep::core::make_unexpected<int>(10);
    deep::core::expected<std::string> e3 = deep::core::make_unexpected<std::string>("def");
    deep::core::expected<void> e4;
    deep::core::expected<void> e5 = deep::core::make_unexpected<int>(42);
    deep::core::expected<void> e6 = deep::core::make_unexpected<std::string>("ghi");

    EXPECT_TRUE(e1.has_value());
    EXPECT_FALSE(e1.has_error());

    ASSERT_FALSE(e2.has_value());
    ASSERT_TRUE(e2.has_error());
    EXPECT_EQ(e2.get_error<std::string>(), nullptr);
    ASSERT_NE(e2.get_error<int>(), nullptr);
    EXPECT_EQ(*e2.get_error<int>(), 10);

    ASSERT_FALSE(e3.has_value());
    ASSERT_TRUE(e3.has_error());
    EXPECT_EQ(e3.get_error<int>(), nullptr);
    ASSERT_NE(e3.get_error<std::string>(), nullptr);
    EXPECT_EQ(*e3.get_error<std::string>(), "def");

    EXPECT_FALSE(e4.has_error());

    ASSERT_TRUE(e5.has_error());
    EXPECT_EQ(e5.get_error<std::string>(), nullptr);
    ASSERT_NE(e5.get_error<int>(), nullptr);
    EXPECT_EQ(*e5.get_error<int>(), 42);

    ASSERT_TRUE(e6.has_error());
    EXPECT_EQ(e6.get_error<int>(), nullptr);
    ASSERT_NE(e6.get_error<std::string>(), nullptr);
    EXPECT_EQ(*e6.get_error<std::string>(), "ghi");
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
