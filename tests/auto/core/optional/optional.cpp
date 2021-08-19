#include "deep/core/optional.hpp"

#include "gtest/gtest.h"

#include <type_traits>

TEST(OptionalTest, HasTrivialDestructorAsRequired) {
    struct S1 {};
    struct S2 { ~S2(); };

    ASSERT_TRUE(std::is_trivially_destructible<S1>::value);
    ASSERT_FALSE(std::is_trivially_destructible<S2>::value);

    using opt_S1 = deep::core::optional<S1>;
    using opt_S2 = deep::core::optional<S2>;

    EXPECT_TRUE(std::is_trivially_destructible<opt_S1>::value);
    EXPECT_FALSE(std::is_trivially_destructible<opt_S2>::value);
}

TEST(OptionalTest, DefaultConstructedDoesNotHaveValue)
{
    deep::core::optional<int> opt1;
    deep::core::optional<double> opt2(deep::core::nullopt);

    EXPECT_FALSE(opt1.has_value());
    EXPECT_FALSE(opt2.has_value());
}

namespace {
namespace converting_assignment_test {

enum class op_t {
    default_constructed,
    copy_constructed,
    move_constructed,
    copy_assigned,
    move_assigned,
    copy_constructed_from_A,
    move_constructed_from_A,
    copy_assigned_from_A,
    move_assigned_from_A
};

struct A {
    A() : op_(converting_assignment_test::op_t::default_constructed) {}
    A(A &&) : op_(converting_assignment_test::op_t::move_constructed) {}
    A(const A &) : op_(converting_assignment_test::op_t::copy_constructed) {}

    A &operator=(A &&) { this->op_ = converting_assignment_test::op_t::move_assigned; return *this; }
    A &operator=(const A &) { this->op_ = converting_assignment_test::op_t::copy_assigned; return *this; }

    converting_assignment_test::op_t op_;
};

struct B {
    B() : op_(converting_assignment_test::op_t::default_constructed) {}
    B(B &&) : op_(converting_assignment_test::op_t::move_constructed) {}
    B(const B &) : op_(converting_assignment_test::op_t::copy_constructed) {}
    B(A &&) : op_(converting_assignment_test::op_t::move_constructed_from_A) {}
    B(const A &) : op_(converting_assignment_test::op_t::copy_constructed_from_A) {}

    B &operator=(B &&) { this->op_ = converting_assignment_test::op_t::move_assigned; return *this; }
    B &operator=(const B &) { this->op_ = converting_assignment_test::op_t::copy_assigned; return *this; }
    B &operator=(A &&) { this->op_ = converting_assignment_test::op_t::move_assigned_from_A; return *this; }
    B &operator=(const A &) { this->op_ = converting_assignment_test::op_t::copy_assigned_from_A; return *this; }

    converting_assignment_test::op_t op_;
};

}
}

TEST(OptionalTest, ConvertingAssignmentOperatorWorkAsExpected)
{
    deep::core::optional<converting_assignment_test::A> opt1{deep::core::in_place_t{}};
    deep::core::optional<converting_assignment_test::B> opt2{deep::core::in_place_t{}};
    deep::core::optional<converting_assignment_test::B> opt3;
    deep::core::optional<converting_assignment_test::B> opt4;

    ASSERT_TRUE(opt1.has_value());
    ASSERT_TRUE(opt2.has_value());
    ASSERT_FALSE(opt3.has_value());
    ASSERT_FALSE(opt4.has_value());
    ASSERT_EQ(opt1->op_, converting_assignment_test::op_t::default_constructed);
    ASSERT_EQ(opt2->op_, converting_assignment_test::op_t::default_constructed);

    EXPECT_FALSE((std::is_assignable<decltype(opt1) &, decltype(opt2) &&>::value));
    EXPECT_FALSE((std::is_assignable<decltype(opt1) &, const decltype(opt2) &>::value));
    EXPECT_TRUE((std::is_assignable<decltype(opt2) &, decltype(opt1) &&>::value));
    EXPECT_TRUE((std::is_assignable<decltype(opt2) &, const decltype(opt1) &>::value));

    opt2 = opt1;

    EXPECT_TRUE(opt2.has_value());
    EXPECT_EQ(opt2->op_, converting_assignment_test::op_t::copy_assigned_from_A);

    opt2 = deep::core::optional<converting_assignment_test::A>{converting_assignment_test::A{}};

    EXPECT_TRUE(opt2.has_value());
    EXPECT_EQ(opt2->op_, converting_assignment_test::op_t::move_assigned_from_A);

    opt2 = deep::core::optional<converting_assignment_test::A>{};

    EXPECT_FALSE(opt2.has_value());

    opt3 = opt1;

    EXPECT_TRUE(opt3.has_value());
    EXPECT_EQ(opt3->op_, converting_assignment_test::op_t::copy_constructed_from_A);

    opt4 = deep::core::optional<converting_assignment_test::A>{converting_assignment_test::A{}};

    EXPECT_TRUE(opt4.has_value());
    EXPECT_EQ(opt4->op_, converting_assignment_test::op_t::move_constructed_from_A);
}
