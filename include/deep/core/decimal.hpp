#ifndef DEEP_CORE_DECIMAL_HPP_INCLUDED
#define DEEP_CORE_DECIMAL_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/pimpl.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS decimal
{
public:
    struct pimpl_allocator_type;

    decimal();
    decimal(signed long long int number, signed short int factor);
    decimal(const decimal &other);
    decimal(decimal &&other) noexcept;
    ~decimal();

    signed short int get_factor() const noexcept;
    signed long long int get_number() const noexcept;

    std::string to_string(unsigned int len_fractional, char separator = '.') const;

    decimal& operator=(const decimal &other);
    decimal& operator=(decimal &&other) noexcept;

    decimal operator+(const deep::core::decimal &b);
    decimal operator-(const deep::core::decimal &b);

    void swap(decimal &other) noexcept;

private:
    deep::core::pimpl::storage<decimal> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DECIMAL_HPP_INCLUDED */
