#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

TEST(VariantTest, HoldsAlternativeHasTheCorrectExceptionSpecification) {
    deep::core::variant<int> v1;
    deep::core::variant<int, long> v2;

    EXPECT_TRUE(noexcept(deep::core::holds_alternative<int>(v1)));
    EXPECT_TRUE(noexcept(deep::core::holds_alternative<int>(v2)));
    EXPECT_TRUE(noexcept(deep::core::holds_alternative<long>(v2)));
}

TEST(VariantTest, HoldsAlternativeWorksForOneAlternative) {
    deep::core::variant<int> v;

    EXPECT_TRUE(deep::core::holds_alternative<int>(v));
}

TEST(VariantTest, HoldsAlternativeWorksForMultipleAlternatives) {
    deep::core::variant<int, long> v;

    EXPECT_TRUE(deep::core::holds_alternative<int>(v));
    EXPECT_FALSE(deep::core::holds_alternative<long>(v));
}
