#include "deep/core/type_traits.hpp"

#include "gtest/gtest.h"

#include <string>
#include <utility>

namespace swappable_test {

struct S1 {};

}

TEST(IsSwappableTest, DetectStdSwapCorrectly)
{
    EXPECT_TRUE(deep::core::is_swappable<int>::value);
    EXPECT_TRUE(deep::core::is_swappable<std::string>::value);
    EXPECT_TRUE(deep::core::is_swappable<swappable_test::S1>::value);
}
