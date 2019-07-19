#include "deep/json/string.hpp"
#include "deep/json/array.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/number.hpp"
#include "deep/json/null.hpp"
#include "deep/json/object.hpp"
#include "deep/json/value.hpp"

#include "gtest/gtest.h"

TEST(JsonStringTest, ComparsionOperatorsWorkAsExpected)
{
    deep::json::string str1 = "a";
    deep::json::string str2 = "aa";
    deep::json::string str3 = "bbb";
    deep::json::string str4;
    deep::json::string str5 = "";
    deep::json::string str6 = "aa";

    /* == */
    EXPECT_TRUE(str1 == str1);
    EXPECT_FALSE(str1 == str2);
    EXPECT_FALSE(str1 == str3);
    EXPECT_FALSE(str1 == str4);
    EXPECT_FALSE(str1 == str5);
    EXPECT_FALSE(str1 == str6);
    EXPECT_FALSE(str1 == "aa");
    EXPECT_FALSE(str1 == "");
    EXPECT_FALSE("" == str1);
    EXPECT_FALSE("bbb" == str1);

    EXPECT_FALSE(str2 == str1);
    EXPECT_TRUE(str2 == str2);
    EXPECT_FALSE(str2 == str3);
    EXPECT_FALSE(str2 == str4);
    EXPECT_FALSE(str2 == str5);
    EXPECT_TRUE(str2 == str6);
    EXPECT_TRUE(str2 == "aa");
    EXPECT_FALSE(str2 == "");
    EXPECT_FALSE("" == str2);
    EXPECT_FALSE("bbb" == str2);

    EXPECT_FALSE(str3 == str1);
    EXPECT_FALSE(str3 == str2);
    EXPECT_TRUE(str3 == str3);
    EXPECT_FALSE(str3 == str4);
    EXPECT_FALSE(str3 == str5);
    EXPECT_FALSE(str3 == str6);
    EXPECT_FALSE(str3 == "aa");
    EXPECT_FALSE(str3 == "");
    EXPECT_FALSE("" == str3);
    EXPECT_TRUE("bbb" == str3);

    EXPECT_FALSE(str4 == str1);
    EXPECT_FALSE(str4 == str2);
    EXPECT_FALSE(str4 == str3);
    EXPECT_TRUE(str4 == str4);
    EXPECT_TRUE(str4 == str5);
    EXPECT_FALSE(str4 == str6);
    EXPECT_FALSE(str4 == "aa");
    EXPECT_TRUE(str4 == "");
    EXPECT_TRUE("" == str4);
    EXPECT_FALSE("bbb" == str4);

    EXPECT_FALSE(str5 == str1);
    EXPECT_FALSE(str5 == str2);
    EXPECT_FALSE(str5 == str3);
    EXPECT_TRUE(str5 == str4);
    EXPECT_TRUE(str5 == str5);
    EXPECT_FALSE(str5 == str6);
    EXPECT_FALSE(str5 == "aa");
    EXPECT_TRUE(str5 == "");
    EXPECT_TRUE("" == str5);
    EXPECT_FALSE("bbb" == str5);

    EXPECT_FALSE(str6 == str1);
    EXPECT_TRUE(str6 == str2);
    EXPECT_FALSE(str6 == str3);
    EXPECT_FALSE(str6 == str4);
    EXPECT_FALSE(str6 == str5);
    EXPECT_TRUE(str6 == str6);
    EXPECT_TRUE(str6 == "aa");
    EXPECT_FALSE(str6 == "");
    EXPECT_FALSE("" == str6);
    EXPECT_FALSE("bbb" == str6);

    /* != */
    EXPECT_FALSE(str1 != str1);
    EXPECT_TRUE(str1 != str2);
    EXPECT_TRUE(str1 != str3);
    EXPECT_TRUE(str1 != str4);
    EXPECT_TRUE(str1 != str5);
    EXPECT_TRUE(str1 != str6);
    EXPECT_TRUE(str1 != "aa");
    EXPECT_TRUE(str1 != "");
    EXPECT_TRUE("" != str1);
    EXPECT_TRUE("bbb" != str1);

    EXPECT_TRUE(str2 != str1);
    EXPECT_FALSE(str2 != str2);
    EXPECT_TRUE(str2 != str3);
    EXPECT_TRUE(str2 != str4);
    EXPECT_TRUE(str2 != str5);
    EXPECT_FALSE(str2 != str6);
    EXPECT_FALSE(str2 != "aa");
    EXPECT_TRUE(str2 != "");
    EXPECT_TRUE("" != str2);
    EXPECT_TRUE("bbb" != str2);

    EXPECT_TRUE(str3 != str1);
    EXPECT_TRUE(str3 != str2);
    EXPECT_FALSE(str3 != str3);
    EXPECT_TRUE(str3 != str4);
    EXPECT_TRUE(str3 != str5);
    EXPECT_TRUE(str3 != str6);
    EXPECT_TRUE(str3 != "aa");
    EXPECT_TRUE(str3 != "");
    EXPECT_TRUE("" != str3);
    EXPECT_FALSE("bbb" != str3);

    EXPECT_TRUE(str4 != str1);
    EXPECT_TRUE(str4 != str2);
    EXPECT_TRUE(str4 != str3);
    EXPECT_FALSE(str4 != str4);
    EXPECT_FALSE(str4 != str5);
    EXPECT_TRUE(str4 != str6);
    EXPECT_TRUE(str4 != "aa");
    EXPECT_FALSE(str4 != "");
    EXPECT_FALSE("" != str4);
    EXPECT_TRUE("bbb" != str4);

    EXPECT_TRUE(str5 != str1);
    EXPECT_TRUE(str5 != str2);
    EXPECT_TRUE(str5 != str3);
    EXPECT_FALSE(str5 != str4);
    EXPECT_FALSE(str5 != str5);
    EXPECT_TRUE(str5 != str6);
    EXPECT_TRUE(str5 != "aa");
    EXPECT_FALSE(str5 != "");
    EXPECT_FALSE("" != str5);
    EXPECT_TRUE("bbb" != str5);

    EXPECT_TRUE(str6 != str1);
    EXPECT_FALSE(str6 != str2);
    EXPECT_TRUE(str6 != str3);
    EXPECT_TRUE(str6 != str4);
    EXPECT_TRUE(str6 != str5);
    EXPECT_FALSE(str6 != str6);
    EXPECT_FALSE(str6 != "aa");
    EXPECT_TRUE(str6 != "");
    EXPECT_TRUE("" != str6);
    EXPECT_TRUE("bbb" != str6);

    /* < */
    EXPECT_FALSE(str1 < str1);
    EXPECT_TRUE(str1 < str2);
    EXPECT_TRUE(str1 < str3);
    EXPECT_FALSE(str1 < str4);
    EXPECT_FALSE(str1 < str5);
    EXPECT_TRUE(str1 < str6);
    EXPECT_TRUE(str1 < "aa");
    EXPECT_FALSE(str1 < "");
    EXPECT_TRUE("" < str1);
    EXPECT_FALSE("bbb" < str1);

    EXPECT_FALSE(str2 < str1);
    EXPECT_FALSE(str2 < str2);
    EXPECT_TRUE(str2 < str3);
    EXPECT_FALSE(str2 < str4);
    EXPECT_FALSE(str2 < str5);
    EXPECT_FALSE(str2 < str6);
    EXPECT_FALSE(str2 < "aa");
    EXPECT_FALSE(str2 < "");
    EXPECT_TRUE("" < str2);
    EXPECT_FALSE("bbb" < str2);

    EXPECT_FALSE(str3 < str1);
    EXPECT_FALSE(str3 < str2);
    EXPECT_FALSE(str3 < str3);
    EXPECT_FALSE(str3 < str4);
    EXPECT_FALSE(str3 < str5);
    EXPECT_FALSE(str3 < str6);
    EXPECT_FALSE(str3 < "aa");
    EXPECT_FALSE(str3 < "");
    EXPECT_TRUE("" < str3);
    EXPECT_FALSE("bbb" < str3);

    EXPECT_TRUE(str4 < str1);
    EXPECT_TRUE(str4 < str2);
    EXPECT_TRUE(str4 < str3);
    EXPECT_FALSE(str4 < str4);
    EXPECT_FALSE(str4 < str5);
    EXPECT_TRUE(str4 < str6);
    EXPECT_TRUE(str4 < "aa");
    EXPECT_FALSE(str4 < "");
    EXPECT_FALSE("" < str4);
    EXPECT_FALSE("bbb" < str4);

    EXPECT_TRUE(str5 < str1);
    EXPECT_TRUE(str5 < str2);
    EXPECT_TRUE(str5 < str3);
    EXPECT_FALSE(str5 < str4);
    EXPECT_FALSE(str5 < str5);
    EXPECT_TRUE(str5 < str6);
    EXPECT_TRUE(str5 < "aa");
    EXPECT_FALSE(str5 < "");
    EXPECT_FALSE("" < str5);
    EXPECT_FALSE("bbb" < str5);

    EXPECT_FALSE(str6 < str1);
    EXPECT_FALSE(str6 < str2);
    EXPECT_TRUE(str6 < str3);
    EXPECT_FALSE(str6 < str4);
    EXPECT_FALSE(str6 < str5);
    EXPECT_FALSE(str6 < str6);
    EXPECT_FALSE(str6 < "aa");
    EXPECT_FALSE(str6 < "");
    EXPECT_TRUE("" < str6);
    EXPECT_FALSE("bbb" < str6);

    /* <= */
    EXPECT_TRUE(str1 <= str1);
    EXPECT_TRUE(str1 <= str2);
    EXPECT_TRUE(str1 <= str3);
    EXPECT_FALSE(str1 <= str4);
    EXPECT_FALSE(str1 <= str5);
    EXPECT_TRUE(str1 <= str6);
    EXPECT_TRUE(str1 <= "aa");
    EXPECT_FALSE(str1 <= "");
    EXPECT_TRUE("" <= str1);
    EXPECT_FALSE("bbb" <= str1);

    EXPECT_FALSE(str2 <= str1);
    EXPECT_TRUE(str2 <= str2);
    EXPECT_TRUE(str2 <= str3);
    EXPECT_FALSE(str2 <= str4);
    EXPECT_FALSE(str2 <= str5);
    EXPECT_TRUE(str2 <= str6);
    EXPECT_TRUE(str2 <= "aa");
    EXPECT_FALSE(str2 <= "");
    EXPECT_TRUE("" <= str2);
    EXPECT_FALSE("bbb" <= str2);

    EXPECT_FALSE(str3 <= str1);
    EXPECT_FALSE(str3 <= str2);
    EXPECT_TRUE(str3 <= str3);
    EXPECT_FALSE(str3 <= str4);
    EXPECT_FALSE(str3 <= str5);
    EXPECT_FALSE(str3 <= str6);
    EXPECT_FALSE(str3 <= "aa");
    EXPECT_FALSE(str3 <= "");
    EXPECT_TRUE("" <= str3);
    EXPECT_TRUE("bbb" <= str3);

    EXPECT_TRUE(str4 <= str1);
    EXPECT_TRUE(str4 <= str2);
    EXPECT_TRUE(str4 <= str3);
    EXPECT_TRUE(str4 <= str4);
    EXPECT_TRUE(str4 <= str5);
    EXPECT_TRUE(str4 <= str6);
    EXPECT_TRUE(str4 <= "aa");
    EXPECT_TRUE(str4 <= "");
    EXPECT_TRUE("" <= str4);
    EXPECT_FALSE("bbb" <= str4);

    EXPECT_TRUE(str5 <= str1);
    EXPECT_TRUE(str5 <= str2);
    EXPECT_TRUE(str5 <= str3);
    EXPECT_TRUE(str5 <= str4);
    EXPECT_TRUE(str5 <= str5);
    EXPECT_TRUE(str5 <= str6);
    EXPECT_TRUE(str5 <= "aa");
    EXPECT_TRUE(str5 <= "");
    EXPECT_TRUE("" <= str5);
    EXPECT_FALSE("bbb" <= str5);

    EXPECT_FALSE(str6 <= str1);
    EXPECT_TRUE(str6 <= str2);
    EXPECT_TRUE(str6 <= str3);
    EXPECT_FALSE(str6 <= str4);
    EXPECT_FALSE(str6 <= str5);
    EXPECT_TRUE(str6 <= str6);
    EXPECT_TRUE(str6 <= "aa");
    EXPECT_FALSE(str6 <= "");
    EXPECT_TRUE("" <= str6);
    EXPECT_FALSE("bbb" <= str6);

    /* > */
    EXPECT_FALSE(str1 > str1);
    EXPECT_FALSE(str1 > str2);
    EXPECT_FALSE(str1 > str3);
    EXPECT_TRUE(str1 > str4);
    EXPECT_TRUE(str1 > str5);
    EXPECT_FALSE(str1 > str6);
    EXPECT_FALSE(str1 > "aa");
    EXPECT_TRUE(str1 > "");
    EXPECT_FALSE("" > str1);
    EXPECT_TRUE("bbb" > str1);

    EXPECT_TRUE(str2 > str1);
    EXPECT_FALSE(str2 > str2);
    EXPECT_FALSE(str2 > str3);
    EXPECT_TRUE(str2 > str4);
    EXPECT_TRUE(str2 > str5);
    EXPECT_FALSE(str2 > str6);
    EXPECT_FALSE(str2 > "aa");
    EXPECT_TRUE(str2 > "");
    EXPECT_FALSE("" > str2);
    EXPECT_TRUE("bbb" > str2);

    EXPECT_TRUE(str3 > str1);
    EXPECT_TRUE(str3 > str2);
    EXPECT_FALSE(str3 > str3);
    EXPECT_TRUE(str3 > str4);
    EXPECT_TRUE(str3 > str5);
    EXPECT_TRUE(str3 > str6);
    EXPECT_TRUE(str3 > "aa");
    EXPECT_TRUE(str3 > "");
    EXPECT_FALSE("" > str3);
    EXPECT_FALSE("bbb" > str3);

    EXPECT_FALSE(str4 > str1);
    EXPECT_FALSE(str4 > str2);
    EXPECT_FALSE(str4 > str3);
    EXPECT_FALSE(str4 > str4);
    EXPECT_FALSE(str4 > str5);
    EXPECT_FALSE(str4 > str6);
    EXPECT_FALSE(str4 > "aa");
    EXPECT_FALSE(str4 > "");
    EXPECT_FALSE("" > str4);
    EXPECT_TRUE("bbb" > str4);

    EXPECT_FALSE(str5 > str1);
    EXPECT_FALSE(str5 > str2);
    EXPECT_FALSE(str5 > str3);
    EXPECT_FALSE(str5 > str4);
    EXPECT_FALSE(str5 > str5);
    EXPECT_FALSE(str5 > str6);
    EXPECT_FALSE(str5 > "aa");
    EXPECT_FALSE(str5 > "");
    EXPECT_FALSE("" > str4);
    EXPECT_TRUE("bbb" > str4);

    EXPECT_TRUE(str6 > str1);
    EXPECT_FALSE(str6 > str2);
    EXPECT_FALSE(str6 > str3);
    EXPECT_TRUE(str6 > str4);
    EXPECT_TRUE(str6 > str5);
    EXPECT_FALSE(str6 > str6);
    EXPECT_FALSE(str6 > "aa");
    EXPECT_TRUE(str6 > "");
    EXPECT_FALSE("" > str4);
    EXPECT_TRUE("bbb" > str4);

    /* >= */
    EXPECT_TRUE(str1 >= str1);
    EXPECT_FALSE(str1 >= str2);
    EXPECT_FALSE(str1 >= str3);
    EXPECT_TRUE(str1 >= str4);
    EXPECT_TRUE(str1 >= str5);
    EXPECT_FALSE(str1 >= str6);
    EXPECT_FALSE(str1 >= "aa");
    EXPECT_TRUE(str1 >= "");
    EXPECT_FALSE("" >= str1);
    EXPECT_TRUE("bbb" >= str1);

    EXPECT_TRUE(str2 >= str1);
    EXPECT_TRUE(str2 >= str2);
    EXPECT_FALSE(str2 >= str3);
    EXPECT_TRUE(str2 >= str4);
    EXPECT_TRUE(str2 >= str5);
    EXPECT_TRUE(str2 >= str6);
    EXPECT_TRUE(str2 >= "aa");
    EXPECT_TRUE(str2 >= "");
    EXPECT_FALSE("" >= str2);
    EXPECT_TRUE("bbb" >= str2);

    EXPECT_TRUE(str3 >= str1);
    EXPECT_TRUE(str3 >= str2);
    EXPECT_TRUE(str3 >= str3);
    EXPECT_TRUE(str3 >= str4);
    EXPECT_TRUE(str3 >= str5);
    EXPECT_TRUE(str3 >= str6);
    EXPECT_TRUE(str3 >= "aa");
    EXPECT_TRUE(str3 >= "");
    EXPECT_FALSE("" >= str3);
    EXPECT_TRUE("bbb" >= str3);

    //deep::json::string str1 = "a";
    //deep::json::string str2 = "aa";
    //deep::json::string str3 = "bbb";
    //deep::json::string str4;
    //deep::json::string str5 = "";
    //deep::json::string str6 = "aa";
    EXPECT_FALSE(str4 >= str1);
    EXPECT_FALSE(str4 >= str2);
    EXPECT_FALSE(str4 >= str3);
    EXPECT_TRUE(str4 >= str4);
    EXPECT_TRUE(str4 >= str5);
    EXPECT_FALSE(str4 >= str6);
    EXPECT_FALSE(str4 >= "aa");
    EXPECT_TRUE(str4 >= "");
    EXPECT_TRUE("" >= str4);
    EXPECT_TRUE("bbb" >= str4);

    EXPECT_FALSE(str5 >= str1);
    EXPECT_FALSE(str5 >= str2);
    EXPECT_FALSE(str5 >= str3);
    EXPECT_TRUE(str5 >= str4);
    EXPECT_TRUE(str5 >= str5);
    EXPECT_FALSE(str5 >= str6);
    EXPECT_FALSE(str5 >= "aa");
    EXPECT_TRUE(str5 >= "");
    EXPECT_TRUE("" >= str5);
    EXPECT_TRUE("bbb" >= str5);

    EXPECT_TRUE(str6 >= str1);
    EXPECT_TRUE(str6 >= str2);
    EXPECT_FALSE(str6 >= str3);
    EXPECT_TRUE(str6 >= str4);
    EXPECT_TRUE(str6 >= str5);
    EXPECT_TRUE(str6 >= str6);
    EXPECT_TRUE(str6 >= "aa");
    EXPECT_TRUE(str6 >= "");
    EXPECT_FALSE("" >= str6);
    EXPECT_TRUE("bbb" >= str6);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
