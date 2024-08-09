#include "deep/core/decimal.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/math.hpp"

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

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::decimal::data
{
    signed short int factor_;
    signed long long int number_;
};

deep::core::decimal::decimal() = default;

deep::core::decimal::decimal(signed long long number, signed short factor)
{
    this->impl_->number_ = number;
    this->impl_->factor_ = factor;
}

deep::core::decimal::decimal(const deep::core::decimal &) = default;
deep::core::decimal::decimal(deep::core::decimal &&) = default;
deep::core::decimal::~decimal() = default;

signed short deep::core::decimal::get_factor() const noexcept
{
    return this->impl_->factor_;
}

signed long long deep::core::decimal::get_number() const noexcept
{
    return this->impl_->number_;
}

std::string deep::core::decimal::to_string(unsigned int len_fractional, char separator) const
{
    long double numero = this->get_number() * std::pow(10.0L, this->get_factor());

    std::stringstream str;
    str.imbue(std::locale(str.getloc(), new ::lc_separator(separator)));

    str << std::fixed;
    str << std::setprecision(deep::core::adjust_integral<int>(len_fractional)) << numero;

    return str.str();
}

deep::core::decimal& deep::core::decimal::operator=(const decimal &other) = default;
deep::core::decimal& deep::core::decimal::operator=(decimal &&other) = default;

deep::core::decimal deep::core::decimal::operator+(const deep::core::decimal &b)
{
    long long int a_number = this->get_number();
    long long int b_number = b.get_number();
    const short int result_factor = std::min(this->get_factor(), b.get_factor());

    if(this->get_factor() > result_factor)
        a_number *= static_cast<long long int>(std::pow(10.0L, this->get_factor() - result_factor));

    if(b.get_factor() > result_factor)
        b_number *= static_cast<long long int>(std::pow(10.0L, b.get_factor() - result_factor));

    return deep::core::decimal(a_number + b_number, result_factor);
}

deep::core::decimal deep::core::decimal::operator-(const deep::core::decimal &b)
{
    long long int a_number = this->get_number();
    long long int b_number = b.get_number();
    const short int result_factor = std::min(this->get_factor(), b.get_factor());

    if(this->get_factor() > result_factor)
        a_number *= static_cast<long long int>(std::pow(10.0L, this->get_factor() - result_factor));

    if(b.get_factor() > result_factor)
        b_number *= static_cast<long long int>(std::pow(10.0L, b.get_factor() - result_factor));

    return deep::core::decimal(a_number - b_number, result_factor);
}

deep::core::converter_status deep::core::value_converter<deep::core::decimal>::make_value(deep::core::decimal &decimal,
                                                                                          const char *str,
                                                                                          std::size_t size)
{
    long long number = 0;
    short factor = 0;
    std::size_t index = 0;
    std::size_t first_digit_index = 0;
    int sign = 1;
    bool separator_found = false;

    if (str[index] == '-') {
        index++;
        first_digit_index++;
        sign = -1;
    }

    for (; index < size; index++) {
        if (str[index] == this->separator_) {
            if (index == first_digit_index || index == size - 1 || separator_found)
                return deep::core::converter_status::unsupported_argument;

            factor = -(size - index - 1);
            separator_found = true;

            continue;
        }

        int a = available_chars[static_cast<int>(str[index])];

        if (a == -1 || a >= 10)
            return deep::core::converter_status::unsupported_argument;

        number *= 10;
        number += a * sign;
    }

    decimal = deep::core::decimal(number, factor);

    return deep::core::converter_status::success;
}
