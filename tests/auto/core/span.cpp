#include "deep/core/span.hpp"

#include "gtest/gtest.h"

#include <type_traits>

TEST(SpanTest, DefaultExtentIsDynamic)
{
    EXPECT_TRUE(deep::core::span<unsigned char>::extent == deep::core::dynamic_extent);
}

TEST(SpanTest, DefaultConstrutorIsNotEnabledForNonZeroStaticExtents)
{
    EXPECT_TRUE((std::is_default_constructible<deep::core::span<int, deep::core::dynamic_extent>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::span<int, 0>>::value));
    EXPECT_FALSE((std::is_default_constructible<deep::core::span<int, 7>>::value));
}

TEST(SpanTest, DefaultConstructorCreatesAnEmptySpan)
{
    deep::core::span<long, deep::core::dynamic_extent> s1;
    deep::core::span<long, 0> s2;

    EXPECT_EQ(s1.data(), nullptr);
    EXPECT_EQ(s1.size(), 0);
    EXPECT_EQ(s2.data(), nullptr);
    EXPECT_EQ(s2.size(), 0);
}

TEST(SpanTest, ArrayConstructorAllowsOnlyQualificationConversionsOfTheElementType)
{
    EXPECT_TRUE((std::is_constructible<deep::core::span<double, 5>, double(&)[5]>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, 5>, double(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 5>, const double(&)[5]>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, 5>, const double(&)[5]>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, double(&)[5]>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, double(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, const double(&)[5]>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, const double(&)[5]>::value));

    EXPECT_TRUE((std::is_constructible<deep::core::span<double, 1>, std::array<double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, 1>, std::array<double, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 1>, std::array<const double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, 1>, std::array<const double, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 1>, const std::array<double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, 1>, const std::array<double, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 1>, const std::array<const double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, 1>, const std::array<const double, 1> &>::value));

    EXPECT_TRUE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, std::array<double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, std::array<double, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, std::array<const double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, std::array<const double, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, const std::array<double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, const std::array<double, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, const std::array<const double, 1> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, const std::array<const double, 1> &>::value));

    ASSERT_TRUE((std::is_convertible<float, double>::value));

    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 5>, float(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, 5>, float(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 5>, const float(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, 5>, const float(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, float(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, float(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, const float(&)[5]>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, const float(&)[5]>::value));

    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 1>, std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, 1>, std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 1>, std::array<const float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, 1>, std::array<const float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 1>, const std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, 1>, const std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, 1>, const std::array<const float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, 1>, const std::array<const float, 1> &>::value));

    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, std::array<const float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, std::array<const float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, const std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, const std::array<float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<double, deep::core::dynamic_extent>, const std::array<const float, 1> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const double, deep::core::dynamic_extent>, const std::array<const float, 1> &>::value));
}

TEST(SpanTest, ArrayConstructorSetsDataAndSizeCorrectly)
{
    unsigned char a1[] = {0xAA, 0xBB, 0xCC};
    std::array<unsigned char, 3> a2 = {0xDD, 0xEE, 0xFF};

    deep::core::span<unsigned char, deep::core::dynamic_extent> s1{a1};
    deep::core::span<unsigned char, deep::core::dynamic_extent> s2{a2};
    deep::core::span<unsigned char, 3> s3{a1};
    deep::core::span<unsigned char, 3> s4{a2};

    EXPECT_EQ(s1.data(), &a1[0]);
    EXPECT_EQ(s1.size(), std::extent<decltype(a1)>::value);
    EXPECT_EQ(s2.data(), a2.data());
    EXPECT_EQ(s2.size(), a2.size());

    EXPECT_EQ(s3.data(), &a1[0]);
    EXPECT_EQ(s3.size(), std::extent<decltype(a1)>::value);
    EXPECT_EQ(s4.data(), a2.data());
    EXPECT_EQ(s4.size(), a2.size());
}

TEST(SpanTest, CopyConstructorSetsDataAndSizeCorrectly)
{
    float a1[] = {.1, -5.3};

    deep::core::span<float, deep::core::dynamic_extent> s1(a1);
    deep::core::span<float, deep::core::dynamic_extent> s2(s1);
    deep::core::span<float, 2> s3(a1);
    deep::core::span<float, 2> s4(s3);
    deep::core::span<float, deep::core::dynamic_extent> s5;
    deep::core::span<float, deep::core::dynamic_extent> s6(s5);
    deep::core::span<float, 0> s7;
    deep::core::span<float, 0> s8(s7);

    EXPECT_EQ(s1.data(), s2.data());
    EXPECT_EQ(s1.size(), s2.size());
    EXPECT_EQ(s3.data(), s4.data());
    EXPECT_EQ(s3.size(), s4.size());
    EXPECT_EQ(s5.data(), s6.data());
    EXPECT_EQ(s5.size(), s6.size());
    EXPECT_EQ(s7.data(), s8.data());
    EXPECT_EQ(s7.size(), s8.size());
}

TEST(SpanTest, ConvertingCopyConstructorAllowsOnlyQualificationConversionsOfTheElementType)
{
    EXPECT_TRUE((std::is_constructible<deep::core::span<long, 2>, deep::core::span<long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, 2>, deep::core::span<long, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, 2>, deep::core::span<const long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, 2>, deep::core::span<const long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<long, 2>, const deep::core::span<long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, 2>, const deep::core::span<long, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, 2>, const deep::core::span<const long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, 2>, const deep::core::span<const long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, deep::core::span<long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, deep::core::span<long, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, deep::core::span<const long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, deep::core::span<const long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, const deep::core::span<long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, const deep::core::span<long, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, const deep::core::span<const long, 2> &>::value));
    EXPECT_TRUE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, const deep::core::span<const long, 2> &>::value));

    ASSERT_TRUE((std::is_convertible<int, long>::value));

    EXPECT_FALSE((std::is_constructible<deep::core::span<long, 2>, deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, 2>, deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, 2>, deep::core::span<const int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, 2>, deep::core::span<const int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, 2>, const deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, 2>, const deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, 2>, const deep::core::span<const int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, 2>, const deep::core::span<const int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, deep::core::span<const int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, deep::core::span<const int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, const deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, const deep::core::span<int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<long, deep::core::dynamic_extent>, const deep::core::span<const int, 2> &>::value));
    EXPECT_FALSE((std::is_constructible<deep::core::span<const long, deep::core::dynamic_extent>, const deep::core::span<const int, 2> &>::value));
}

TEST(SpanTest, ConvertingCopyConstructorSetsDataAndSizeCorrectly)
{
    int a_int[] = {1, 3, 5, 7, 9};

    deep::core::span<int, deep::core::dynamic_extent> s1(a_int);
    deep::core::span<int, 5> s2(s1);
    deep::core::span<int, deep::core::dynamic_extent> s3(s2);
    deep::core::span<short int, 0> s4;
    deep::core::span<short int, deep::core::dynamic_extent> s5(s4);
    deep::core::span<double, deep::core::dynamic_extent> s6;
    deep::core::span<double, 0> s7(s6);

    EXPECT_EQ(s1.data(), s2.data());
    EXPECT_EQ(s1.size(), s2.size());
    EXPECT_EQ(s2.data(), s3.data());
    EXPECT_EQ(s2.size(), s3.size());
    EXPECT_EQ(s4.data(), s5.data());
    EXPECT_EQ(s4.size(), s5.size());
    EXPECT_EQ(s6.data(), s7.data());
    EXPECT_EQ(s6.size(), s7.size());
}

TEST(SpanTest, CopyAssignmentSetsDataAndSizeCorrectly)
{
    char a_char[5] = "test";

    deep::core::span<char, 5> s1(a_char);
    deep::core::span<char, deep::core::dynamic_extent> s2;
    deep::core::span<const char, 5> s3("abcd");

    ASSERT_NE(s1.data(), s2.data());
    ASSERT_NE(s1.data(), s3.data());

    s2 = s1;
    s3 = s1;

    EXPECT_EQ(s1.data(), s2.data());
    EXPECT_EQ(s1.size(), s2.size());
    EXPECT_EQ(s1.data(), s3.data());
    EXPECT_EQ(s1.size(), s3.size());
}
