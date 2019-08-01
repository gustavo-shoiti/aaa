#include "deep/core/functional.hpp"

#include "gtest/gtest.h"

namespace {

int sum(int a, int b)
{
    return a + b;
}

struct S {
    S(int n) : n_(n) {}

    int get_value() const noexcept {
        return this->n_;
    }

    int n_;
};

}

TEST(InvokeTest, WorksForNonMemberFunction)
{
    EXPECT_EQ(5, deep::core::invoke(&sum, 2, 3));
}

TEST(InvokeTest, WorksForPointerToMemberFunction)
{
    S s(2);

    EXPECT_EQ(2, deep::core::invoke(&S::get_value, s));
}

TEST(InvokeTest, WorksForPointerToDataMember)
{
    S s(42);

    EXPECT_EQ(42, deep::core::invoke(&S::n_, s));
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
