#ifndef __DEEPFW_CORE_DECIMAL_HPP_INCLUDED
#define __DEEPFW_CORE_DECIMAL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY decimal
{
public:
    decimal();
    decimal(signed long long int number, signed short int factor);
    ~decimal();

    signed short int get_factor() const; /* [C++11]: noexcept */
    signed long long int get_number() const; /* [C++11]: noexcept */

    std::string to_string(unsigned int len_fractional, char separator = '.') const;

private:
    signed short int factor_;
    signed long long int number_;
};

DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY deepfw::core::decimal operator+(const deepfw::core::decimal &a, const deepfw::core::decimal &b);
DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY deepfw::core::decimal operator-(const deepfw::core::decimal &a, const deepfw::core::decimal &b);

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DECIMAL_HPP_INCLUDED */
