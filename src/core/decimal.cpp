#include "deepfw/core/decimal.hpp"
#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/math.hpp"

#include <cmath>
#include <locale>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace {

class lc_separator : public std::numpunct<char>
{
public:
    explicit lc_separator(char separator) : separator_(separator)
    {}

protected:
    char do_decimal_point() const override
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

std::string deepfw::core::decimal::to_string(unsigned int len_fractional, char separator) const
{
    long double numero = this->get_number() * std::pow(10.0L, this->get_factor());

    std::stringstream str;
    str.imbue(std::locale(str.getloc(), new ::lc_separator(separator)));

    str << std::fixed;
    str << std::setprecision(deepfw::core::adjust_integral<int>(len_fractional)) << numero;

    return str.str();
}

deepfw::core::decimal deepfw::core::operator+(const deepfw::core::decimal &a, const deepfw::core::decimal &b)
{
    long long int a_number = a.get_number();
    long long int b_number = b.get_number();
    const short int result_factor = std::min(a.get_factor(), b.get_factor());

    if(a.get_factor() > result_factor)
        a_number *= static_cast<long long int>(std::pow(10.0L, a.get_factor() - result_factor));

    if(b.get_factor() > result_factor)
        b_number *= static_cast<long long int>(std::pow(10.0L, b.get_factor() - result_factor));

    return deepfw::core::decimal(a_number + b_number, result_factor);
}

deepfw::core::decimal deepfw::core::operator-(const deepfw::core::decimal &a, const deepfw::core::decimal &b)
{
    long long int a_number = a.get_number();
    long long int b_number = b.get_number();
    const short int result_factor = std::min(a.get_factor(), b.get_factor());

    if(a.get_factor() > result_factor)
        a_number *= static_cast<long long int>(std::pow(10.0L, a.get_factor() - result_factor));

    if(b.get_factor() > result_factor)
        b_number *= static_cast<long long int>(std::pow(10.0L, b.get_factor() - result_factor));

    return deepfw::core::decimal(a_number - b_number, result_factor);
}
