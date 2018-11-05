#ifndef DEEP_CORE_INTEGERSEQUENCE_HPP_INCLUDED
#define DEEP_CORE_INTEGERSEQUENCE_HPP_INCLUDED

#include "deep/core/detail/config.hpp"

#include <cstddef>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename T, T... N> struct integer_sequence {
    using value_type = T;

    static constexpr std::size_t size() noexcept {
        return sizeof...(N);
    }
};

template <std::size_t... N>
using index_sequence = deep::core::integer_sequence<std::size_t, N...>;

namespace detail {

template <typename T, typename S, T... E> struct merge_integer_sequence;

template <typename T, T... N, T... E> struct merge_integer_sequence<T, deep::core::integer_sequence<T, N...>, E...> {
    using type = deep::core::integer_sequence<T, N..., sizeof...(N) + N..., 2 * sizeof...(N) + N...,
                                                                            3 * sizeof...(N) + N...,
                                                                            4 * sizeof...(N) + N...,
                                                                            5 * sizeof...(N) + N...,
                                                                            6 * sizeof...(N) + N...,
                                                                            7 * sizeof...(N) + N...,
                                                                            E...>;
};

template <typename T, std::size_t U> struct integer_sequence_builder;

template <typename T, std::size_t N> struct make_integer_sequence_impl : integer_sequence_builder<T, N % 8>::template run<N> {};

template <typename T> struct make_integer_sequence_impl<T, 0> { using type = deep::core::integer_sequence<T>; };
template <typename T> struct make_integer_sequence_impl<T, 1> { using type = deep::core::integer_sequence<T, 0>; };
template <typename T> struct make_integer_sequence_impl<T, 2> { using type = deep::core::integer_sequence<T, 0, 1>; };
template <typename T> struct make_integer_sequence_impl<T, 3> { using type = deep::core::integer_sequence<T, 0, 1, 2>; };
template <typename T> struct make_integer_sequence_impl<T, 4> { using type = deep::core::integer_sequence<T, 0, 1, 2, 3>; };
template <typename T> struct make_integer_sequence_impl<T, 5> { using type = deep::core::integer_sequence<T, 0, 1, 2, 3, 4>; };
template <typename T> struct make_integer_sequence_impl<T, 6> { using type = deep::core::integer_sequence<T, 0, 1, 2, 3, 4, 5>; };
template <typename T> struct make_integer_sequence_impl<T, 7> { using type = deep::core::integer_sequence<T, 0, 1, 2, 3, 4, 5, 6>; };

template <typename T> struct integer_sequence_builder<T, 0> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type> {};
};

template <typename T> struct integer_sequence_builder<T, 1> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type, N - 1> {};
};

template <typename T> struct integer_sequence_builder<T, 2> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type, N - 2,
                                                                                                                                                       N - 1> {};
};

template <typename T> struct integer_sequence_builder<T, 3> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type, N - 3,
                                                                                                                                                       N - 2,
                                                                                                                                                       N - 1> {};
};

template <typename T> struct integer_sequence_builder<T, 4> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type, N - 4,
                                                                                                                                                       N - 3,
                                                                                                                                                       N - 2,
                                                                                                                                                       N - 1> {};
};

template <typename T> struct integer_sequence_builder<T, 5> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type, N - 5,
                                                                                                                                                       N - 4,
                                                                                                                                                       N - 3,
                                                                                                                                                       N - 2,
                                                                                                                                                       N - 1> {};
};

template <typename T> struct integer_sequence_builder<T, 6> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type, N - 6,
                                                                                                                                                       N - 5,
                                                                                                                                                       N - 4,
                                                                                                                                                       N - 3,
                                                                                                                                                       N - 2,
                                                                                                                                                       N - 1> {};
};

template <typename T> struct integer_sequence_builder<T, 7> {
    template <T N> struct run : deep::core::detail::merge_integer_sequence<T, typename deep::core::detail::make_integer_sequence_impl<T, N / 8>::type, N - 7,
                                                                                                                                                       N - 6,
                                                                                                                                                       N - 5,
                                                                                                                                                       N - 4,
                                                                                                                                                       N - 3,
                                                                                                                                                       N - 2,
                                                                                                                                                       N - 1> {};
};

} /* detail */

template <typename T, T N>
using make_integer_sequence = typename deep::core::detail::make_integer_sequence_impl<T, N>;

template <std::size_t N>
using make_index_sequence = typename deep::core::make_integer_sequence<std::size_t, N>;

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_INTEGERSEQUENCE_HPP_INCLUDED */
