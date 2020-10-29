#include "deep/core/expected.hpp"

#include "gtest/gtest.h"

namespace {
namespace expected_test {

class default_constructible
{
public:
    default_constructible() noexcept(false);
};

class noexcept_default_constructible
{
public:
    noexcept_default_constructible() noexcept(true);
};

class protected_default_constructor
{
protected:
    protected_default_constructor();
};

class non_default_constructible
{
public:
    non_default_constructible() = delete;
};

}
}

TEST(ExpectedTest, DefaultConstructorIsCorrectlyDefined)
{
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<expected_test::default_constructible, int>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<expected_test::default_constructible, expected_test::non_default_constructible>>::value));
    EXPECT_FALSE((std::is_default_constructible<deep::core::expected<expected_test::protected_default_constructor, int>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<void, int>>::value));
}
