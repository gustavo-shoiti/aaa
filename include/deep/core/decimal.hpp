#ifndef DEEP_CORE_DECIMAL_HPP_INCLUDED
#define DEEP_CORE_DECIMAL_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/pimpl.hpp"
#include "deep/core/string_converter.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS decimal
{
public:
    decimal();
    decimal(signed long long int number, signed short int factor);
    decimal(const decimal &other);
    decimal(decimal &&other);
    ~decimal();

    signed short int get_factor() const noexcept;
    signed long long int get_number() const noexcept;

    std::string to_string(unsigned int len_fractional, char separator = '.') const;

    decimal& operator=(const decimal &other);
    decimal& operator=(decimal &&other);

    decimal operator+(const deep::core::decimal &b);
    decimal operator-(const deep::core::decimal &b);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS value_converter<deep::core::decimal>
{
    char separator_ = '.';

    deep::core::converter_status make_value(deep::core::decimal &decimal, const char *str, std::size_t size);
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DECIMAL_HPP_INCLUDED */
