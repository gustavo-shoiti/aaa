#include "deep/core/text_formatter.hpp"

#include "gtest/gtest.h"

TEST(TextFormatterTest, FormatNumbersCorrectly)
{
    EXPECT_EQ("150", deep::core::format("{0}", 150));
    EXPECT_EQ("-2", deep::core::format("{0}", -2));

    EXPECT_EQ("ABCD", deep::core::format("{0: 16}", 0xABCD));
    EXPECT_EQ("00001", deep::core::format("{0: 10|5|10}", 1));
}

TEST(TextFormatterTest, AllowEmptyArgumentsForNumbers)
{
    EXPECT_EQ("0001234", deep::core::format("{0: |7}", 1234));
    EXPECT_EQ("335", deep::core::format("{0: ||10}", 335));
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
