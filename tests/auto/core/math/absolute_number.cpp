#include "deep/core/math.hpp"

#include "gtest/gtest.h"

TEST(MathTest, AbsoluteNumberReturnsUnsignedForUnsignedTypes)
{
    unsigned int ui1 = 25;

    auto r_ui1 = deep::core::absolute_number(ui1);

    EXPECT_EQ(ui1, r_ui1);
    EXPECT_TRUE(std::is_unsigned<decltype(r_ui1)>::value);
}

TEST(MathTest, ReturnsIntegerForTypesSmallerThanInt)
{
    signed char sc1 = -41;
    signed short int si1 = -42;
    unsigned char uc1 = 43;
    unsigned short int usi1 = 44;

    auto r_sc1 = deep::core::absolute_number(sc1);
    auto r_si1 = deep::core::absolute_number(si1);
    auto r_uc1 = deep::core::absolute_number(uc1);
    auto r_usi1 = deep::core::absolute_number(usi1);

    EXPECT_EQ(41, r_sc1);
    EXPECT_EQ(42, r_si1);
    EXPECT_EQ(43, r_uc1);
    EXPECT_EQ(44, r_usi1);

    EXPECT_TRUE(std::is_integral<decltype(r_sc1)>::value);
    EXPECT_TRUE(std::is_integral<decltype(r_si1)>::value);
    EXPECT_TRUE(std::is_integral<decltype(r_uc1)>::value);
    EXPECT_TRUE(std::is_integral<decltype(r_usi1)>::value);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
