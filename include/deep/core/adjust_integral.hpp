#ifndef DEEP_CORE_ADJUST_INTEGRAL_HPP_INCLUDED
#define DEEP_CORE_ADJUST_INTEGRAL_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/detail/integral_traits.hpp"

#include <limits>
#include <type_traits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN adjust_integral_impl
{
private:
    struct source_type_property {
        struct always_fit {};
        struct can_be_less {};
        struct can_be_greater {};
        struct can_be_less_and_greater {};
    };

    template <typename LHS, typename RHS, bool LHSIsSigned = std::is_signed<LHS>::value,
                                          bool RHSIsSigned = std::is_signed<RHS>::value>
    struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE safe_less_than;

    template <typename LHS, typename RHS, bool LHSIsSigned = std::is_signed<LHS>::value,
                                          bool RHSIsSigned = std::is_signed<RHS>::value>
    struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE safe_greater_than;

public:
    template <typename Target, typename Source> struct source_type_property_getter;

    template <typename Target, typename Source>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static Target execute(Source n, source_type_property::always_fit) noexcept;

    template <typename Target, typename Source>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static Target execute(Source n, source_type_property::can_be_less) noexcept;

    template <typename Target, typename Source>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static Target execute(Source n, source_type_property::can_be_greater) noexcept;

    template <typename Target, typename Source>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static Target execute(Source n, source_type_property::can_be_less_and_greater) noexcept;
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, true, true>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        return a < b;
    }
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, false, false>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        return a < b;
    }
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, true, false>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        if(a < 0)
            return true;

        return static_cast<typename std::make_unsigned<LHS>::type>(a) < b;
    }
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_less_than<LHS, RHS, false, true>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        if(b < 0)
            return false;

        return a < static_cast<typename std::make_unsigned<RHS>::type>(b);
    }
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, true, true>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        return a > b;
    }
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, false, false>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        return a > b;
    }
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, true, false>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        if(a < 0)
            return false;

        return static_cast<typename std::make_unsigned<LHS>::type>(a) > b;
    }
};

template <typename LHS, typename RHS>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::safe_greater_than<LHS, RHS, false, true>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static inline bool execute(LHS a, RHS b) noexcept {
        if(b < 0)
            return true;

        return a > static_cast<typename std::make_unsigned<RHS>::type>(b);
    }
};

template <typename Target, typename Source>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE deep::core::detail::adjust_integral_impl::source_type_property_getter
{
    typedef typename std::conditional<
                deep::core::detail::integral_traits<Source>::template may_be_less_than<Target>() && deep::core::detail::integral_traits<Source>::template may_be_greater_than<Target>(),
                deep::core::detail::adjust_integral_impl::source_type_property::can_be_less_and_greater,
                typename std::conditional<
                    deep::core::detail::integral_traits<Source>::template may_be_greater_than<Source>(),
                    deep::core::detail::adjust_integral_impl::source_type_property::can_be_greater,
                    typename std::conditional<
                        deep::core::detail::integral_traits<Source>::template may_be_less_than<Target>(),
                        deep::core::detail::adjust_integral_impl::source_type_property::can_be_less,
                        deep::core::detail::adjust_integral_impl::source_type_property::always_fit
                    >::type
                >::type
            >::type type;
};

template <typename Target, typename Source>
DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
inline Target deep::core::detail::adjust_integral_impl::execute(Source n, deep::core::detail::adjust_integral_impl::source_type_property::always_fit) noexcept
{
    return n;
}

template <typename Target, typename Source>
DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
inline Target deep::core::detail::adjust_integral_impl::execute(Source n, deep::core::detail::adjust_integral_impl::source_type_property::can_be_less) noexcept
{
    if(deep::core::detail::adjust_integral_impl::safe_less_than<Source, Target>::execute(n, std::numeric_limits<Target>::lowest()))
        return std::numeric_limits<Target>::lowest();

    return static_cast<Target>(n);
}

template <typename Target, typename Source>
DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
inline Target deep::core::detail::adjust_integral_impl::execute(Source n, deep::core::detail::adjust_integral_impl::source_type_property::can_be_greater) noexcept
{
    if(deep::core::detail::adjust_integral_impl::safe_greater_than<Source, Target>::execute(n, std::numeric_limits<Target>::max()))
        return std::numeric_limits<Target>::max();

    return static_cast<Target>(n);
}

template <typename Target, typename Source>
DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
inline Target deep::core::detail::adjust_integral_impl::execute(Source n, deep::core::detail::adjust_integral_impl::source_type_property::can_be_less_and_greater) noexcept
{
    if(deep::core::detail::adjust_integral_impl::safe_less_than<Source, Target>::execute(n, std::numeric_limits<Target>::lowest()))
        return std::numeric_limits<Target>::lowest();
    else if(deep::core::detail::adjust_integral_impl::safe_greater_than<Source, Target>::execute(n, std::numeric_limits<Target>::max()))
        return std::numeric_limits<Target>::max();

    return static_cast<Target>(n);
}

} /* detail */

template <typename Target, typename Source>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
inline typename std::enable_if<
                    std::is_integral<Target>::value &&
                    std::is_integral<Source>::value,
                    Target
                >::type adjust_integral(Source n) noexcept
{
    return deep::core::detail::adjust_integral_impl::execute<Target, Source>(n, typename deep::core::detail::adjust_integral_impl::source_type_property_getter<
                                                                                      Target,
                                                                                      Source
                                                                                  >::type());
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_ADJUST_INTEGRAL_HPP_INCLUDED */
