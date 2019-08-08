#include "deep/core/expected.hpp"

#include "gtest/gtest.h"

#include <cstring>

namespace {

std::size_t dump_string_error(const std::string &str, char *buffer, std::size_t buffer_size)
{
    if(buffer_size <= str.length())
        return str.length() + 1;

    std::memcpy(buffer, str.data(), str.length());

    return str.length();
}

std::size_t dump_int_error(int n, char *buffer, std::size_t buffer_size)
{
    return dump_string_error(std::to_string(n), buffer, buffer_size);
}

}

#define DEEP_TEST_NOTHING

DEEPBASE_CORE_EXPECTED_DECLARE_ERROR_TYPE_INFORMATION(DEEP_TEST_NOTHING, int)
DEEPBASE_CORE_EXPECTED_DECLARE_ERROR_TYPE_INFORMATION(DEEP_TEST_NOTHING, std::string)

DEEPBASE_CORE_EXPECTED_DEFINE_ERROR_TYPE_INFORMATION(int, dump_int_error)
DEEPBASE_CORE_EXPECTED_DEFINE_ERROR_TYPE_INFORMATION(std::string, dump_string_error)

#undef DEEP_TEST_NOTHING

TEST(ExpectedTest, CanBeDefaultConstructedOnlyWhenTIsVoid)
{
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<void>>::value);
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<const void>>::value);
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<volatile void>>::value);
    EXPECT_TRUE(std::is_default_constructible<deep::core::expected<const volatile void>>::value);

    EXPECT_FALSE(std::is_default_constructible<deep::core::expected<void *>>::value);
    EXPECT_FALSE(std::is_default_constructible<deep::core::expected<int>>::value);
    EXPECT_FALSE(std::is_default_constructible<deep::core::expected<std::string>>::value);
}

TEST(ExpectedTest, DefaultConstructedDoesNotHoldAnError)
{
    deep::core::expected<void> e1;
    deep::core::expected<const void> e2;
    deep::core::expected<volatile void> e3;
    deep::core::expected<const volatile void> e4;

    EXPECT_FALSE(e1.has_error());
    EXPECT_FALSE(e2.has_error());
    EXPECT_FALSE(e3.has_error());
    EXPECT_FALSE(e4.has_error());
}

TEST(ExpectedTest, GetValueReturnsNullptrIfCurrentlyHoldingAnError)
{
    deep::core::expected<std::string> e1("abcd");
    deep::core::expected<std::string> e2 = deep::core::make_unexpected<int>(10);

    ASSERT_FALSE(e1.has_error());
    ASSERT_NE(e1.get_value(), nullptr);
    EXPECT_EQ(*e1.get_value(), "abcd");

    EXPECT_TRUE(e2.has_error());
    EXPECT_EQ(e2.get_value(), nullptr);
}

TEST(ExpectedTest, ErrorsAreStoredCorrectly)
{
    deep::core::expected<std::string> e1("abcd");
    deep::core::expected<std::string> e2 = deep::core::make_unexpected<int>(10);
    deep::core::expected<std::string> e3 = deep::core::make_unexpected<std::string>("ef");
    deep::core::expected<void> e4;
    deep::core::expected<void> e5 = deep::core::make_unexpected<int>(42);
    deep::core::expected<void> e6 = deep::core::make_unexpected<std::string>("ghi");

    EXPECT_FALSE(e1.has_error());

    ASSERT_TRUE(e2.has_error());
    EXPECT_EQ(e2.get_error<std::string>(), nullptr);
    ASSERT_NE(e2.get_error<int>(), nullptr);
    EXPECT_EQ(*e2.get_error<int>(), 10);

    ASSERT_TRUE(e3.has_error());
    EXPECT_EQ(e3.get_value(), nullptr);
    EXPECT_EQ(e3.get_error<int>(), nullptr);
    ASSERT_NE(e3.get_error<std::string>(), nullptr);
    EXPECT_EQ(*e3.get_error<std::string>(), "ef");

    EXPECT_FALSE(e4.has_error());

    ASSERT_TRUE(e5.has_error());
    EXPECT_EQ(e5.get_error<std::string>(), nullptr);
    ASSERT_NE(e5.get_error<int>(), nullptr);
    EXPECT_EQ(*e5.get_error<int>(), 42);

    ASSERT_TRUE(e6.has_error());
    EXPECT_EQ(e6.get_error<int>(), nullptr);
    ASSERT_NE(e6.get_error<std::string>(), nullptr);
    EXPECT_EQ(*e6.get_error<std::string>(), "ghi");
}

TEST(ExpectedTest, DumpErrorProducesTheExpectedOutput)
{
    deep::core::expected<int> e1(15);
    deep::core::expected<int> e2 = deep::core::make_unexpected<int>(42);
    deep::core::expected<int> e3 = deep::core::make_unexpected<std::string>("Short text");
    deep::core::expected<int> e4 = deep::core::make_unexpected<std::string>("Very very very very very very very long text");

    char small_buffer[16];
    char big_buffer[256];

    EXPECT_FALSE(e1.has_error());
    EXPECT_EQ(e1.dump_error(small_buffer, sizeof(small_buffer)), 0);

    EXPECT_TRUE(e2.has_error());
    EXPECT_EQ(e2.dump_error(small_buffer, sizeof(small_buffer)), 2);
    EXPECT_EQ(std::strncmp(small_buffer, "42", 2), 0);

    EXPECT_TRUE(e3.has_error());
    EXPECT_EQ(e3.dump_error(small_buffer, sizeof(small_buffer)), 10);
    EXPECT_EQ(std::strncmp(small_buffer, "Short text", 2), 0);

    EXPECT_TRUE(e4.has_error());
    EXPECT_EQ(e4.dump_error(small_buffer, sizeof(small_buffer)), 45);
    EXPECT_EQ(e4.dump_error(big_buffer, sizeof(big_buffer)), 44);
    EXPECT_EQ(std::strncmp(big_buffer, "Very very very very very very very long text", 44), 0);
}

TEST(ExpectedTest, ErrorCanBeCopiedBetweenUnrelatedTypes)
{
    deep::core::expected<int> e1 = 42;
    deep::core::expected<int> e2 = deep::core::make_unexpected<std::string>("AAA");
    deep::core::expected<void> e3;
    deep::core::expected<void *> e4(nullptr);

    EXPECT_FALSE(e1.has_error());
    EXPECT_TRUE(e2.has_error());
    EXPECT_FALSE(e3.has_error());
    EXPECT_FALSE(e4.has_error());
    EXPECT_EQ(*e2.get_error<std::string>(), "AAA");

    e1 = e2.get_error_handle();
    e3 = e2.get_error_handle();
    e4 = e2.get_error_handle();

    EXPECT_TRUE(e1.has_error());
    EXPECT_TRUE(e2.has_error());
    EXPECT_TRUE(e3.has_error());
    EXPECT_TRUE(e4.has_error());
    EXPECT_EQ(*e1.get_error<std::string>(), "AAA");
    EXPECT_EQ(*e2.get_error<std::string>(), "AAA");
    EXPECT_EQ(*e3.get_error<std::string>(), "AAA");
    EXPECT_EQ(*e4.get_error<std::string>(), "AAA");
}

TEST(ExpectedTest, ConvertingConstructorWorksCorrectly)
{
    deep::core::expected<const char *> e1("AAA");
    deep::core::expected<std::string> e2(e1);

    EXPECT_FALSE(e1.has_error());
    EXPECT_FALSE(e2.has_error());
    EXPECT_STREQ(*e1.get_value(), "AAA");
    EXPECT_EQ(*e2.get_value(), "AAA");
}

TEST(ExpectedTest, TransformIsCalledOnlyWhenContainsValue)
{
    deep::core::expected<int> e1(1);
    deep::core::expected<int> e2 = deep::core::make_unexpected<std::string>("error");
    int calls_count = 0;

    auto e3 = e1.transform([&](int) { calls_count++; return "0123456789"; })
                .transform([&](const char *s) { calls_count++; return std::string(s); })
                .transform([&](const std::string &str) { calls_count++; return str.length(); });

    EXPECT_EQ(calls_count, 3);
    EXPECT_TRUE((std::is_same<decltype(e3), deep::core::expected<std::string::size_type>>::value));
    EXPECT_FALSE(e3.has_error());
    EXPECT_EQ(*e1, 1);
    EXPECT_EQ(*e3, 10);

    calls_count = 0;

    auto e4 = e2.transform([&](int) { calls_count++; return "0123456789"; })
                .transform([&](const char *s) { calls_count++; return std::string(s); })
                .transform([&](const std::string &str) { calls_count++; return str.length(); });

    EXPECT_EQ(calls_count, 0);
    EXPECT_TRUE((std::is_same<decltype(e4), deep::core::expected<std::string::size_type>>::value));
    EXPECT_TRUE(e4.has_error());
    EXPECT_EQ(*e4.get_error<std::string>(), *e2.get_error<std::string>());
}

template <bool> struct A;
template <typename> struct B;

TEST(ExpectedTest, TransformWorksForPointerToMemberFunctionAndPointerToDataMember)
{
    struct S {
        S(int n) : n_(n) {}

        int get_value() const noexcept {
            return this->n_;
        }

        int n_;
    };

    deep::core::expected<S> e1(42);

    auto e2 = e1.transform(&S::get_value);
    auto e3 = e1.transform(&S::n_);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
