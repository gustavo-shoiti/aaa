#include "deep/core/result_category.hpp"

deep::core::result_category::result_category() noexcept = default;
deep::core::result_category::~result_category() = default;

bool deep::core::result_category::operator==(const deep::core::result_category &other) const noexcept
{
    return this == &other;
}

bool deep::core::result_category::operator!=(const deep::core::result_category &other) const noexcept
{
    return !(*this == other);
}

bool deep::core::result_category::operator<(const deep::core::result_category &other) const noexcept
{
    return this < &other;
}

bool deep::core::result_category::operator<=(const deep::core::result_category &other) const noexcept
{
    return !(*this > other);
}

bool deep::core::result_category::operator>(const deep::core::result_category &other) const noexcept
{
    return &other < this;
}

bool deep::core::result_category::operator>=(const deep::core::result_category &other) const noexcept
{
    return !(*this < other);
}
