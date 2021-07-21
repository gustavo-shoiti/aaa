#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

TEST(VariantTest, GetIfHasCorrectExceptionSpecification) {
    using VPtr = deep::core::variant<int, const long> *;
    using CVPtr = const deep::core::variant<int, const long> *;

    // index
    EXPECT_TRUE(noexcept(deep::core::get_if<0>(std::declval<VPtr>())));
    EXPECT_TRUE(noexcept(deep::core::get_if<1>(std::declval<VPtr>())));
    EXPECT_TRUE(noexcept(deep::core::get_if<0>(std::declval<CVPtr>())));
    EXPECT_TRUE(noexcept(deep::core::get_if<1>(std::declval<CVPtr>())));

    // type
    EXPECT_TRUE(noexcept(deep::core::get_if<int>(std::declval<VPtr>())));
    EXPECT_TRUE(noexcept(deep::core::get_if<const long>(std::declval<VPtr>())));
    EXPECT_TRUE(noexcept(deep::core::get_if<int>(std::declval<CVPtr>())));
    EXPECT_TRUE(noexcept(deep::core::get_if<const long>(std::declval<CVPtr>())));
}

TEST(VariantTest, GetIfHasTheCorrectReturnType) {
    deep::core::variant<int, const long> *p;
    const deep::core::variant<int, const long> *cp;

    // index
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<0>(p)), int *>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<1>(p)), const long *>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<0>(cp)), const int *>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<1>(cp)), const long *>::value));

    // type
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<int>(p)), int *>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<const long>(p)), const long *>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<int>(cp)), const int *>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get_if<const long>(cp)), const long *>::value));
}

TEST(VariantTest, GetIfReturnsNullptrWhenTheArgumentIsNullptr) {
    deep::core::variant<int> *p = nullptr;
    const deep::core::variant<int> *cp = nullptr;

    // index
    EXPECT_EQ(nullptr, deep::core::get_if<0>(p));
    EXPECT_EQ(nullptr, deep::core::get_if<0>(cp));

    // type
    EXPECT_EQ(nullptr, deep::core::get_if<int>(p));
    EXPECT_EQ(nullptr, deep::core::get_if<int>(cp));
}

TEST(VariantTest, GetIfReturnsTheCorrectAlternativeValue) {
    deep::core::variant<int, long> v1(10);
    deep::core::variant<int, long> v2(20L);
    const deep::core::variant<int, long> cv1(30);
    const deep::core::variant<int, long> cv2(40L);

    // index
    ASSERT_NE(nullptr, deep::core::get_if<0>(&v1));
    EXPECT_EQ(10, *deep::core::get_if<0>(&v1));
    EXPECT_EQ(nullptr, deep::core::get_if<1>(&v1));

    EXPECT_EQ(nullptr, deep::core::get_if<0>(&v2));
    ASSERT_NE(nullptr, deep::core::get_if<1>(&v2));
    EXPECT_EQ(20, *deep::core::get_if<1>(&v2));

    ASSERT_NE(nullptr, deep::core::get_if<0>(&cv1));
    EXPECT_EQ(30, *deep::core::get_if<0>(&cv1));
    EXPECT_EQ(nullptr, deep::core::get_if<1>(&cv1));

    EXPECT_EQ(nullptr, deep::core::get_if<0>(&cv2));
    ASSERT_NE(nullptr, deep::core::get_if<1>(&cv2));
    EXPECT_EQ(40, *deep::core::get_if<1>(&cv2));

    // type
    ASSERT_NE(nullptr, deep::core::get_if<int>(&v1));
    EXPECT_EQ(10, *deep::core::get_if<int>(&v1));
    EXPECT_EQ(nullptr, deep::core::get_if<long>(&v1));

    EXPECT_EQ(nullptr, deep::core::get_if<int>(&v2));
    ASSERT_NE(nullptr, deep::core::get_if<long>(&v2));
    EXPECT_EQ(20, *deep::core::get_if<long>(&v2));

    ASSERT_NE(nullptr, deep::core::get_if<int>(&cv1));
    EXPECT_EQ(30, *deep::core::get_if<int>(&cv1));
    EXPECT_EQ(nullptr, deep::core::get_if<long>(&cv1));

    EXPECT_EQ(nullptr, deep::core::get_if<int>(&cv2));
    ASSERT_NE(nullptr, deep::core::get_if<long>(&cv2));
    EXPECT_EQ(40, *deep::core::get_if<long>(&cv2));
}
