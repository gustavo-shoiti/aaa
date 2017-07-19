#ifndef __DEEPFW_CORE_ADJUST_INTEGRAL_HPP_INCLUDED
#define __DEEPFW_CORE_ADJUST_INTEGRAL_HPP_INCLUDED

#include <limits>
#include <type_traits>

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

    template <typename LHS, typename RHS, bool LHSIsSigned = std::is_signed<LHS>::value,
                                          bool RHSIsSigned = std::is_signed<RHS>::value> struct safe_less_than;

    template <typename LHS, typename RHS, bool LHSIsSigned = std::is_signed<LHS>::value,
                                          bool RHSIsSigned = std::is_signed<RHS>::value> struct safe_greater_than;

public:
    template <typename Target, typename Source> struct source_type_property_getter;

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::always_fit) noexcept;

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::can_be_less) noexcept;

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::can_be_greater) noexcept;

    template <typename Target, typename Source>
    static Target execute(Source n, source_type_property::can_be_less_and_greater) noexcept;
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, true, true>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        return a < b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, false, false>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        return a < b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, true, false>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        if(a < 0)
            return true;

        return static_cast<typename std::make_unsigned<LHS>::type>(a) < b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, false, true>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        if(b < 0)
            return false;

        return a < static_cast<typename std::make_unsigned<RHS>::type>(b);
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, true, true>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        return a > b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, false, false>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        return a > b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, true, false>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        if(a < 0)
            return false;

        return static_cast<typename std::make_unsigned<LHS>::type>(a) > b;
    }
};

template <typename LHS, typename RHS>
struct deepfw::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, false, true>
{
    static inline bool execute(LHS a, RHS b) noexcept {
        if(b < 0)
            return true;

        return a > static_cast<typename std::make_unsigned<RHS>::type>(b);
    }
};

template <typename Target, typename Source>
struct deepfw::core::detail::adjust_integral_impl::source_type_property_getter
{
private:
    template <bool HasSameSignal, typename = void> struct source_can_be_less_impl;

    template <typename Dummy>
    struct source_can_be_less_impl<true, Dummy> {
        static const bool value = std::numeric_limits<Source>::lowest() < std::numeric_limits<Target>::lowest();
    };

    template <typename Dummy>
    struct source_can_be_less_impl<false, Dummy> {
        static const bool value = std::is_signed<Source>::value;
    };

    static const bool source_can_be_less = source_can_be_less_impl<std::is_unsigned<Target>::value == std::is_unsigned<Source>::value>::value;
    static const bool source_can_be_greater = std::numeric_limits<Source>::max() > std::numeric_limits<Target>::max();

public:
    typedef typename std::conditional<
                source_can_be_less && source_can_be_greater,
                deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less_and_greater,
                typename std::conditional<
                    source_can_be_greater,
                    deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_greater,
                    typename std::conditional<
                        source_can_be_less,
                        deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less,
                        deepfw::core::detail::adjust_integral_impl::source_type_property::always_fit
                    >::type
                >::type
            >::type type;
};

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::always_fit) noexcept
{
    return n;
}

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less) noexcept
{
    if(deepfw::core::detail::adjust_integral_impl::safe_less_than<Source, Target>::execute(n, std::numeric_limits<Target>::lowest()))
        return std::numeric_limits<Target>::lowest();

    return static_cast<Target>(n);
}

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_greater) noexcept
{
    if(deepfw::core::detail::adjust_integral_impl::safe_greater_than<Source, Target>::execute(n, std::numeric_limits<Target>::max()))
        return std::numeric_limits<Target>::max();

    return static_cast<Target>(n);
}

template <typename Target, typename Source>
inline Target deepfw::core::detail::adjust_integral_impl::execute(Source n, deepfw::core::detail::adjust_integral_impl::source_type_property::can_be_less_and_greater) noexcept
{
    if(deepfw::core::detail::adjust_integral_impl::safe_less_than<Source, Target>::execute(n, std::numeric_limits<Target>::lowest()))
        return std::numeric_limits<Target>::lowest();
    else if(deepfw::core::detail::adjust_integral_impl::safe_greater_than<Source, Target>::execute(n, std::numeric_limits<Target>::max()))
        return std::numeric_limits<Target>::max();

    return static_cast<Target>(n);
}

} /* detail */

template <typename Target, typename Source>
inline typename std::enable_if<
                    std::is_integral<Target>::value &&
                    std::is_integral<Source>::value,
                    Target
                >::type adjust_integral(Source n) noexcept
{
    return deepfw::core::detail::adjust_integral_impl::execute<Target, Source>(n, typename deepfw::core::detail::adjust_integral_impl::source_type_property_getter<
                                                                                      Target,
                                                                                      Source
                                                                                  >::type());
}

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_ADJUST_INTEGRAL_HPP_INCLUDED */
