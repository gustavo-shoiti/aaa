#ifndef DEEP_CORE_FLAGS_HPP_INCLUDED
#define DEEP_CORE_FLAGS_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <type_traits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename E> struct is_flag : std::false_type {};

template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE flags
{
    static_assert(std::is_enum<E>::value && deep::core::is_flag<E>::value, "Flags is not enabled for this type");

public:
    typedef E enum_type;
    typedef typename std::underlying_type<E>::type integral_type;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags() noexcept : m_value{0} {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags(E e) noexcept : m_value{static_cast<integral_type>(e)} {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS flags(flags &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS flags(const flags &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~flags() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr integral_type value() const noexcept {
        return m_value;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS flags &operator=(flags &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS flags &operator=(const flags &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags &operator=(E e) noexcept {
        m_value = static_cast<integral_type>(e);
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags &operator&=(const flags &other) noexcept {
        m_value &= other.m_value;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags &operator|=(const flags &other) noexcept {
        m_value |= other.m_value;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags &operator^=(const flags &other) noexcept {
        m_value ^= other.m_value;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS explicit inline constexpr operator bool() const noexcept {
        return m_value != 0;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr bool operator==(const flags &other) const noexcept {
        return m_value == other.m_value;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr bool operator!=(const flags &other) const noexcept {
        return !(*this == other);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags operator~() const noexcept {
        return flags{~m_value};
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags operator&(const flags &other) const noexcept {
        return flags{static_cast<integral_type>(m_value & other.m_value)};
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags operator|(const flags &other) const noexcept {
        return flags{static_cast<integral_type>(m_value | other.m_value)};
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline constexpr flags operator^(const flags &other) const noexcept {
        return flags{static_cast<integral_type>(m_value ^ other.m_value)};
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS explicit inline constexpr flags(integral_type n) noexcept : m_value{n} {}

    typename std::underlying_type<E>::type m_value;
};

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::flags<E> make_flags(E e) noexcept
{
    return deep::core::flags<E>{e};
}

namespace detail {

template <typename T, typename R = deep::core::flags<T>>
using enable_flags_operator = typename std::enable_if<std::is_enum<T>::value && deep::core::is_flag<T>::value, R>::type;

} /* detail */

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E, bool> operator==(E a, const deep::core::flags<E> &b) noexcept
{
    return deep::core::flags<E>{a} == b;
}

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E, bool> operator!=(E a, const deep::core::flags<E> &b) noexcept
{
    return deep::core::flags<E>{a} != b;
}

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E> operator&(E a, const deep::core::flags<E> &b) noexcept
{
    return deep::core::flags<E>{a} & b;
}

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E> operator|(E a, const deep::core::flags<E> &b) noexcept
{
    return deep::core::flags<E>{a} | b;
}

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E> operator^(E a, const deep::core::flags<E> &b) noexcept
{
    return deep::core::flags<E>{a} ^ b;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* core */

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E> operator~(E e) noexcept
{
    return ~deep::core::flags<E>{e};
}

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E> operator&(E a, E b) noexcept
{
    return deep::core::flags<E>{a} & deep::core::flags<E>{b};
}

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E> operator|(E a, E b) noexcept
{
    return deep::core::flags<E>{a} | deep::core::flags<E>{b};
}

template <typename E>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::detail::enable_flags_operator<E> operator^(E a, E b) noexcept
{
    return deep::core::flags<E>{a} ^ deep::core::flags<E>{b};
}

#endif /* DEEP_CORE_FLAGS_HPP_INCLUDED */
