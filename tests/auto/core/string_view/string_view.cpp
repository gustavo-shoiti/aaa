#include "deep/core/string_view.hpp"

#include "gtest/gtest.h"

TEST(StringViewTest, Iterators)
{
    std::string str = "TESTE_123_123_STRING_VIEW";
    deep::core::string_view sv(str.data(), str.size());

    EXPECT_EQ('T', *sv.begin());
    EXPECT_EQ('W', *(sv.end() - 1));

    EXPECT_EQ('T', *sv.cbegin());
    EXPECT_EQ('W', *(sv.cend() - 1));

    EXPECT_EQ('W', *sv.rbegin());
    EXPECT_EQ('T', *(sv.rend() - 1));

    EXPECT_EQ('T', *sv.cbegin());
    EXPECT_EQ('W', *(sv.cend() - 1));
}

TEST(StringViewTest, RemoveChars)
{
    std::string str = "TESTE_123_123_STRING_VIEW";
    deep::core::string_view sv(str.data(), str.size());

    sv.remove_prefix(6);
    EXPECT_EQ('1', *sv.begin());

    sv.remove_suffix(5);
    EXPECT_EQ('G', *(sv.end() - 1));
}

TEST(StringViewTest, Compare)
{
    std::string str = "TESTE_123_123_STRING_VIEW";
    deep::core::string_view sv(str.data(), str.size());

    EXPECT_EQ(0, sv.compare("TESTE_123_123_STRING_VIEW"));

    deep::core::string_view sv2("SEGUNDO_STRING_VIEW_TEST");

    EXPECT_EQ(1, sv.compare(sv2));

    EXPECT_EQ(0, sv.compare(0, 5, "TESTE"));

    EXPECT_EQ(1, sv.compare(6, 3, "111"));

    EXPECT_EQ(-1, sv.compare("Z"));
}

TEST(StringViewTest, Swap)
{
    std::string str = "TESTE_123_123_STRING_VIEW";
    deep::core::string_view sv(str.data(), str.size());

    deep::core::string_view sv2("SEGUNDO_STRING_VIEW_TEST");

    sv.swap(sv2);
    EXPECT_EQ(0, sv.compare("SEGUNDO_STRING_VIEW_TEST"));
    EXPECT_EQ(0, sv2.compare("TESTE_123_123_STRING_VIEW"));
}

TEST(StringViewTest, Copy)
{
    deep::core::string_view sv("SEGUNDO_STRING_VIEW_TEST");

    char s[14];
    sv.copy(s, 14);
    EXPECT_EQ(0, std::strncmp(s, "SEGUNDO_STRING", 14));

    char se[4];
    sv.copy(se, 4, 15);
    EXPECT_EQ(0, std::strncmp(se, "VIEW", 4));
}

TEST(StringViewTest, Find)
{
    deep::core::string_view sv("SEGUNDO_STRING_VIEW_TEST");
    deep::core::string_view sv2("SEGUNDO");

    EXPECT_EQ('S', sv.front());
    EXPECT_EQ('T', sv.back());

    EXPECT_TRUE(sv.starts_with("SEG"));
    EXPECT_TRUE(sv.starts_with(sv2));
    EXPECT_FALSE(sv.starts_with('E'));

    EXPECT_TRUE(sv.ends_with('T'));
    EXPECT_TRUE(sv.ends_with("EST"));
    EXPECT_FALSE(sv.ends_with(sv2));

    EXPECT_EQ(15, sv.find('V'));

    EXPECT_EQ(3, sv.rfind('U'));

    EXPECT_EQ(sv, sv.substr());

    deep::core::string_view sv3("UNDO");
    EXPECT_EQ(sv3, sv.substr(3, 4));

    deep::core::string_view sv4("CADAFA");
    EXPECT_EQ(1, sv4.find_first_of('A'));
    EXPECT_EQ(5, sv4.find_last_of('A'));

    EXPECT_EQ(0, sv4.find_first_not_of('A'));
    EXPECT_EQ(4, sv4.find_last_not_of('A'));
}

TEST(StringViewTest, NonMemberOperators)
{
    deep::core::string_view sv("SEGUNDO_STRING_VIEW_TEST");
    deep::core::string_view sv2("SEGUNDO");

    EXPECT_TRUE(sv2 == "SEGUNDO");
    EXPECT_FALSE(sv2 == sv);

    EXPECT_TRUE("SEGUNDO" != sv);
    EXPECT_TRUE(sv2 != sv);

    EXPECT_TRUE(sv > sv2);
    EXPECT_TRUE(sv > "SEGUNDO");
    EXPECT_TRUE("SEGUNDO_STRING_VIEW_TEST" > sv2);

    EXPECT_TRUE(sv >= sv2);
    EXPECT_TRUE(sv >= "SEGUNDO");
    EXPECT_TRUE("SEGUNDO_STRING_VIEW_TEST" >= sv2);

    EXPECT_TRUE(sv2 < sv);
    EXPECT_TRUE("SEGUNDO" < sv);
    EXPECT_TRUE(sv2 < "SEGUNDO_STRING_VIEW_TEST");

    EXPECT_TRUE(sv2 <= sv);
    EXPECT_TRUE("SEGUNDO" <= sv);
    EXPECT_TRUE(sv2 <= "SEGUNDO_STRING_VIEW_TEST");
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
