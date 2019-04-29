#include "deep/core/binary_encoding.hpp"
#include "deep/core/byte_array.hpp"

#include "gtest/gtest.h"

#include <cstring>

TEST(BinaryEncodingTest, Base64Encode)
{
    /* https://tools.ietf.org/html/rfc4648#section-10 */
    auto encode_cmp = [](const deep::core::byte_array &decoded, const char *encoded) {
        EXPECT_EQ(deep::core::binary_encoder::encode(deep::core::binary_encoding::base64, decoded), encoded);
    };

    encode_cmp("", "");
    encode_cmp("f", "Zg==");
    encode_cmp("fo", "Zm8=");
    encode_cmp("foo", "Zm9v");
    encode_cmp("foob", "Zm9vYg==");
    encode_cmp("fooba", "Zm9vYmE=");
    encode_cmp("foobar", "Zm9vYmFy");
}

TEST(BinaryEncodingTest, Base64Decode)
{
    /* https://tools.ietf.org/html/rfc4648#section-10 */
    auto decode_cmp = [](const deep::core::byte_array &decoded, const char *encoded) {
        deep::core::byte_array result = deep::core::binary_decoder::decode(deep::core::binary_encoding::base64, encoded);

        EXPECT_EQ(result.size(), decoded.size());
        EXPECT_TRUE(std::memcmp(result.data(), decoded.data(), std::min(result.size(), decoded.size())) == 0);
    };

    decode_cmp("", "");
    decode_cmp("f", "Zg==");
    decode_cmp("fo", "Zm8=");
    decode_cmp("foo", "Zm9v");
    decode_cmp("foob", "Zm9vYg==");
    decode_cmp("fooba", "Zm9vYmE=");
    decode_cmp("foobar", "Zm9vYmFy");
}
