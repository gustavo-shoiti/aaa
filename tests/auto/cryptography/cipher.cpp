#include "deep/cryptography/cipher.hpp"

#include "gtest/gtest.h"
#include "algorithm"

#include <chrono>

namespace {

void generic_test_cipher_encrypt(deep::cryptography::cipher::type cipher_type,
                                 const deep::core::byte_array &key,
                                 const deep::core::byte_array &initialization_vector,
                                 const deep::core::byte_array &data,
                                 const deep::core::byte_array &expected_result)
{
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    deep::core::result::stack rs;

    auto enc = deep::cryptography::cipher::create_encryptor(cipher_type, key, initialization_vector, rs);
    ASSERT_FALSE(rs.has_failed());

    enc.update(data, rs);
    ASSERT_FALSE(rs.has_failed());

    deep::core::byte_array result = enc.finish(rs);
    ASSERT_FALSE(rs.has_failed());

    EXPECT_TRUE(std::equal(expected_result.begin(), expected_result.end(), result.begin(), result.end()));

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Cipher Encrypt Elapsed time: " << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]" << std::endl;
}

void generic_test_cipher_decrypt(deep::cryptography::cipher::type cipher_type,
                                 const deep::core::byte_array &key,
                                 const deep::core::byte_array &initialization_vector,
                                 const deep::core::byte_array &data,
                                 const deep::core::byte_array &expected_result)
{
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    deep::core::result::stack rs;

    auto dec = deep::cryptography::cipher::create_decryptor(cipher_type, key, initialization_vector, rs);
    ASSERT_FALSE(rs.has_failed());

    dec.update(data, rs);
    ASSERT_FALSE(rs.has_failed());

    deep::core::byte_array result = dec.finish(rs);
    ASSERT_FALSE(rs.has_failed());

    EXPECT_TRUE(std::equal(expected_result.begin(), expected_result.end(), result.begin(), result.end()));

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Cipher Decrypt Elapsed time: " << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << "[us]" << std::endl;
}

}

TEST(CIPHER_ENCRYPT, withAES256CBC)
{
    generic_test_cipher_encrypt(deep::cryptography::cipher::type::aes_256_cbc,
                                "this-ciphers-key-needs-256-bitss", //HEX: 746869732D636970686572732D6B65792D6E656564732D3235362D6269747373
                                "1n1t14l1z4t10nv3", //HEX: 316E317431346C317A347431306E7633
                                "c9e70beb06b400ff9c57a4b0c4cf3082cc0ed793\n",
                                {0x15, 0x56, 0xB8, 0xEC, 0xB4, 0xD0, 0x76, 0x36, 0x55, 0xF9, 0x52, 0x37, 0x78, 0xD6, 0xEF, 0x95,
                                 0x74, 0x03, 0xED, 0x18, 0x2E, 0x6E, 0xAB, 0x19, 0x60, 0x35, 0xE6, 0x9F, 0x4D, 0x0D, 0x48, 0xF9,
                                 0xFC, 0xBA, 0x48, 0x8E, 0x56, 0x1B, 0x53, 0x63, 0x2B, 0xCF, 0xB2, 0xFE, 0xE2, 0xD0, 0x4B, 0x70});

    generic_test_cipher_encrypt(deep::cryptography::cipher::type::aes_256_cbc,
                                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, //HEX: 0000000000000000000000000000000000000000000000000000000000000000
                                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, //HEX: 00000000000000000000000000000000
                                "c9e70beb06b400ff9c57a4b0c4cf3082cc0ed793\n",
                                {0xF5, 0x0D, 0x31, 0xF1, 0xFE, 0xD0, 0x34, 0x54, 0x89, 0x85, 0xD7, 0xD8, 0xE1, 0x8F, 0x70, 0x15,
                                 0x9C, 0xAE, 0x4F, 0x37, 0x82, 0x1C, 0xB8, 0x64, 0x05, 0xF7, 0x10, 0xE2, 0xC4, 0xA8, 0x01, 0xE9,
                                 0x03, 0xE9, 0x0A, 0x89, 0x0E, 0x8A, 0xF1, 0x78, 0x7B, 0xF9, 0x66, 0xD1, 0x0F, 0x21, 0x1C, 0x61,});
}

TEST(CIPHER_DECRYPT, withAES256CBC)
{
    generic_test_cipher_decrypt(deep::cryptography::cipher::type::aes_256_cbc,
                                "this-ciphers-key-needs-256-bitss", //HEX: 746869732D636970686572732D6B65792D6E656564732D3235362D6269747373
                                "1n1t14l1z4t10nv3", //HEX: 316E317431346C317A347431306E7633
                                {0x15, 0x56, 0xB8, 0xEC, 0xB4, 0xD0, 0x76, 0x36, 0x55, 0xF9, 0x52, 0x37, 0x78, 0xD6, 0xEF, 0x95,
                                 0x74, 0x03, 0xED, 0x18, 0x2E, 0x6E, 0xAB, 0x19, 0x60, 0x35, 0xE6, 0x9F, 0x4D, 0x0D, 0x48, 0xF9,
                                 0xFC, 0xBA, 0x48, 0x8E, 0x56, 0x1B, 0x53, 0x63, 0x2B, 0xCF, 0xB2, 0xFE, 0xE2, 0xD0, 0x4B, 0x70},
                                "c9e70beb06b400ff9c57a4b0c4cf3082cc0ed793\n");

    generic_test_cipher_decrypt(deep::cryptography::cipher::type::aes_256_cbc,
                                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, //HEX: 0000000000000000000000000000000000000000000000000000000000000000
                                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, //HEX: 00000000000000000000000000000000
                                {0xF5, 0x0D, 0x31, 0xF1, 0xFE, 0xD0, 0x34, 0x54, 0x89, 0x85, 0xD7, 0xD8, 0xE1, 0x8F, 0x70, 0x15,
                                 0x9C, 0xAE, 0x4F, 0x37, 0x82, 0x1C, 0xB8, 0x64, 0x05, 0xF7, 0x10, 0xE2, 0xC4, 0xA8, 0x01, 0xE9,
                                 0x03, 0xE9, 0x0A, 0x89, 0x0E, 0x8A, 0xF1, 0x78, 0x7B, 0xF9, 0x66, 0xD1, 0x0F, 0x21, 0x1C, 0x61,},
                                "c9e70beb06b400ff9c57a4b0c4cf3082cc0ed793\n");
}
