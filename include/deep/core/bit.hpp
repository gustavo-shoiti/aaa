#ifndef DEEP_CORE_BIT_HPP_INCLUDED
#define DEEP_CORE_BIT_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/type_traits.hpp"

#include <climits>

#if defined(DEEP_COMPILER_MSVC)
#include <intrin.h>
#endif

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

template <typename T> class ffs_impl;

#if defined(DEEP_COMPILER_MSVC)
template <>
class DEEPBASE_CORE_VISIBILITY_HIDDEN ffs_impl<unsigned long>
{
public:
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static inline bool run(std::size_t &index, U value) noexcept {
        unsigned long idx;

        if(_BitScanForward(&idx, static_cast<unsigned long>(value)) == 0)
            return false;

        index = idx;
        return true;
    }
};

template <>
class DEEPBASE_CORE_VISIBILITY_HIDDEN ffs_impl<unsigned long long>
{
public:
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static inline bool run(std::size_t &index, U value) noexcept {
        unsigned long idx;

#if defined(DEEP_PROCESSOR_X86)
        unsigned long half = static_cast<unsigned long>(static_cast<unsigned long long>(value) & 0xFFFFFFFF);

        if(_BitScanForward(&idx, half) == 0) {
            half = static_cast<unsigned long>((static_cast<unsigned long long>(value) >> 32) & 0xFFFFFFFF);

            if(_BitScanForward(&idx, half) == 0)
                return false;

            idx += 32;
        }

        index = idx;
        return true;
#else
        if(_BitScanForward64(&idx, static_cast<unsigned long long>(value)) == 0)
            return false;

        index = idx;
        return true;
#endif
    }
};
#else
template <>
class DEEPBASE_CORE_VISIBILITY_HIDDEN ffs_impl<int>
{
public:
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static inline bool run(std::size_t &index, U value) noexcept {
        const int idx = __builtin_ffs(value);

        if(idx < 1)
            return false;

        index = idx - 1;
        return true;
    }
};

template <>
class DEEPBASE_CORE_VISIBILITY_HIDDEN ffs_impl<long>
{
public:
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static inline bool run(std::size_t &index, U value) noexcept {
        const int idx = __builtin_ffsl(value);

        if(idx < 1)
            return false;

        index = idx - 1;
        return true;
    }
};

template <>
class DEEPBASE_CORE_VISIBILITY_HIDDEN ffs_impl<long long>
{
public:
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static inline bool run(std::size_t &index, U value) noexcept {
        const int idx = __builtin_ffsll(value);

        if(idx < 1)
            return false;

        index = idx - 1;
        return true;
    }
};
#endif

template <typename T>
using ffs_impl_for_type =

#if defined(DEEP_COMPILER_MSVC)
    std::conditional_t<
        (sizeof(T) <= sizeof(unsigned long)),
        deep::core::detail::ffs_impl<unsigned long>,
        deep::core::detail::ffs_impl<unsigned long long>
    >;
#else
    std::conditional_t<
        (sizeof(T) <= sizeof(int)),
        deep::core::detail::ffs_impl<int>,
        std::conditional_t<
            (sizeof(T) <= sizeof(long)),
            deep::core::detail::ffs_impl<long>,
            deep::core::detail::ffs_impl<long long>
        >
    >;
#endif

} /* detail */

template <typename T, std::size_t N>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE bit_sequence
{
    static_assert(N <= (sizeof(T) * CHAR_BIT), "T não consegue armazenar a quantidade de bits requisitada");

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bit_sequence() noexcept : value_(0) {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bit_sequence(T v) noexcept : value_(v) {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bit_sequence(bit_sequence &&) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bit_sequence(const bit_sequence &) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~bit_sequence() noexcept = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool find_first_set(std::size_t &index) const noexcept {
        std::size_t raw_index;
        bool is_nonzero = deep::core::detail::ffs_impl_for_type<T>::run(raw_index, this->value_);

        if(!is_nonzero)
            return false;

        if(raw_index >= N)
            return false;

        index = raw_index;
        return true;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bit_sequence &operator=(bit_sequence &&) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bit_sequence &operator=(const bit_sequence &) noexcept = default;

private:
    T value_;
};

namespace bit  {

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool find_first_set(std::size_t &index, T value) noexcept
{
    using normalized_type = deep::core::remove_cvref_t<T>;
    return deep::core::bit_sequence<normalized_type, sizeof(T) * CHAR_BIT>(value).find_first_set(index);
}

} /* bit */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_BIT_HPP_INCLUDED */
