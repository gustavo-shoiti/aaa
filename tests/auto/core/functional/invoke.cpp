#include "deep/core/functional.hpp"

#include "gtest/gtest.h"

namespace {

int sum(int a, int b)
{
    return a + b;
}

}

TEST(InvokeTest, WorksForNonMemberFunction) {
    EXPECT_EQ(5, deep::core::invoke(&sum, 2, 3));
}
