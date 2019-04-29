#include "deep/core/binary_encoding.hpp"
#include "deep/core/byte_array.hpp"

#include "gtest/gtest.h"

TEST(BinaryEncodingTest, HexEncode)
{
    auto encode_cmp = [](const deep::core::byte_array &decoded, const char *encoded) {
        EXPECT_EQ(deep::core::binary_encoder::encode(deep::core::binary_encoding::hex, decoded), encoded);
    };

    encode_cmp("", "");
    encode_cmp("f", "66");
    encode_cmp("fo", "666f");
    encode_cmp("foo", "666f6f");
    encode_cmp("foob", "666f6f62");
    encode_cmp("fooba", "666f6f6261");
    encode_cmp("foobar", "666f6f626172");
}

TEST(BinaryEncodingTest, HexDecode)
{
    auto decode_cmp = [](const deep::core::byte_array &decoded, const char *encoded) {
        deep::core::byte_array result = deep::core::binary_decoder::decode(deep::core::binary_encoding::hex, encoded);

        EXPECT_EQ(result.size(), decoded.size());

        for(std::size_t n = 0; n < std::min(result.size(), decoded.size()); ++n) {
            EXPECT_EQ(result[n], decoded[n]) << " Index: " << n;
        }
    };

    decode_cmp("", "");
    decode_cmp("f", "66");
    decode_cmp("fo", "666f");
    decode_cmp("foo", "666f6f");
    decode_cmp("foob", "666f6f62");
    decode_cmp("fooba", "666f6f6261");
    decode_cmp("foobar", "666f6f626172");
}
