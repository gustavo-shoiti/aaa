#ifndef __DEEPFW_CORE_MINMAX_HPP_INCLUDED
#define __DEEPFW_CORE_MINMAX_HPP_INCLUDED

namespace deepfw {
namespace core {

template <typename T, T N0, T N1> struct min {
    static const T value = N0 < N1 ? N0 : N1;
};

template <typename T, T N0, T N1> struct max {
    static const T value = N0 > N1 ? N0 : N1;
};

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_MINMAX_HPP_INCLUDED */
