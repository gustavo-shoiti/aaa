#ifndef __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED
#define __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <type_traits>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace detail {

/*
* Este é um tipo que pode ser utilizado para indicar quase qualquer
* coisa internamente na deepfw. Ele facilita muito, por exemplo, a implementação
* de SFINAE.
*/
struct dummy_type {
    dummy_type() = delete;
    dummy_type(dummy_type &&) = delete;
    dummy_type(const dummy_type &) = delete;
    ~dummy_type() = delete;

    dummy_type &operator=(dummy_type &&) = delete;
    dummy_type &operator=(const dummy_type &) = delete;
};

/*
* Este tipo serve de "placeholder" para implementações internas quando existir algum
* parametro que pode receber qualquer tipo e, por algum motivo, não seja possível
* utilizar algo relacionado a template no lugar.
*/
struct any_type {
    any_type(...);
};

} /* detail */

/* [C++17]: std::conjunction */
template <typename...> struct conjunction;
template <> struct conjunction<> : std::true_type {};
template <typename B> struct conjunction<B> : B {};

template <typename B0, typename B1>
struct conjunction<B0, B1> : std::conditional_t<bool(B0::value), B1, B0>
{
};

template <typename B0, typename B1, typename B2, typename... BN>
struct conjunction<B0, B1, B2, BN...> : std::conditional_t<bool(B0::value), deepfw::core::conjunction<B1, B2, BN...>, B0>
{
};

/* [C++17]: std::disjunction */
template <typename...> struct disjunction;
template <> struct disjunction<> : std::false_type {};
template <typename B> struct disjunction<B> : B {};

template <typename B0, typename B1>
struct disjunction<B0, B1> : std::conditional_t<bool(B0::value), B0, B1>
{
};

template <typename B0, typename B1, typename B2, typename... BN>
struct disjunction<B0, B1, B2, BN...> : std::conditional_t<bool(B0::value), B0, deepfw::core::disjunction<B1, B2, BN...>>
{
};

/* [C++17]: std::negation */
template <typename B>
struct negation : std::conditional_t<bool(B::value), std::false_type, std::true_type>
{
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED */
