#include "deepfw/core/result_category.hpp"

deepfw::core::result_category::result_category() noexcept
{
}

deepfw::core::result_category::~result_category()
{
}

bool deepfw::core::operator==(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept
{
    return &a == &b;
}

bool deepfw::core::operator!=(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept
{
    return !(a == b);
}

bool deepfw::core::operator<(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept
{
    return &a < &b;
}

bool deepfw::core::operator<=(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept
{
    return !(a > b);
}

bool deepfw::core::operator>(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept
{
    return b < a;
}

bool deepfw::core::operator>=(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept
{
    return !(a < b);
}
