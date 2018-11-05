#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

#include <string>

namespace {

struct throwing_constructor_t {
    throwing_constructor_t() : value_(0) {}
    throwing_constructor_t(int) noexcept(false) { throw "test"; }
    throwing_constructor_t &operator=(int v) noexcept { this->value_ = v; return *this; }

    int value_;
};

struct throwing_assignment_t {
    throwing_assignment_t() : value_(0) {}
    throwing_assignment_t(int v) noexcept : value_(v) {}
    throwing_assignment_t &operator=(int) noexcept(false) { throw "test"; }

    int value_;
};

}

TEST(VariantTest, AssignmentHasCorrectNoexceptSpecification) {
    struct dummy_t { dummy_t() = default; };

    struct no_throw_t {
        no_throw_t(int) noexcept {}
        no_throw_t &operator=(int) noexcept { return *this; }
    };

    EXPECT_TRUE((std::is_nothrow_assignable<deep::core::variant<dummy_t, no_throw_t>, int>::value));
    EXPECT_FALSE((std::is_nothrow_assignable<deep::core::variant<dummy_t, throwing_constructor_t>, int>::value));
    EXPECT_FALSE((std::is_nothrow_assignable<deep::core::variant<dummy_t, throwing_assignment_t>, int>::value));
}

TEST(VariantTest, DoNotAllowAmbiguousOrInvalidAssignment) {
    EXPECT_FALSE((std::is_assignable<deep::core::variant<long, unsigned int>, int>::value));
    EXPECT_FALSE((std::is_assignable<deep::core::variant<std::string, std::string>, const char *>::value));
    EXPECT_FALSE((std::is_assignable<deep::core::variant<std::string, void *>, int>::value));
}

TEST(VariantTest, BasicAssignmentWorks) {
    deep::core::variant<int> v1(10);

    EXPECT_EQ(0, v1.index());
    EXPECT_EQ(10, deep::core::get<0>(v1));

    v1 = 11;

    EXPECT_EQ(0, v1.index());
    EXPECT_EQ(11, deep::core::get<0>(v1));

    deep::core::variant<int, long> v2(50L);

    EXPECT_EQ(1, v2.index());
    EXPECT_EQ(50, deep::core::get<1>(v2));

    v2 = 51;

    EXPECT_EQ(0, v2.index());
    EXPECT_EQ(51, deep::core::get<0>(v2));

    v2 = 111L;

    EXPECT_EQ(1, v2.index());
    EXPECT_EQ(111, deep::core::get<1>(v2));
}

TEST(VariantTest, AssignmentHasStrongExceptionGuarantee) {
    {
        deep::core::variant<std::string, throwing_constructor_t> v("abc");

        EXPECT_EQ(0, v.index());
        EXPECT_EQ("abc", deep::core::get<std::string>(v));

        EXPECT_ANY_THROW({
            v = 10;
        });

        EXPECT_EQ(0, v.index());
        EXPECT_EQ("abc", deep::core::get<std::string>(v));
    }

    {
        deep::core::variant<std::string, throwing_assignment_t> v("abc");

        EXPECT_EQ(0, v.index());
        EXPECT_EQ("abc", deep::core::get<std::string>(v));

        EXPECT_NO_THROW({
            v = 20;
        });

        EXPECT_EQ(1, v.index());
        EXPECT_EQ(20, deep::core::get<1>(v).value_);

        EXPECT_ANY_THROW({
            v = 30;
        });

        EXPECT_EQ(1, v.index());
        EXPECT_EQ(20, deep::core::get<1>(v).value_);
    }
}
