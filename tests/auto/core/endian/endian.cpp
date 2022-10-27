#include "deep/core/endian.hpp"
#include "deep/core/byte_array.hpp"

#include "gtest/gtest.h"

#include <algorithm>

TEST(EndianTest, FromEndian)
{
    deep::core::byte_array v8{0x54}; //BE = 84, LE = 84
    deep::core::byte_array v16{0x22, 0x14}; //BE = 8724, LE = 5154
    deep::core::byte_array v32{0x74, 0x12, 0x61, 0x66}; //BE = 1947361638, LE = 1717637748
    deep::core::byte_array v64{0x11, 0xD4, 0xEA, 0x06, 0xBB, 0x0F, 0x00, 0x21}; //BE = 1284909108336459809, LE = 17365897459089986577

    EXPECT_EQ(deep::core::endian::from_big_endian<std::uint8_t>(v8.data()), 84);
    EXPECT_EQ(deep::core::endian::from_little_endian<std::uint8_t>(v8.data()), 84);

    EXPECT_EQ(deep::core::endian::from_big_endian<std::uint16_t>(v16.data()), 8724);
    EXPECT_EQ(deep::core::endian::from_little_endian<std::uint16_t>(v16.data()), 5154);

    EXPECT_EQ(deep::core::endian::from_big_endian<std::uint32_t>(v32.data()), 1947361638);
    EXPECT_EQ(deep::core::endian::from_little_endian<std::uint32_t>(v32.data()), 1717637748);

    EXPECT_EQ(deep::core::endian::from_big_endian<std::uint64_t>(v64.data()), 1284909108336459809);
    EXPECT_EQ(deep::core::endian::from_little_endian<std::uint64_t>(v64.data()), 2377917899200975889);
}

TEST(EndianTest, ToEndian)
{
    deep::core::byte_array big_endian8(1);
    deep::core::byte_array little_endian8(1);
    deep::core::byte_array expected_endian8{0x07};

    deep::core::endian::to_big_endian<std::uint8_t>(big_endian8.data(), 7);
    deep::core::endian::to_little_endian<std::uint8_t>(little_endian8.data(), 7);
    EXPECT_TRUE(std::equal(big_endian8.begin(), big_endian8.end(), expected_endian8.begin(), expected_endian8.end()));
    EXPECT_TRUE(std::equal(little_endian8.begin(), little_endian8.end(), expected_endian8.begin(), expected_endian8.end()));

    /*=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=*/

    deep::core::byte_array big_endian16(2);
    deep::core::byte_array little_endian16(2);
    deep::core::byte_array expected_endian16{0x12, 0x07};

    deep::core::endian::to_big_endian<std::uint16_t>(big_endian16.data(), 4615);
    deep::core::endian::to_little_endian<std::uint16_t>(little_endian16.data(), 4615);
    EXPECT_TRUE(std::equal(big_endian16.begin(), big_endian16.end(), expected_endian16.begin(), expected_endian16.end()));
    EXPECT_TRUE(std::equal(little_endian16.begin(), little_endian16.end(), expected_endian16.rbegin(), expected_endian16.rend()));

    /*=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=*/

    deep::core::byte_array big_endian32(4);
    deep::core::byte_array little_endian32(4);
    deep::core::byte_array expected_endian32{0x12, 0x67, 0x12, 0x07};

    deep::core::endian::to_big_endian<std::uint32_t>(big_endian32.data(), 308744711);
    deep::core::endian::to_little_endian<std::uint32_t>(little_endian32.data(), 308744711);
    EXPECT_TRUE(std::equal(big_endian32.begin(), big_endian32.end(), expected_endian32.begin(), expected_endian32.end()));
    EXPECT_TRUE(std::equal(little_endian32.begin(), little_endian32.end(), expected_endian32.rbegin(), expected_endian32.rend()));

    /*=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=*/

    deep::core::byte_array big_endian64(8);
    deep::core::byte_array little_endian64(8);
    deep::core::byte_array expected_endian64{0x12, 0xE2, 0xAE, 0xCC, 0x12, 0x67, 0x12, 0x07};

    deep::core::endian::to_big_endian<std::uint64_t>(big_endian64.data(), 1360842228924617223);
    deep::core::endian::to_little_endian<std::uint64_t>(little_endian64.data(), 1360842228924617223);
    EXPECT_TRUE(std::equal(big_endian64.begin(), big_endian64.end(), expected_endian64.begin(), expected_endian64.end()));
    EXPECT_TRUE(std::equal(little_endian64.begin(), little_endian64.end(), expected_endian64.rbegin(), expected_endian64.rend()));
}
