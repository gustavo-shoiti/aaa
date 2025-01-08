#include "deep/core/byte_array.hpp"

#include "gtest/gtest.h"

TEST(ByteArrayTest, Constructor) {
    deep::core::byte_array ba = "byte array test";

    std::string str(ba.data(), ba.data() + ba.size());

    EXPECT_EQ(str, "byte array test");
}

TEST(ByteArrayTest, StartsWith) {
    deep::core::byte_array ba = "byte array test";

    EXPECT_TRUE(ba.starts_with("byte"));
    EXPECT_FALSE(ba.starts_with("bytes"));

    EXPECT_TRUE(ba.starts_with("byte array test"));
    EXPECT_FALSE(ba.starts_with("byte array test byte array test"));
}

TEST(ByteArrayTest, EndsWith) {
    deep::core::byte_array ba = "byte array test";

    EXPECT_TRUE(ba.ends_with("test"));
    EXPECT_FALSE(ba.ends_with("ttest"));
    EXPECT_FALSE(ba.ends_with("tests"));

    EXPECT_TRUE(ba.ends_with("byte array test"));
    EXPECT_FALSE(ba.ends_with("byte array test byte array test"));
}
