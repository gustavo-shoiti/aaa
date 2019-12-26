#include "deep/json/string.hpp"

#include "deep/core/string_view.hpp"

#include "gtest/gtest.h"

#include <string>

namespace json_test {

struct my_string {
    constexpr const char *c_str() const noexcept {
        return ":D";
    }

    constexpr std::size_t length() const noexcept {
        return 2;
    }

    friend inline auto make_json_string_adapter(const json_test::my_string &s) noexcept {
        struct {
            json_test::my_string s_;

            const char *get_data() const noexcept {
                return this->s_.c_str();
            }

            std::size_t get_length() const noexcept {
                return this->s_.length();
            }
        } a;

        a.s_ = s;

        return a;
    }
};

}

TEST(JsonTest, DefaultConstructedStringIsEmpty)
{
    deep::json::string s;

    EXPECT_EQ('\0', s.get_data()[0]);
    EXPECT_EQ(0, s.get_length());
    EXPECT_TRUE(s.is_empty());
}

TEST(JsonTest, StringCanBeConstructedFromStringLiteral)
{
    deep::json::string s1("ABCDeF");

    EXPECT_STREQ("ABCDeF", s1.get_data());
    EXPECT_EQ(6, s1.get_length());
}

template <bool> struct A;

TEST(JsonTest, StringCanBeConstructedFromStdString)
{
    std::string ss = "__42";
    deep::json::string s1(ss);

    EXPECT_STREQ(ss.data(), s1.get_data());
    EXPECT_EQ(ss.length(), s1.get_length());
}

TEST(JsonTest, StringComparsionWorks)
{
    deep::json::string s1("AAAAA");
    const char *s2 = "BBBBB";
    deep::core::string_view s3 = "AA";
    std::string s4 = "asd1asd123sad";

    EXPECT_TRUE(s1 == s1);
    EXPECT_FALSE(s1 == s2);
    EXPECT_FALSE(s1 == s3);
    EXPECT_FALSE(s1 == s4);
    EXPECT_FALSE(s2 == s1);
    EXPECT_FALSE(s3 == s1);
    EXPECT_FALSE(s4 == s1);

    EXPECT_FALSE(s1 != s1);
    EXPECT_TRUE(s1 != s2);
    EXPECT_TRUE(s1 != s3);
    EXPECT_TRUE(s1 != s4);
    EXPECT_TRUE(s2 != s1);
    EXPECT_TRUE(s3 != s1);
    EXPECT_TRUE(s4 != s1);

    EXPECT_FALSE(s1 < s1);
    EXPECT_TRUE(s1 < s2);
    EXPECT_FALSE(s1 < s3);
    EXPECT_TRUE(s1 < s4);
    EXPECT_FALSE(s2 < s1);
    EXPECT_TRUE(s3 < s1);
    EXPECT_FALSE(s4 < s1);

    EXPECT_TRUE(s1 <= s1);
    EXPECT_TRUE(s1 <= s2);
    EXPECT_FALSE(s1 <= s3);
    EXPECT_TRUE(s1 <= s4);
    EXPECT_FALSE(s2 <= s1);
    EXPECT_TRUE(s3 <= s1);
    EXPECT_FALSE(s4 <= s1);

    EXPECT_FALSE(s1 > s1);
    EXPECT_FALSE(s1 > s2);
    EXPECT_TRUE(s1 > s3);
    EXPECT_FALSE(s1 > s4);
    EXPECT_TRUE(s2 > s1);
    EXPECT_FALSE(s3 > s1);
    EXPECT_TRUE(s4 > s1);

    EXPECT_TRUE(s1 >= s1);
    EXPECT_FALSE(s1 >= s2);
    EXPECT_TRUE(s1 >= s3);
    EXPECT_FALSE(s1 >= s4);
    EXPECT_TRUE(s2 >= s1);
    EXPECT_FALSE(s3 >= s1);
    EXPECT_TRUE(s4 >= s1);
}

TEST(JsonTest, StringAcceptCustomAdapters)
{
    json_test::my_string my_str;
    deep::json::string j_str1(my_str);
    deep::json::string j_str2;

    j_str2 = my_str;

    EXPECT_STREQ(j_str1.get_data(), my_str.c_str());
    EXPECT_STREQ(j_str2.get_data(), my_str.c_str());
}
