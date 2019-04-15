#ifndef DEEP_CORE_BIT_HPP_INCLUDED
#define DEEP_CORE_BIT_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <type_traits>

#if defined(DEEP_COMPILER_MSVC)
#include <intrin.h>
#endif

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace bit  {
namespace detail {

template <typename T, std::size_t Size>
struct argument {
    T value_;
};

struct first_set_finder
{
public:
    template <typename T, std::size_t S>
    static bool find(std::size_t &index, deep::core::bit::detail::argument<T, S> arg) noexcept {
        constexpr std::size_t new_size = S < 32 ? 32 : ( S < 64 ? 64 : S );

        return first_set_finder::find_impl(index, deep::core::bit::detail::argument<T, new_size>{arg.value_});
    }

private:
#if defined(DEEP_COMPILER_MSVC)
    template <typename T>
    static bool find_impl(std::size_t &index, deep::core::bit::detail::argument<T, 32> arg) noexcept {
        unsigned long idx;

        if(_BitScanForward(&idx, arg.value_) == 0)
            return false;

        index = idx;
        return true;
    }

    template <typename T>
    static bool find_impl(std::size_t &index, deep::core::bit::detail::argument<T, 64> arg) noexcept {
        unsigned long idx;

#if defined(DEEP_PROCESSOR_X86)
        unsigned long half = static_cast<unsigned long>(static_cast<unsigned long long>(arg.value_) & 0xFFFFFFFF);

        if(_BitScanForward(&idx, half) == 0) {
            half = static_cast<unsigned long>((static_cast<unsigned long long>(arg.value_) >> 32) & 0xFFFFFFFF);

            if(_BitScanForward(&idx, half) == 0)
                return false;

            idx += 32;
        }

        index = idx;
        return true;
#else
        if(_BitScanForward64(&idx, arg.value_) == 0)
            return false;

        index = idx;
        return true;
#endif
    }
#else
    #error Implementar para este compilador
#endif
};

} /* detail */

//template <typename T>
//std::size_t count_leading_zeros(T value);
//
//template <typename T>
//std::size_t count_trailing_zeros(T value);

template <typename T>
inline bool find_first_set(std::size_t &index, T value) noexcept
{
    return deep::core::bit::detail::first_set_finder::find(index, deep::core::bit::detail::argument<T, sizeof(T) * CHAR_BIT>{value});
}

//template <typename T>
//bool find_last_set(std::size_t *index, T value);

} /* bit */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_BIT_HPP_INCLUDED */
