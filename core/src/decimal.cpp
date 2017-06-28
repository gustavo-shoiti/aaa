#include "deepfw/core/decimal.hpp"

#include "deepfw/core/cxx_compatibility.hpp"

#include <cmath>
#include <locale>
#include <sstream>
#include <iomanip>
#include <iostream>

namespace {

class lc_separator : public std::numpunct<char>
{
public:
    explicit lc_separator(char separator) : separator_(separator)
    {}

protected:
    char do_decimal_point() const DEEPFW_OVERRIDE
    {
        return this->separator_;
    }

private:
    char separator_;
};

}

deepfw::core::decimal::decimal() : factor_(0), number_(0)
{
}

deepfw::core::decimal::decimal(signed long long number, signed short factor)
    : factor_(factor),
      number_(number)
{
}

deepfw::core::decimal::~decimal()
{
}

signed short deepfw::core::decimal::get_factor() const
{
    return this->factor_;
}

signed long long deepfw::core::decimal::get_number() const
{
    return this->number_;
}

std::string deepfw::core::decimal::to_string(unsigned int len_integer, unsigned int len_fractional, char separator, bool zero_left) const
{
    long double numero = this->get_number() * std::pow(10.0L, this->get_factor());

    std::stringstream str;
    str.imbue(std::locale(str.getloc(), new ::lc_separator(separator)));

    str << std::fixed;

    if(len_integer > 0 && zero_left)
        str << std::setw(len_integer + len_fractional + 1) << std::setfill('0');

    str << std::setprecision(len_fractional) << numero;

    return str.str();
}
