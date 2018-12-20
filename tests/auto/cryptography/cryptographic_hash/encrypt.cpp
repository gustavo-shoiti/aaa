#include "gtest/gtest.h"

#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/launcher/initialization.hpp"
#include "deep/core/binary_encoding.hpp"

namespace {

class environment : public ::testing::Environment
{
    void SetUp() override
    {
        deep::core::result::status rs;
        deep::launcher::global_initialize(rs);
    }

    void TearDown() override
    {
    }
};

static void generic_test_sha_encrypt(deep::cryptography::cryptographic_hash::algorithm algorithm,
                                     const char * str_to_encrypt,
                                     const char * expect_value)
{

    deep::core::result::status rs;
    auto crypt_hash = deep::cryptography::cryptographic_hash::from_algorithm(algorithm, rs);

    EXPECT_FALSE(rs.has_failed());

    crypt_hash.update(std::string(str_to_encrypt));
    deep::core::byte_array ba = crypt_hash.finish(rs);
    EXPECT_FALSE(rs.has_failed());

    deep::core::binary_encoder b(deep::core::binary_encoding::hex);
    b.add_data(ba);

    EXPECT_EQ(expect_value, b.finish());
}

}

TEST(HashEncrypt, CompareWithOtherSHA1)
{
    generic_test_sha_encrypt(deep::cryptography::cryptographic_hash::algorithm::sha1, "Alisson Eric", "558a2cd042e7217a9ab5a91b694e1cb74e299021");
}

TEST(HashEncrypt, CompareWithOtherSHA224)
{
    generic_test_sha_encrypt(deep::cryptography::cryptographic_hash::algorithm::sha224, "Alisson Eric", "09e519ec18d9e3baf1811039c918759ef9fdffbda92993d4b4514e41");
}

TEST(HashEncrypt, CompareWithOtherSHA256)
{
    generic_test_sha_encrypt(deep::cryptography::cryptographic_hash::algorithm::sha256, "Alisson Eric", "857a5c1d519c036fecf18f2558e454347873bc4dfb19d1ccdb5009c86af58d3b");
}

TEST(HashEncrypt, CompareWithOtherSHA384)
{
    generic_test_sha_encrypt(deep::cryptography::cryptographic_hash::algorithm::sha384, "Alisson Eric", "3d346d880ae876fa79b5522f4d1ffab6247cf88d4146641630a0664aeb31a16fc2becd1fcaf80b7afe0f4af0319d1a19");
}

TEST(HashEncrypt, CompareWithOtherSHA512)
{
    generic_test_sha_encrypt(deep::cryptography::cryptographic_hash::algorithm::sha512, "Alisson Eric", "e675eafc645908a9bef7ff0cfde59a4c6938612a2b3134837e1245e2e670f69970eac86ffbf3c772be8cad4ed97f3eba2812442c699d80a345c0f876b45b5d54");
}

int main(int argc, char **argv)
{
    ::testing::AddGlobalTestEnvironment(new environment);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
