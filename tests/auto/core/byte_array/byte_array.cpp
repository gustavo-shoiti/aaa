#include "deep/core/byte_array.hpp"

#include "gtest/gtest.h"

TEST(ByteArrayTest, Constructor) {
    deep::core::byte_array ba = "byte array test";

    std::string str(ba.data(), ba.data() + ba.size());

    EXPECT_EQ(str, "byte array test");
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
