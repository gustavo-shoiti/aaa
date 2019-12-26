#include "deep/json/array.hpp"
#include "deep/json/value.hpp"

#include "gtest/gtest.h"

TEST(JsonTest, ArrayDefaultConstructedIsEmpty)
{
    deep::json::array a;

    EXPECT_TRUE(a.is_empty());
    EXPECT_EQ(0, a.get_size());
}

TEST(JsonTest, ArrayCanBeConstructedFromACStyleArray)
{
    int numbers[]{1, 2, 3, 4, 5};

    deep::json::array a(numbers);

    EXPECT_EQ(sizeof(numbers) / sizeof(*numbers), a.get_size());

    for(std::size_t n = 0; n < a.get_size(); ++n) {
        EXPECT_EQ(deep::json::value_type::number, a[n].get_type());
        EXPECT_EQ(n + 1, a[n].to_number().get_integer());
    }
}

TEST(JsonTest, ArrayCanBeAssignedFromACStyleArray)
{
    deep::json::array a;
    int numbers[]{0, 2, 4, 6, 8, 10};

    a = numbers;

    EXPECT_EQ(sizeof(numbers) / sizeof(*numbers), a.get_size());

    for(std::size_t n = 0; n < a.get_size(); ++n) {
        EXPECT_EQ(deep::json::value_type::number, a[n].get_type());
        EXPECT_EQ(n * 2, a[n].to_number().get_integer());
    }
}

TEST(JsonTest, ArrayDoesNotAcceptACStyleCharArray)
{
    /* char */
    EXPECT_FALSE((std::is_constructible<deep::json::array, char[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, const char[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, volatile char[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, const volatile char[2]>::value));

    EXPECT_FALSE((std::is_constructible<deep::json::array, char(&)[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, const char(&)[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, volatile char(&)[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, const volatile char(&)[2]>::value));

    EXPECT_FALSE((std::is_constructible<deep::json::array, char(&&)[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, const char(&&)[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, volatile char(&&)[2]>::value));
    EXPECT_FALSE((std::is_constructible<deep::json::array, const volatile char(&&)[2]>::value));

    EXPECT_FALSE((std::is_assignable<deep::json::array, char[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, const char[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, volatile char[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, const volatile char[2]>::value));

    EXPECT_FALSE((std::is_assignable<deep::json::array, char(&)[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, const char(&)[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, volatile char(&)[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, const volatile char(&)[2]>::value));

    EXPECT_FALSE((std::is_assignable<deep::json::array, char(&&)[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, const char(&&)[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, volatile char(&&)[2]>::value));
    EXPECT_FALSE((std::is_assignable<deep::json::array, const volatile char(&&)[2]>::value));

    /* signed char */
    EXPECT_TRUE((std::is_constructible<deep::json::array, signed char[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const signed char[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, volatile signed char[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const volatile signed char[2]>::value));

    EXPECT_TRUE((std::is_constructible<deep::json::array, signed char(&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const signed char(&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, volatile signed char(&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const volatile signed char(&)[2]>::value));

    EXPECT_TRUE((std::is_constructible<deep::json::array, signed char(&&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const signed char(&&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, volatile signed char(&&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const volatile signed char(&&)[2]>::value));

    EXPECT_TRUE((std::is_assignable<deep::json::array, signed char[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const signed char[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, volatile signed char[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const volatile signed char[2]>::value));

    EXPECT_TRUE((std::is_assignable<deep::json::array, signed char(&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const signed char(&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, volatile signed char(&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const volatile signed char(&)[2]>::value));

    EXPECT_TRUE((std::is_assignable<deep::json::array, signed char(&&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const signed char(&&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, volatile signed char(&&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const volatile signed char(&&)[2]>::value));

    /* unsigned char */
    EXPECT_TRUE((std::is_constructible<deep::json::array, unsigned char[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const unsigned char[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, volatile unsigned char[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const volatile unsigned char[2]>::value));

    EXPECT_TRUE((std::is_constructible<deep::json::array, unsigned char(&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const unsigned char(&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, volatile unsigned char(&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const volatile unsigned char(&)[2]>::value));

    EXPECT_TRUE((std::is_constructible<deep::json::array, unsigned char(&&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const unsigned char(&&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, volatile unsigned char(&&)[2]>::value));
    EXPECT_TRUE((std::is_constructible<deep::json::array, const volatile unsigned char(&&)[2]>::value));

    EXPECT_TRUE((std::is_assignable<deep::json::array, unsigned char[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const unsigned char[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, volatile unsigned char[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const volatile unsigned char[2]>::value));

    EXPECT_TRUE((std::is_assignable<deep::json::array, unsigned char(&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const unsigned char(&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, volatile unsigned char(&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const volatile unsigned char(&)[2]>::value));

    EXPECT_TRUE((std::is_assignable<deep::json::array, unsigned char(&&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const unsigned char(&&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, volatile unsigned char(&&)[2]>::value));
    EXPECT_TRUE((std::is_assignable<deep::json::array, const volatile unsigned char(&&)[2]>::value));
}

TEST(JsonTest, ArrayAcceptTheStdContainers)
{
    std::vector<const char *> string_vec = { "A", "b", "test" };
    std::set<int> int_set = { 1, 3, 5, 3, 1 };

    deep::json::array a(string_vec);

    EXPECT_EQ(string_vec.size(), a.get_size());

    for(std::size_t n = 0; n < std::min(string_vec.size(), a.get_size()); ++n) {
        EXPECT_EQ(deep::json::value_type::string, a[n].get_type());
        EXPECT_STREQ(string_vec[n], a[n].to_string().get_data());
    }

    a = int_set;

    EXPECT_EQ(int_set.size(), a.get_size());

    for(std::size_t n = 0; n < std::min(int_set.size(), a.get_size()); ++n) {
        EXPECT_EQ(deep::json::value_type::number, a[n].get_type());
        EXPECT_TRUE(int_set.find(a[n].to_number().get_integer()) != int_set.end());
    }
}
