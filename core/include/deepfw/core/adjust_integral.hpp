#ifndef __DEEPFW_CORE_ADJUST_INTEGRAL_HPP_INCLUDED
#define __DEEPFW_CORE_ADJUST_INTEGRAL_HPP_INCLUDED

#include "deepfw/core/type_traits.hpp"

#include <climits>

namespace deepfw {
namespace core {
namespace detail {

struct adjust_integral_impl
{
private:
    struct source_type_property {
        struct always_fit {};
        struct can_be_less {};
        struct can_be_greater {};
        struct can_be_less_and_greater {};
    };

    /* [C++11]: use std::numeric_limits */
    template <typename T> struct integral_limits;

    template <typename LHS, typename RHS, bool LHSIsSigned = deepfw::core::is_signed<LHS>::value,
                                          bool RHSIsSigned = deepfw::core::is_signed<RHS>::value> struct safe_less_than;

    template <typename LHS, typename RHS, bool LHSIsSigned = deepfw::core::is_signed<LHS>::value,
                                          bool RHSIsSigned = deepfw::core::is_signed<RHS>::value> struct safe_greater_than;

public:
    template <typename Target, typename Source> struct source_type_property_getter;

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::always_fit); /* [C++11]: noexcept */

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::can_be_less); /* [C++11]: noexcept */

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::can_be_greater); /* [C++11]: noexcept */

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::can_be_less_and_greater); /* [C++11]: noexcept */
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<char> {
    static const char lowest_value = CHAR_MIN;
    static const char largest_value = CHAR_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<signed char> {
    static const signed char lowest_value = SCHAR_MIN;
    static const signed char largest_value = SCHAR_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<unsigned char> {
    static const unsigned char lowest_value = 0;
    static const unsigned char largest_value = UCHAR_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<signed short int> {
    static const signed short int lowest_value = SHRT_MIN;
    static const signed short int largest_value = SHRT_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<unsigned short int> {
    static const unsigned short int lowest_value = 0;
    static const unsigned short int largest_value = USHRT_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<signed int> {
    static const signed int lowest_value = INT_MIN;
    static const signed int largest_value = INT_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<unsigned int> {
    static const unsigned int lowest_value = 0;
    static const unsigned int largest_value = UINT_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<signed long int> {
    static const signed long int lowest_value = LONG_MIN;
    static const signed long int largest_value = LONG_MAX;
};

template <>
struct deepfw::core::detail::adjust_integral_impl::integral_limits<unsigned long int> {
    static const unsigned long int lowest_value = 0;
    static const unsigned long int largest_value = ULONG_MAX;
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, true, true>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        return a < b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, false, false>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        return a < b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, true, false>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        if(a < 0)
            return true;

        return static_cast<typename deepfw::core::make_unsigned<LHS>::type>(a) < b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, false, true>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        if(b < 0)
            return false;

        return a < static_cast<typename deepfw::core::make_unsigned<RHS>::type>(b);
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, true, true>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        return a > b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, false, false>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        return a > b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, true, false>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        if(a < 0)
            return false;

        return static_cast<typename deepfw::core::make_unsigned<LHS>::type>(a) > b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, false, true>
{
    static inline bool execute(LHS a, RHS b) /* [C++11]: noexcept */ {
        if(b < 0)
            return true;

        return a > static_cast<typename deepfw::core::make_unsigned<RHS>::type>(b);
    }
};

template <typename Target, typename Source>
struct deepfw::core::detail::adjust_integral_impl::source_type_property_getter
{
private:
    template <bool HasSameSignal, typename = void> struct source_can_be_less_impl;

    template <typename Dummy>
    struct source_can_be_less_impl<true, Dummy> {
        static const bool value = deepfw::core::detail::adjust_integral_impl::integral_limits<Source>::lowest_value <
                                  deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::lowest_value;
    };

    template <typename Dummy>
    struct source_can_be_less_impl<false, Dummy> {
        static const bool value = deepfw::core::is_signed<Source>::value;
    };

    /*
    * Utilizando o static_cast aqui para silenciar o warning do GCC 4.4.7:
    *
    * warning: comparison between signed and unsigned integer expressions
    */
    static const bool source_can_be_greater = static_cast<typename deepfw::core::make_unsigned<Source>::type>(
                                                  deepfw::core::detail::adjust_integral_impl::integral_limits<Source>::largest_value
                                              )
                                              >
                                              static_cast<typename deepfw::core::make_unsigned<Target>::type>(
                                                  deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::largest_value
                                              );

    static const bool source_can_be_less = source_can_be_less_impl<deepfw::core::is_unsigned<Target>::value == deepfw::core::is_unsigned<Source>::value>::value;

public:
    typedef typename deepfw::core::conditional<
                source_can_be_less && source_can_be_greater,
                deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less_and_greater,
                typename deepfw::core::conditional<
                    source_can_be_greater,
                    deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_greater,
                    typename deepfw::core::conditional<
                        source_can_be_less,
                        deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less,
                        deepfw::core::detail::adjust_integral_impl::source_type_property::always_fit
                    >::type
                >::type
            >::type type;
};

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::always_fit)
{
    return n;
}

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less)
{
    if(deepfw::core::detail::adjust_integral_impl::safe_less_than<Source, Target>::execute(n, deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::lowest_value))
        return deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::lowest_value;

    return static_cast<Target>(n);
}

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_greater)
{
    if(deepfw::core::detail::adjust_integral_impl::safe_greater_than<Source, Target>::execute(n, deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::largest_value))
        return deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::largest_value;

    return static_cast<Target>(n);
}

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less_and_greater)
{
    if(deepfw::core::detail::adjust_integral_impl::safe_less_than<Source, Target>::execute(n, deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::lowest_value))
        return deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::lowest_value;
    else if(deepfw::core::detail::adjust_integral_impl::safe_greater_than<Source, Target>::execute(n, deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::largest_value))
        return deepfw::core::detail::adjust_integral_impl::integral_limits<Target>::largest_value;

    return static_cast<Target>(n);
}

} /* detail */

template <typename Target, typename Source>
inline typename deepfw::core::enable_if<
                    deepfw::core::is_integral<Target>::value &&
                    deepfw::core::is_integral<Source>::value,
                    Target
                >::type adjust_integral(Source n)
{
    return deepfw::core::detail::adjust_integral_impl::execute<Target, Source>(n, typename deepfw::core::detail::adjust_integral_impl::source_type_property_getter<
                                                                                      Target,
                                                                                      Source
                                                                                  >::type());
}

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_ADJUST_INTEGRAL_HPP_INCLUDED */
