#include "deep/json/number.hpp"

#include "gtest/gtest.h"

TEST(JsonTest, NumberDefaultContructedIsZero)
{
    deep::json::number n;

    EXPECT_EQ(0, n.get_integer());
}

namespace {

template <typename T>
void deepjson_number_test_implicit_conversion(T value)
{
    deep::json::number n1(value);
    deep::json::number n2;

    n2 = value;

    EXPECT_EQ(n1.get_integer(), value);
    EXPECT_EQ(n2.get_integer(), value);
}

}

TEST(JsonTest, NumberAcceptImplicitConversionFromIntegralTypes)
{
    deepjson_number_test_implicit_conversion<char>('a');

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<char16_t>(u'Z');

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<char32_t>(U'∑');

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed char>(-10);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed char>(10);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<unsigned char>(70);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed short int>(-153);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed short int>(930);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<unsigned short int>(3545);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed int>(-42);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed int>(42);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<unsigned int>(42);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed long int>(-1000000);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed long int>(123456);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<unsigned long int>(654321);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed long long int>(-1);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<signed long long int>(13579246800);

    if(HasFatalFailure())
        return;

    deepjson_number_test_implicit_conversion<unsigned long long int>(96385274123456789);

    if(HasFatalFailure())
        return;
}
