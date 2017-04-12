#ifndef __DEEPFW_CORE_ALIGNED_STORAGE_HPP_INCLUDED
#define __DEEPFW_CORE_ALIGNED_STORAGE_HPP_INCLUDED

#include "deepfw/core/compilerdetection.hpp"

namespace deepfw {
namespace core {
namespace detail {

template <unsigned A> struct aligned_type;

template <> struct aligned_type<1> { struct DEEPFW_ALIGNAS(1) type {}; };
template <> struct aligned_type<2> { struct DEEPFW_ALIGNAS(2) type {}; };
template <> struct aligned_type<4> { struct DEEPFW_ALIGNAS(4) type {}; };
template <> struct aligned_type<8> { struct DEEPFW_ALIGNAS(8) type {}; };
template <> struct aligned_type<16> { struct DEEPFW_ALIGNAS(16) type {}; };
template <> struct aligned_type<32> { struct DEEPFW_ALIGNAS(32) type {}; };
template <> struct aligned_type<64> { struct DEEPFW_ALIGNAS(64) type {}; };
template <> struct aligned_type<128> { struct DEEPFW_ALIGNAS(128) type {}; };

}

/* [C++11]: use std::aligned_storage */
template <unsigned S, unsigned A> struct aligned_storage
{
private:
    union __aligned_storage_helper {
        typename deepfw::core::detail::aligned_type<A>::type a;
        char b[S];
    };

public:
    typedef __aligned_storage_helper type;
};

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_ALIGNED_STORAGE_HPP_INCLUDED */
