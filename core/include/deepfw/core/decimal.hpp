#ifndef __DEEPFW_CORE_DECIMAL_HPP_INCLUDED
#define __DEEPFW_CORE_DECIMAL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

namespace deepfw {
namespace core {

class DEEPFW_CORELIBRARY_PUBLIC decimal
{
public:
    decimal();
    decimal(signed long long int number, signed short int factor);
    ~decimal();

    signed short int get_factor() const; /* [C++11]: noexcept */
    signed long long int get_number() const; /* [C++11]: noexcept */

private:
    signed short int factor_;
    signed long long int number_;
};

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_DECIMAL_HPP_INCLUDED */
