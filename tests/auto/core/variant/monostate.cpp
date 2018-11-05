#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

TEST(VariantTest, MonostateHasTrivialSpecialMembers) {
    EXPECT_TRUE(std::is_trivially_default_constructible<deep::core::monostate>::value);
    EXPECT_TRUE(std::is_trivially_copy_constructible<deep::core::monostate>::value);
    EXPECT_TRUE(std::is_trivially_destructible<deep::core::monostate>::value);
    EXPECT_TRUE(std::is_trivially_copy_assignable<deep::core::monostate>::value);
}

TEST(VariantTest, MonostateRelationalOperatorsAreCorrectlyDefined) {
    deep::core::monostate m1, m2;

    EXPECT_TRUE(noexcept(m1 == m2));
    EXPECT_TRUE(noexcept(m1 != m2));
    EXPECT_TRUE(noexcept(m1 < m2));
    EXPECT_TRUE(noexcept(m1 > m2));
    EXPECT_TRUE(noexcept(m1 <= m2));
    EXPECT_TRUE(noexcept(m1 >= m2));

    EXPECT_TRUE(m1 == m2);
    EXPECT_FALSE(m1 != m2);
    EXPECT_FALSE(m1 < m2);
    EXPECT_FALSE(m1 > m2);
    EXPECT_TRUE(m1 <= m2);
    EXPECT_TRUE(m1 >= m2);
}
