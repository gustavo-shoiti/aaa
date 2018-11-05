#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

TEST(VariantTest, EqualsToOperatorWork) {
    deep::core::variant<int, long> v1(10);
    deep::core::variant<int, long> v2(10);
    deep::core::variant<int, long> v3(10L);
    deep::core::variant<int, long> v4(10L);
    deep::core::variant<int, long> v5(20);
    deep::core::variant<int, long> v6(20);
    deep::core::variant<int, long> v7(20L);
    deep::core::variant<int, long> v8(20L);

    EXPECT_TRUE(v1 == v1);
    EXPECT_TRUE(v1 == v2);
    EXPECT_FALSE(v1 == v3);
    EXPECT_FALSE(v1 == v4);
    EXPECT_FALSE(v1 == v5);
    EXPECT_FALSE(v1 == v6);
    EXPECT_FALSE(v1 == v7);
    EXPECT_FALSE(v1 == v8);

    EXPECT_TRUE(v2 == v1);
    EXPECT_TRUE(v2 == v2);
    EXPECT_FALSE(v2 == v3);
    EXPECT_FALSE(v2 == v4);
    EXPECT_FALSE(v2 == v5);
    EXPECT_FALSE(v2 == v6);
    EXPECT_FALSE(v2 == v7);
    EXPECT_FALSE(v2 == v8);

    EXPECT_FALSE(v3 == v1);
    EXPECT_FALSE(v3 == v2);
    EXPECT_TRUE(v3 == v3);
    EXPECT_TRUE(v3 == v4);
    EXPECT_FALSE(v3 == v5);
    EXPECT_FALSE(v3 == v6);
    EXPECT_FALSE(v3 == v7);
    EXPECT_FALSE(v3 == v8);

    EXPECT_FALSE(v4 == v1);
    EXPECT_FALSE(v4 == v2);
    EXPECT_TRUE(v4 == v3);
    EXPECT_TRUE(v4 == v4);
    EXPECT_FALSE(v4 == v5);
    EXPECT_FALSE(v4 == v6);
    EXPECT_FALSE(v4 == v7);
    EXPECT_FALSE(v4 == v8);

    EXPECT_FALSE(v5 == v1);
    EXPECT_FALSE(v5 == v2);
    EXPECT_FALSE(v5 == v3);
    EXPECT_FALSE(v5 == v4);
    EXPECT_TRUE(v5 == v5);
    EXPECT_TRUE(v5 == v6);
    EXPECT_FALSE(v5 == v7);
    EXPECT_FALSE(v5 == v8);

    EXPECT_FALSE(v6 == v1);
    EXPECT_FALSE(v6 == v2);
    EXPECT_FALSE(v6 == v3);
    EXPECT_FALSE(v6 == v4);
    EXPECT_TRUE(v6 == v5);
    EXPECT_TRUE(v6 == v6);
    EXPECT_FALSE(v6 == v7);
    EXPECT_FALSE(v6 == v8);

    EXPECT_FALSE(v7 == v1);
    EXPECT_FALSE(v7 == v2);
    EXPECT_FALSE(v7 == v3);
    EXPECT_FALSE(v7 == v4);
    EXPECT_FALSE(v7 == v5);
    EXPECT_FALSE(v7 == v6);
    EXPECT_TRUE(v7 == v7);
    EXPECT_TRUE(v7 == v8);

    EXPECT_FALSE(v8 == v1);
    EXPECT_FALSE(v8 == v2);
    EXPECT_FALSE(v8 == v3);
    EXPECT_FALSE(v8 == v4);
    EXPECT_FALSE(v8 == v5);
    EXPECT_FALSE(v8 == v6);
    EXPECT_TRUE(v8 == v7);
    EXPECT_TRUE(v8 == v8);
}

TEST(VariantTest, NotEqualsToOperatorWork) {
    deep::core::variant<int, long> v1(10);
    deep::core::variant<int, long> v2(10);
    deep::core::variant<int, long> v3(10L);
    deep::core::variant<int, long> v4(10L);
    deep::core::variant<int, long> v5(20);
    deep::core::variant<int, long> v6(20);
    deep::core::variant<int, long> v7(20L);
    deep::core::variant<int, long> v8(20L);

    EXPECT_FALSE(v1 != v1);
    EXPECT_FALSE(v1 != v2);
    EXPECT_TRUE(v1 != v3);
    EXPECT_TRUE(v1 != v4);
    EXPECT_TRUE(v1 != v5);
    EXPECT_TRUE(v1 != v6);
    EXPECT_TRUE(v1 != v7);
    EXPECT_TRUE(v1 != v8);

    EXPECT_FALSE(v2 != v1);
    EXPECT_FALSE(v2 != v2);
    EXPECT_TRUE(v2 != v3);
    EXPECT_TRUE(v2 != v4);
    EXPECT_TRUE(v2 != v5);
    EXPECT_TRUE(v2 != v6);
    EXPECT_TRUE(v2 != v7);
    EXPECT_TRUE(v2 != v8);

    EXPECT_TRUE(v3 != v1);
    EXPECT_TRUE(v3 != v2);
    EXPECT_FALSE(v3 != v3);
    EXPECT_FALSE(v3 != v4);
    EXPECT_TRUE(v3 != v5);
    EXPECT_TRUE(v3 != v6);
    EXPECT_TRUE(v3 != v7);
    EXPECT_TRUE(v3 != v8);

    EXPECT_TRUE(v4 != v1);
    EXPECT_TRUE(v4 != v2);
    EXPECT_FALSE(v4 != v3);
    EXPECT_FALSE(v4 != v4);
    EXPECT_TRUE(v4 != v5);
    EXPECT_TRUE(v4 != v6);
    EXPECT_TRUE(v4 != v7);
    EXPECT_TRUE(v4 != v8);

    EXPECT_TRUE(v5 != v1);
    EXPECT_TRUE(v5 != v2);
    EXPECT_TRUE(v5 != v3);
    EXPECT_TRUE(v5 != v4);
    EXPECT_FALSE(v5 != v5);
    EXPECT_FALSE(v5 != v6);
    EXPECT_TRUE(v5 != v7);
    EXPECT_TRUE(v5 != v8);

    EXPECT_TRUE(v6 != v1);
    EXPECT_TRUE(v6 != v2);
    EXPECT_TRUE(v6 != v3);
    EXPECT_TRUE(v6 != v4);
    EXPECT_FALSE(v6 != v5);
    EXPECT_FALSE(v6 != v6);
    EXPECT_TRUE(v6 != v7);
    EXPECT_TRUE(v6 != v8);

    EXPECT_TRUE(v7 != v1);
    EXPECT_TRUE(v7 != v2);
    EXPECT_TRUE(v7 != v3);
    EXPECT_TRUE(v7 != v4);
    EXPECT_TRUE(v7 != v5);
    EXPECT_TRUE(v7 != v6);
    EXPECT_FALSE(v7 != v7);
    EXPECT_FALSE(v7 != v8);

    EXPECT_TRUE(v8 != v1);
    EXPECT_TRUE(v8 != v2);
    EXPECT_TRUE(v8 != v3);
    EXPECT_TRUE(v8 != v4);
    EXPECT_TRUE(v8 != v5);
    EXPECT_TRUE(v8 != v6);
    EXPECT_FALSE(v8 != v7);
    EXPECT_FALSE(v8 != v8);
}

TEST(VariantTest, LessThanOperatorWork) {
    deep::core::variant<int, long> v1(10);
    deep::core::variant<int, long> v2(10);
    deep::core::variant<int, long> v3(10L);
    deep::core::variant<int, long> v4(10L);
    deep::core::variant<int, long> v5(20);
    deep::core::variant<int, long> v6(20);
    deep::core::variant<int, long> v7(20L);
    deep::core::variant<int, long> v8(20L);

    EXPECT_FALSE(v1 < v1);
    EXPECT_FALSE(v1 < v2);
    EXPECT_TRUE(v1 < v3);
    EXPECT_TRUE(v1 < v4);
    EXPECT_TRUE(v1 < v5);
    EXPECT_TRUE(v1 < v6);
    EXPECT_TRUE(v1 < v7);
    EXPECT_TRUE(v1 < v8);

    EXPECT_FALSE(v2 < v1);
    EXPECT_FALSE(v2 < v2);
    EXPECT_TRUE(v2 < v3);
    EXPECT_TRUE(v2 < v4);
    EXPECT_TRUE(v2 < v5);
    EXPECT_TRUE(v2 < v6);
    EXPECT_TRUE(v2 < v7);
    EXPECT_TRUE(v2 < v8);

    EXPECT_FALSE(v3 < v1);
    EXPECT_FALSE(v3 < v2);
    EXPECT_FALSE(v3 < v3);
    EXPECT_FALSE(v3 < v4);
    EXPECT_FALSE(v3 < v5);
    EXPECT_FALSE(v3 < v6);
    EXPECT_TRUE(v3 < v7);
    EXPECT_TRUE(v3 < v8);

    EXPECT_FALSE(v4 < v1);
    EXPECT_FALSE(v4 < v2);
    EXPECT_FALSE(v4 < v3);
    EXPECT_FALSE(v4 < v4);
    EXPECT_FALSE(v4 < v5);
    EXPECT_FALSE(v4 < v6);
    EXPECT_TRUE(v4 < v7);
    EXPECT_TRUE(v4 < v8);

    EXPECT_FALSE(v5 < v1);
    EXPECT_FALSE(v5 < v2);
    EXPECT_TRUE(v5 < v3);
    EXPECT_TRUE(v5 < v4);
    EXPECT_FALSE(v5 < v5);
    EXPECT_FALSE(v5 < v6);
    EXPECT_TRUE(v5 < v7);
    EXPECT_TRUE(v5 < v8);

    EXPECT_FALSE(v6 < v1);
    EXPECT_FALSE(v6 < v2);
    EXPECT_TRUE(v6 < v3);
    EXPECT_TRUE(v6 < v4);
    EXPECT_FALSE(v6 < v5);
    EXPECT_FALSE(v6 < v6);
    EXPECT_TRUE(v6 < v7);
    EXPECT_TRUE(v6 < v8);

    EXPECT_FALSE(v7 < v1);
    EXPECT_FALSE(v7 < v2);
    EXPECT_FALSE(v7 < v3);
    EXPECT_FALSE(v7 < v4);
    EXPECT_FALSE(v7 < v5);
    EXPECT_FALSE(v7 < v6);
    EXPECT_FALSE(v7 < v7);
    EXPECT_FALSE(v7 < v8);

    EXPECT_FALSE(v8 < v1);
    EXPECT_FALSE(v8 < v2);
    EXPECT_FALSE(v8 < v3);
    EXPECT_FALSE(v8 < v4);
    EXPECT_FALSE(v8 < v5);
    EXPECT_FALSE(v8 < v6);
    EXPECT_FALSE(v8 < v7);
    EXPECT_FALSE(v8 < v8);
}

TEST(VariantTest, GreaterThanOperatorWork) {
    deep::core::variant<int, long> v1(10);
    deep::core::variant<int, long> v2(10);
    deep::core::variant<int, long> v3(10L);
    deep::core::variant<int, long> v4(10L);
    deep::core::variant<int, long> v5(20);
    deep::core::variant<int, long> v6(20);
    deep::core::variant<int, long> v7(20L);
    deep::core::variant<int, long> v8(20L);

    EXPECT_FALSE(v1 > v1);
    EXPECT_FALSE(v1 > v2);
    EXPECT_FALSE(v1 > v3);
    EXPECT_FALSE(v1 > v4);
    EXPECT_FALSE(v1 > v5);
    EXPECT_FALSE(v1 > v6);
    EXPECT_FALSE(v1 > v7);
    EXPECT_FALSE(v1 > v8);

    EXPECT_FALSE(v2 > v1);
    EXPECT_FALSE(v2 > v2);
    EXPECT_FALSE(v2 > v3);
    EXPECT_FALSE(v2 > v4);
    EXPECT_FALSE(v2 > v5);
    EXPECT_FALSE(v2 > v6);
    EXPECT_FALSE(v2 > v7);
    EXPECT_FALSE(v2 > v8);

    EXPECT_TRUE(v3 > v1);
    EXPECT_TRUE(v3 > v2);
    EXPECT_FALSE(v3 > v3);
    EXPECT_FALSE(v3 > v4);
    EXPECT_TRUE(v3 > v5);
    EXPECT_TRUE(v3 > v6);
    EXPECT_FALSE(v3 > v7);
    EXPECT_FALSE(v3 > v8);

    EXPECT_TRUE(v4 > v1);
    EXPECT_TRUE(v4 > v2);
    EXPECT_FALSE(v4 > v3);
    EXPECT_FALSE(v4 > v4);
    EXPECT_TRUE(v4 > v5);
    EXPECT_TRUE(v4 > v6);
    EXPECT_FALSE(v4 > v7);
    EXPECT_FALSE(v4 > v8);

    EXPECT_TRUE(v5 > v1);
    EXPECT_TRUE(v5 > v2);
    EXPECT_FALSE(v5 > v3);
    EXPECT_FALSE(v5 > v4);
    EXPECT_FALSE(v5 > v5);
    EXPECT_FALSE(v5 > v6);
    EXPECT_FALSE(v5 > v7);
    EXPECT_FALSE(v5 > v8);

    EXPECT_TRUE(v6 > v1);
    EXPECT_TRUE(v6 > v2);
    EXPECT_FALSE(v6 > v3);
    EXPECT_FALSE(v6 > v4);
    EXPECT_FALSE(v6 > v5);
    EXPECT_FALSE(v6 > v6);
    EXPECT_FALSE(v6 > v7);
    EXPECT_FALSE(v6 > v8);

    EXPECT_TRUE(v7 > v1);
    EXPECT_TRUE(v7 > v2);
    EXPECT_TRUE(v7 > v3);
    EXPECT_TRUE(v7 > v4);
    EXPECT_TRUE(v7 > v5);
    EXPECT_TRUE(v7 > v6);
    EXPECT_FALSE(v7 > v7);
    EXPECT_FALSE(v7 > v8);

    EXPECT_TRUE(v8 > v1);
    EXPECT_TRUE(v8 > v2);
    EXPECT_TRUE(v8 > v3);
    EXPECT_TRUE(v8 > v4);
    EXPECT_TRUE(v8 > v5);
    EXPECT_TRUE(v8 > v6);
    EXPECT_FALSE(v8 > v7);
    EXPECT_FALSE(v8 > v8);
}

TEST(VariantTest, LessThanOrEqualsOperatorWork) {
    deep::core::variant<int, long> v1(10);
    deep::core::variant<int, long> v2(10);
    deep::core::variant<int, long> v3(10L);
    deep::core::variant<int, long> v4(10L);
    deep::core::variant<int, long> v5(20);
    deep::core::variant<int, long> v6(20);
    deep::core::variant<int, long> v7(20L);
    deep::core::variant<int, long> v8(20L);

    EXPECT_TRUE(v1 <= v1);
    EXPECT_TRUE(v1 <= v2);
    EXPECT_TRUE(v1 <= v3);
    EXPECT_TRUE(v1 <= v4);
    EXPECT_TRUE(v1 <= v5);
    EXPECT_TRUE(v1 <= v6);
    EXPECT_TRUE(v1 <= v7);
    EXPECT_TRUE(v1 <= v8);

    EXPECT_TRUE(v2 <= v1);
    EXPECT_TRUE(v2 <= v2);
    EXPECT_TRUE(v2 <= v3);
    EXPECT_TRUE(v2 <= v4);
    EXPECT_TRUE(v2 <= v5);
    EXPECT_TRUE(v2 <= v6);
    EXPECT_TRUE(v2 <= v7);
    EXPECT_TRUE(v2 <= v8);

    EXPECT_FALSE(v3 <= v1);
    EXPECT_FALSE(v3 <= v2);
    EXPECT_TRUE(v3 <= v3);
    EXPECT_TRUE(v3 <= v4);
    EXPECT_FALSE(v3 <= v5);
    EXPECT_FALSE(v3 <= v6);
    EXPECT_TRUE(v3 <= v7);
    EXPECT_TRUE(v3 <= v8);

    EXPECT_FALSE(v4 <= v1);
    EXPECT_FALSE(v4 <= v2);
    EXPECT_TRUE(v4 <= v3);
    EXPECT_TRUE(v4 <= v4);
    EXPECT_FALSE(v4 <= v5);
    EXPECT_FALSE(v4 <= v6);
    EXPECT_TRUE(v4 <= v7);
    EXPECT_TRUE(v4 <= v8);

    EXPECT_FALSE(v5 <= v1);
    EXPECT_FALSE(v5 <= v2);
    EXPECT_TRUE(v5 <= v3);
    EXPECT_TRUE(v5 <= v4);
    EXPECT_TRUE(v5 <= v5);
    EXPECT_TRUE(v5 <= v6);
    EXPECT_TRUE(v5 <= v7);
    EXPECT_TRUE(v5 <= v8);

    EXPECT_FALSE(v6 <= v1);
    EXPECT_FALSE(v6 <= v2);
    EXPECT_TRUE(v6 <= v3);
    EXPECT_TRUE(v6 <= v4);
    EXPECT_TRUE(v6 <= v5);
    EXPECT_TRUE(v6 <= v6);
    EXPECT_TRUE(v6 <= v7);
    EXPECT_TRUE(v6 <= v8);

    EXPECT_FALSE(v7 <= v1);
    EXPECT_FALSE(v7 <= v2);
    EXPECT_FALSE(v7 <= v3);
    EXPECT_FALSE(v7 <= v4);
    EXPECT_FALSE(v7 <= v5);
    EXPECT_FALSE(v7 <= v6);
    EXPECT_TRUE(v7 <= v7);
    EXPECT_TRUE(v7 <= v8);

    EXPECT_FALSE(v8 <= v1);
    EXPECT_FALSE(v8 <= v2);
    EXPECT_FALSE(v8 <= v3);
    EXPECT_FALSE(v8 <= v4);
    EXPECT_FALSE(v8 <= v5);
    EXPECT_FALSE(v8 <= v6);
    EXPECT_TRUE(v8 <= v7);
    EXPECT_TRUE(v8 <= v8);
}

TEST(VariantTest, GreaterThanOrEqualsOperatorWork) {
    deep::core::variant<int, long> v1(10);
    deep::core::variant<int, long> v2(10);
    deep::core::variant<int, long> v3(10L);
    deep::core::variant<int, long> v4(10L);
    deep::core::variant<int, long> v5(20);
    deep::core::variant<int, long> v6(20);
    deep::core::variant<int, long> v7(20L);
    deep::core::variant<int, long> v8(20L);

    EXPECT_TRUE(v1 >= v1);
    EXPECT_TRUE(v1 >= v2);
    EXPECT_FALSE(v1 >= v3);
    EXPECT_FALSE(v1 >= v4);
    EXPECT_FALSE(v1 >= v5);
    EXPECT_FALSE(v1 >= v6);
    EXPECT_FALSE(v1 >= v7);
    EXPECT_FALSE(v1 >= v8);

    EXPECT_TRUE(v2 >= v1);
    EXPECT_TRUE(v2 >= v2);
    EXPECT_FALSE(v2 >= v3);
    EXPECT_FALSE(v2 >= v4);
    EXPECT_FALSE(v2 >= v5);
    EXPECT_FALSE(v2 >= v6);
    EXPECT_FALSE(v2 >= v7);
    EXPECT_FALSE(v2 >= v8);

    EXPECT_TRUE(v3 >= v1);
    EXPECT_TRUE(v3 >= v2);
    EXPECT_TRUE(v3 >= v3);
    EXPECT_TRUE(v3 >= v4);
    EXPECT_TRUE(v3 >= v5);
    EXPECT_TRUE(v3 >= v6);
    EXPECT_FALSE(v3 >= v7);
    EXPECT_FALSE(v3 >= v8);

    EXPECT_TRUE(v4 >= v1);
    EXPECT_TRUE(v4 >= v2);
    EXPECT_TRUE(v4 >= v3);
    EXPECT_TRUE(v4 >= v4);
    EXPECT_TRUE(v4 >= v5);
    EXPECT_TRUE(v4 >= v6);
    EXPECT_FALSE(v4 >= v7);
    EXPECT_FALSE(v4 >= v8);

    EXPECT_TRUE(v5 >= v1);
    EXPECT_TRUE(v5 >= v2);
    EXPECT_FALSE(v5 >= v3);
    EXPECT_FALSE(v5 >= v4);
    EXPECT_TRUE(v5 >= v5);
    EXPECT_TRUE(v5 >= v6);
    EXPECT_FALSE(v5 >= v7);
    EXPECT_FALSE(v5 >= v8);

    EXPECT_TRUE(v6 >= v1);
    EXPECT_TRUE(v6 >= v2);
    EXPECT_FALSE(v6 >= v3);
    EXPECT_FALSE(v6 >= v4);
    EXPECT_TRUE(v6 >= v5);
    EXPECT_TRUE(v6 >= v6);
    EXPECT_FALSE(v6 >= v7);
    EXPECT_FALSE(v6 >= v8);

    EXPECT_TRUE(v7 >= v1);
    EXPECT_TRUE(v7 >= v2);
    EXPECT_TRUE(v7 >= v3);
    EXPECT_TRUE(v7 >= v4);
    EXPECT_TRUE(v7 >= v5);
    EXPECT_TRUE(v7 >= v6);
    EXPECT_TRUE(v7 >= v7);
    EXPECT_TRUE(v7 >= v8);

    EXPECT_TRUE(v8 >= v1);
    EXPECT_TRUE(v8 >= v2);
    EXPECT_TRUE(v8 >= v3);
    EXPECT_TRUE(v8 >= v4);
    EXPECT_TRUE(v8 >= v5);
    EXPECT_TRUE(v8 >= v6);
    EXPECT_TRUE(v8 >= v7);
    EXPECT_TRUE(v8 >= v8);
}
