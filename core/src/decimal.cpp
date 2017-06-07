#include "deepfw/core/decimal.hpp"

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
