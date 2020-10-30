#include "deep/core/type_traits.hpp"

#include "gtest/gtest.h"

TEST(IsNothrowConvertibleTest, ConversionFromVoidToVoidNeverThrows)
{
    EXPECT_TRUE((deep::core::is_nothrow_convertible<void, void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<void, const void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<void, volatile void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<void, const volatile void>::value));

    EXPECT_TRUE((deep::core::is_nothrow_convertible<const void, void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<const void, const void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<const void, volatile void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<const void, const volatile void>::value));

    EXPECT_TRUE((deep::core::is_nothrow_convertible<volatile void, void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<volatile void, const void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<volatile void, volatile void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<volatile void, const volatile void>::value));

    EXPECT_TRUE((deep::core::is_nothrow_convertible<const volatile void, void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<const volatile void, const void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<const volatile void, volatile void>::value));
    EXPECT_TRUE((deep::core::is_nothrow_convertible<const volatile void, const volatile void>::value));
}
