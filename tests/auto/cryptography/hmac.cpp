#include "deep/cryptography/hmac.hpp"
#include "deep/core/binary_encoding.hpp"

#include "gtest/gtest.h"

namespace {

void generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm algorithm,
                              const char * private_key,
                              const char * str_to_encrypt,
                              const char * expect_value)
{
    deep::core::result::stack rs;

    auto cs = deep::cryptography::hmac::from_algorithm(algorithm, private_key, rs);
    ASSERT_FALSE(rs.has_failed());

    cs.update(std::string(str_to_encrypt), rs);
    EXPECT_FALSE(rs.has_failed());

    deep::core::byte_array result = cs.finish(rs);
    EXPECT_FALSE(rs.has_failed());

    deep::core::binary_encoder be(deep::core::binary_encoding::hex);
    be.add_data(result);

    EXPECT_EQ(expect_value, be.finish());
}

}

TEST(HMAC, withSHA1)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "private-key-here",
                             "Leonardo Dalberto",
                             "c9e70beb06b400ff9c57a4b0c4cf3082cc0ed793");

}

TEST(HMAC, WithSHA224)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "private-key-here",
                             "Leonardo Dalberto",
                             "9fa7622fd58c37b0ad07c95e38f966c51e930cae079c79cb2033366b");

}

TEST(HMAC, WithSHA256)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "private-key-here",
                             "Leonardo Dalberto",
                             "cd7f24abab50bb45a2e2f6c88585f97cd199bb23ac21f6a443127a43d4916384");
}

TEST(HMAC, WithSHA384)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "private-key-here",
                             "Leonardo Dalberto",
                             "5baf435b9e5a7f3e1e6fb5a7aa15635079d855f7ee182f21172429ba72c56590fcaa9a3e9b5da1b73c996e739aeb1a28");

}

TEST(HMAC, WithSHA512)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "private-key-here",
                             "Leonardo Dalberto",
                             "4bf7b334023d5c4d00788f324d66b1eff8ad639ae4cf68b2a531057db78c70958acc5cbdca102c98816f5d991ef5a114acc85c2d18d47c5ee89aff6773f1990c");
}

TEST(HMAC, EmptyKey)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "",
                             "Leonardo Dalberto",
                             "0166d93cef2fd00ebfa16edc30c192823c49c1d2");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "",
                             "Leonardo Dalberto",
                             "506d58a45f03dbfb6144f043c89c057edfa9e636fbf11cf10fd0fdc5");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "",
                             "Leonardo Dalberto",
                             "ee96f9495dd7f50c18b0d2cc14cf7b07f5712a1aabe2f6176db349f2ea6cef25");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "",
                             "Leonardo Dalberto",
                             "3988a773e699c06c0e245e9b1d4a36e3494de3511500cf0c005a2ce95f9688350d05ecbbd7214812cd5fb8f1c72a14d5");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "",
                             "Leonardo Dalberto",
                             "fc5ce992c45cf1d581fb1f85025556323d1a9d49150a19114e15116c2241daea2bd90d5413efb649dca7319c45d03e00bdd10fbdeeda6b8fb402831b4ffa24d6");
}

TEST(HMAC, EmptyString)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "private-key-here",
                             "",
                             "b5af445386b0af73fd6062e5bb0a53a939a1344e");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "private-key-here",
                             "",
                             "5c8e1529c4d0b08dec5add200f745a856ac7c556ef3201112c639df1");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "private-key-here",
                             "",
                             "144217d23b63d23fe6c18eedd5c8844e40cc21c9c605d8b07b2eb0f3515ba537");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "private-key-here",
                             "",
                             "15bf024c24eeac17e439eb16b6587b6747f83ce4cef492822a7591dd6390864388281c82b62b905ceaae95e77ada7a89");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "private-key-here",
                             "",
                             "6469839de8f33995fba28fa6497889793b205aa518446162565d9cd94872fabd39b875dea30983a3d0280732e7a2fc5ee11c5ddf73c59bfb88a7d3bfb3e80423");
}

TEST(HMAC, KeySizeEqualToHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "this-str-has-160bits",
                             "Leonardo Dalberto",
                             "b93fcbe7d72a2f169dd03daa794b9564b1e58dfc");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "this-string-has-224-bits-wow",
                             "Leonardo Dalberto",
                             "f7e9d20678c2a60f61eeec6c5608f539ab7f63bd8e2ea0fbeef0b561");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "this-string-has-256-bits-awesome",
                             "Leonardo Dalberto",
                             "a6dabfd55c7f8dc6bcb96d94a26506cdd790371475789e87ebd5e41e87262263");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "this-string-has-384-bits-incredible-green-banana",
                             "Leonardo Dalberto",
                             "5be2c359363ed478febb9f3a06f6af720b4a1ecb2c8ae9fc5cdd3da02955bb450ed0a8466e07a77a5bada692ab8ad911");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "this-string-has-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "Leonardo Dalberto",
                             "a9dd8d96aacc93ecda7f15c86627b12ee13c61d4734655f399931667b499f42a1a518e96b606f80d524dcb73b28498f5f1d7acc247e93351c56c0ebdcebe6a18");
}

TEST(HMAC, StringSizeEqualToHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "private-key-here",
                             "this-str-has-160bits",
                             "c12804f2a49476c0c2054b35b205b512bc44f76f");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "private-key-here",
                             "this-string-has-224-bits-wow",
                             "4e058803876e5b694e8b4453eb4194880cf23183f47107826383f558");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "private-key-here",
                             "this-string-has-256-bits-awesome",
                             "938661f16048fcb6e9cd3249c17189ccc364d7c4e06f21b041316e788722d524");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "private-key-here",
                             "this-string-has-384-bits-incredible-green-banana",
                             "6d4b0b49b936b7d3194f6146f0f1a39f86f088e4306d79ee07dd969d0ca1df55e24ae5bed02fc8bd26289790e218adff");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "private-key-here",
                             "this-string-has-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "ae137f0529f70e0bd2e2555ee66cf0f924f671514d25c8c3e15ea5d067bb0601e71c946f6706ee36a71dd9fb5a9d19dfb312da75a5c58cf5c2e3df5aead0a9cb");
}

TEST(HMAC, HashAndStringSizesEqualToHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "this-str-has-160bits",
                             "this-str-has-160bits",
                             "153e8843246f1b96ea20985dfad9872f9b5fc120");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "this-string-has-224-bits-wow",
                             "this-string-has-224-bits-wow",
                             "42682009dbd8415c01917b74459594c0f936b398893a6f9d81d60375");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "this-string-has-256-bits-awesome",
                             "this-string-has-256-bits-awesome",
                             "1eb1466aac0c1f4596a95c8f4c3d640ca8eb844c00e23b9890b035517337503a");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "this-string-has-384-bits-incredible-green-banana",
                             "this-string-has-384-bits-incredible-green-banana",
                             "47a12c8fc5dd1136680d1f1474c427ce015cca6297e7f8e7479fe79130fcbd3ea9988d2ec3f02f2b491d4bc1469088aa");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "this-string-has-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "this-string-has-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "323ad27f71bf4193af756dab94e67400a2daa9615e2c49dd9f315e82c38f4ce0f602351b1d07872bc357da71b649914a6c302612d57e57b94db7a0fd4380aea5");
}

TEST(HMAC, KeySizeHigherThanHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "this-str-has-more-than-160bits",
                             "Leonardo Dalberto",
                             "767db8331126a85c8a878912ae33e80013ea6708");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "this-string-has-more-than-224-bits-wow",
                             "Leonardo Dalberto",
                             "b644caaf753a0c4727acaa1dfe829219b4c7e10af1905b1e5b9f327b");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "this-string-has-more-than-256-bits-awesome",
                             "Leonardo Dalberto",
                             "046484e4ae3c0ce864c17bdd97a1bbdae0a275939fd2e95fbff94c4af1caa9ed");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "this-string-has-more-than-384-bits-incredible-green-banana",
                             "Leonardo Dalberto",
                             "f1b0557900f0bf19c8e021fa89d39dc91f2b208ddfe950cf81878fd6f8d1fcf6d713143522b03a84c38d3eaa9205f1c9");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "this-string-has-more-than-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "Leonardo Dalberto",
                             "c2c6b1f1a116e03730623592e0b9e46ef79aa05329ee1e060cb79cf134541f78b1533479462d054b074cb477780578045466cdfdf626cb7ad68434d1da89a714");
}

TEST(HMAC, StringSizeHigherThanHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "private-key-here",
                             "this-str-has-more-than-160bits",
                             "b2f306400547a3d0bde89b8225a27e11a522c4a7");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "private-key-here",
                             "this-string-has-more-than-224-bits-wow",
                             "85556cea7ddc485976ebd7173b80c044fd299ee1ea377b53d65c54cc");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "private-key-here",
                             "this-string-has-more-than-256-bits-awesome",
                             "fd138a9e455e699017a0cb2f5e5cc0113bffd618ab99dd1d634bb2d4604a5712");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "private-key-here",
                             "this-string-has-more-than-384-bits-incredible-green-banana",
                             "fb4bd8bd04d2dde563b476e24a8bba15d26e3e42359fbe76fc579cf1d5b88eebf31d0cf9582895e4626da7c575be1a63");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "private-key-here",
                             "this-string-has-more-than-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "015102ef21c4524f2d678329928022f017a6ddd9fba4c29101cba2863d87ac4fd02a3caf836061eb6e83532fd7705a20cb5b99629fc90d25a14ae2d759992f32");
}

TEST(HMAC, HashAndStringSizesHigherThanHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "this-str-has-more-than-160bits",
                             "this-str-has-more-than-160bits",
                             "e5a4a55f4b7b79cd8aee1c9c11eff0bb234cc644");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "this-string-has-more-than-224-bits-wow",
                             "this-string-has-more-than-224-bits-wow",
                             "b30b798094acfbafe5e8327273282ce72396d5552c82951523618635");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "this-string-has-more-than-256-bits-awesome",
                             "this-string-has-more-than-256-bits-awesome",
                             "40bd37532da1aa01225a58f110cc5e304360648c18b97066c3b9cc975fe1fddc");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "this-string-has-more-than-384-bits-incredible-green-banana",
                             "this-string-has-more-than-384-bits-incredible-green-banana",
                             "69ec3f1943ef70f2e09612b4a1fcac577c3b9acc09ac42de75c188998e400e7842ec7ae70952cc90cd0de11f4d850109");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "this-string-has-more-than-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "this-string-has-more-than-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "1acc644058594a6ca7543d411071c94f5462e4ea2f762383d2f12d6b45582e7371d6af55d14eac690c9d6bde36d19e0a65d369713743decfdfed4fe590181ae6");
}

TEST(HMAC, KeySizeEqualToStringSizeHigherThanHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "this-str-has-160bits",
                             "this-str-has-more-than-160bits",
                             "12ed9a94fe02fed6b524847683b21b26cd2a8769");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "this-string-has-224-bits-wow",
                             "this-string-has-more-than-224-bits-wow",
                             "cc40e84ac8a41b6863a1ddb3ab069e99fce64b0304e8bdb346f534ed");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "this-string-has-256-bits-awesome",
                             "this-string-has-more-than-256-bits-awesome",
                             "af7a8da28f817be671d85905c2ac0ece8a6b890d0acb5bcd868184298b5268a0");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "this-string-has-384-bits-incredible-green-banana",
                             "this-string-has-more-than-384-bits-incredible-green-banana",
                             "a41ef4f764c69a59e1ab15763e7040110b8061bd7eb0d823b0a44a35ec5787d75b73f0a96ef58a4c94889a93dfe6763f");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "this-string-has-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "this-string-has-more-than-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "8eecd5f51d51084f881c2020eb12771e8ef6488aaeaf0260c65a06639078a26060db769c86411acc512723a5627dd11a7736cd883e495df3f70d3a2ef3cd5758");
}

TEST(HMAC, KeySizeHigherThanStringSizeHigherEqualToHashSize)
{
    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha1,
                             "this-str-has-more-than-160bits",
                             "this-str-has-160bits",
                             "b382838f78e0fb8d433934fee6faa24f116fd85a");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha224,
                             "this-string-has-more-than-224-bits-wow",
                             "this-string-has-224-bits-wow",
                             "1d300dc5cc8e5dd1fe88e29ec8e1f5e3d4b141e14f5d19c8fe1b603a");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha256,
                             "this-string-has-more-than-256-bits-awesome",
                             "this-string-has-256-bits-awesome",
                             "719fc6efac06b9ebc800b8e57dbc8dbaf77e72f342566b9c851da17e056347ba");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha384,
                             "this-string-has-more-than-384-bits-incredible-green-banana",
                             "this-string-has-384-bits-incredible-green-banana",
                             "6bcf60069cd92dc1d336a3a8fee7e19d9c1256e98e182455032b945914ac6082786faffcba5006f16ec6fc6144f152e6");

    generic_test_hmac_digest(deep::cryptography::cryptographic_hash::algorithm::sha512,
                             "this-string-has-more-than-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "this-string-has-512-bits-perry-the-platypus-vs-dr.-doofenshmirtz",
                             "07d0051921a568dff01da20dfec9a70c1a2a63cd630d5268af2e7288394e9728ade0fb4542b7133544eb0a3e307b193fe14ed2f3a3af21b8cfeab0ed4efed04a");
}

/*
 * Os testes utilizando keys e strings com tamanho menor
 * que o tamanho das hashes de cada algoritmo já foram
 * consequentemente feitos com a key "private-key-here"
 * e com a string "Leonardo Dalberto"
 * */
