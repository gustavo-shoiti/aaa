#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

TEST(VariantTest, GetHasCorrectReturnType)
{
    deep::core::variant<int, const long> v;
    const deep::core::variant<int, const long> cv;

    // index
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<0>(v)), int &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<1>(v)), const long &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<0>(std::move(v))), int &&>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<1>(std::move(v))), const long &&>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<0>(cv)), const int &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<1>(cv)), const long &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<0>(std::move(cv))), const int &&>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<1>(std::move(cv))), const long &&>::value));

    // type
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<int>(v)), int &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<const long>(v)), const long &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<int>(std::move(v))), int &&>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<const long>(std::move(v))), const long &&>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<int>(cv)), const int &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<const long>(cv)), const long &>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<int>(std::move(cv))), const int &&>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::get<const long>(std::move(cv))), const long &&>::value));
}

TEST(VariantTest, GetReturnsTheCorrectAlternativeValue)
{
    {
        deep::core::variant<int, long> v1(10);
        deep::core::variant<int, long> v2(20L);
        const deep::core::variant<int, long> cv1(30);
        const deep::core::variant<int, long> cv2(40L);

        // index
        EXPECT_EQ(10, deep::core::get<0>(v1));
        EXPECT_EQ(20, deep::core::get<1>(v2));
        EXPECT_EQ(30, deep::core::get<0>(cv1));
        EXPECT_EQ(40, deep::core::get<1>(cv2));
        EXPECT_EQ(10, deep::core::get<0>(std::move(v1)));
        EXPECT_EQ(20, deep::core::get<1>(std::move(v2)));
        EXPECT_EQ(30, deep::core::get<0>(std::move(cv1)));
        EXPECT_EQ(40, deep::core::get<1>(std::move(cv2)));
    }

    {
        deep::core::variant<int, long> v1(10);
        deep::core::variant<int, long> v2(20L);
        const deep::core::variant<int, long> cv1(30);
        const deep::core::variant<int, long> cv2(40L);

        // type
        EXPECT_EQ(10, deep::core::get<int>(v1));
        EXPECT_EQ(20, deep::core::get<long>(v2));
        EXPECT_EQ(30, deep::core::get<int>(cv1));
        EXPECT_EQ(40, deep::core::get<long>(cv2));
        EXPECT_EQ(10, deep::core::get<int>(std::move(v1)));
        EXPECT_EQ(20, deep::core::get<long>(std::move(v2)));
        EXPECT_EQ(30, deep::core::get<int>(std::move(cv1)));
        EXPECT_EQ(40, deep::core::get<long>(std::move(cv2)));
    }
}
