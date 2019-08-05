#include "deep/core/any.hpp"

#include "gtest/gtest.h"

TEST(AnyTest, DefaultConstructedDoesNotHaveValue)
{
    deep::core::any a;

    EXPECT_FALSE(a.has_value());
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
