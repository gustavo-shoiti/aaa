#ifndef __DEEPFW_CORE_DECIMAL_HPP_INCLUDED
#define __DEEPFW_CORE_DECIMAL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPFW_CORELIBRARY_PUBLIC decimal
{
public:
    decimal();
    decimal(signed long long int number, signed short int factor);
    ~decimal();

    signed short int get_factor() const; /* [C++11]: noexcept */
    signed long long int get_number() const; /* [C++11]: noexcept */

    std::string to_string(unsigned int len_integer, unsigned int len_fractional, char separator = '.', bool zero_left = false) const;

private:
    signed short int factor_;
    signed long long int number_;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DECIMAL_HPP_INCLUDED */
