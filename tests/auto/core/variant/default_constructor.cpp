#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

#include <exception>

namespace {

class test_exception_t : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
    using std::runtime_error::operator=;
};

struct non_default_constructible_t {
    non_default_constructible_t(int) {}
};

struct noexcept_default_constructible_t {
    noexcept_default_constructible_t() noexcept {}
};

struct throwing_default_constructible_t {
    throwing_default_constructible_t() { throw test_exception_t("abc"); }
};

}

TEST(VariantTest, TheDefaultConstructorIsEnabledOnlyWhenTheFirstTypeIsDefaultConstructible) {
    EXPECT_FALSE((std::is_default_constructible<deep::core::variant<non_default_constructible_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::variant<noexcept_default_constructible_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::variant<throwing_default_constructible_t>>::value));
    EXPECT_FALSE((std::is_default_constructible<deep::core::variant<non_default_constructible_t, noexcept_default_constructible_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::variant<noexcept_default_constructible_t, non_default_constructible_t>>::value));
}

TEST(VariantTest, DefaultConstructorHasTheCorrectExceptionSpecification) {
    EXPECT_FALSE((std::is_nothrow_default_constructible<deep::core::variant<non_default_constructible_t>>::value));
    EXPECT_TRUE((std::is_nothrow_default_constructible<deep::core::variant<noexcept_default_constructible_t>>::value));
    EXPECT_FALSE((std::is_nothrow_default_constructible<deep::core::variant<throwing_default_constructible_t>>::value));
    EXPECT_TRUE((std::is_nothrow_default_constructible<deep::core::variant<noexcept_default_constructible_t, throwing_default_constructible_t>>::value));
    EXPECT_FALSE((std::is_nothrow_default_constructible<deep::core::variant<throwing_default_constructible_t, noexcept_default_constructible_t>>::value));
}

TEST(VariantTest, DefaultConstructorThrowsTheCorrectException) {
    using local_variant_t = deep::core::variant<throwing_default_constructible_t, int>;

    EXPECT_THROW(local_variant_t v, test_exception_t);
}

TEST(VariantTest, DefaultConstructorWorks) {
    deep::core::variant<noexcept_default_constructible_t> v1;

    EXPECT_EQ(0, v1.index());

    deep::core::variant<noexcept_default_constructible_t, throwing_default_constructible_t> v2;

    EXPECT_EQ(0, v2.index());
}
