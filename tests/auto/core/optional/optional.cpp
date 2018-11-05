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

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
