#ifndef DEEP_CORE_TYPETRAITS_HPP_INCLUDED
#define DEEP_CORE_TYPETRAITS_HPP_INCLUDED

#include "deep/core/config.h"

#include <type_traits>
#include <utility>
#include <functional>

/*
* Antes do C++17 as "exception specifications" não faziam parte do tipo das funções.
* Isso torna impossível implementar algo 100% compatível com o std::is_nothrow_invocable[_r]
* no C++11 ou C++14.
*
* A macro abaixo pode ser descomentada para habilitar o deep::core::is_nothrow_invocable[_r]
* mais isso não é recomendável porque pode gerar incompatibilidade binária entre libs compiladas
* no C++17 (ou superior) e no C++14 (ou inferior).
*/
//#define DEEPBASE_CORE_ENABLE_NOTHROW_INVOCABLE

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

/*
* Você pode saber o motivo desse 'make_void' aqui: http://open-std.org/JTC1/SC22/WG21/docs/cwg_defects.html#1558
*/
template <typename... T>
struct make_void {
    using type = void;
};

} /* detail */

/* [C++17]: std::void_t */
template <typename... T>
using void_t = typename deep::core::detail::make_void<T...>::type;

/* [C++20]: std::remove_cvref */
template <typename T> struct remove_cvref {
    using type = std::remove_cv_t<std::remove_reference_t<T>>;
};

template <typename T>
using remove_cvref_t = typename deep::core::remove_cvref<T>::type;

/* [C++17]: std::conjunction */
template <typename...> struct conjunction;
template <> struct conjunction<> : std::true_type {};
template <typename B> struct conjunction<B> : B {};

template <typename B0, typename B1>
struct conjunction<B0, B1> : std::conditional_t<bool(B0::value), B1, B0>
{
};

template <typename B0, typename B1, typename B2, typename... BN>
struct conjunction<B0, B1, B2, BN...> : std::conditional_t<bool(B0::value), deep::core::conjunction<B1, B2, BN...>, B0>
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
struct disjunction<B0, B1, B2, BN...> : std::conditional_t<bool(B0::value), B0, deep::core::disjunction<B1, B2, BN...>>
{
};

/* [C++17]: std::negation */
template <typename B>
struct negation : std::conditional_t<bool(B::value), std::false_type, std::true_type>
{
};

namespace detail {

struct is_refereceable_impl
{
    struct dummy_t {};

    template <typename T> static T &test(int);
    template <typename T> static dummy_t test(...);
};

template <typename T>
struct is_refereceable : std::integral_constant<bool, !std::is_same<decltype(is_refereceable_impl::test<T>(0)), is_refereceable_impl::dummy_t>::value>
{
};

template <typename T> struct is_reference_wrapper : std::false_type {};
template <typename T> struct is_reference_wrapper<std::reference_wrapper<T>> : std::true_type {};

namespace swappable_adl_helper {

using std::swap;

template <typename T, typename U>
auto test_swap(T &&a, U &&b) noexcept(noexcept(swap(std::forward<T>(a), std::forward<U>(b)))) -> decltype(swap(std::forward<T>(a), std::forward<U>(b))) {
    return swap(std::forward<T>(a), std::forward<U>(b));
}

} /* swappable_adl_helper */

template <typename T, typename U, bool BothTypesAreVoid = std::is_void<T>::value && std::is_void<U>::value>
struct is_swappable_with_impl;

template <typename T, typename U>
struct is_swappable_with_impl<T, U, true> : std::false_type {};

template <typename T, typename U>
struct is_swappable_with_impl<T, U, false>
{
private:
    struct dummy_t {};

    template <typename L, typename R>
    static decltype(swappable_adl_helper::test_swap(std::declval<L>(), std::declval<R>())) test(int);

    template <typename, typename>
    static is_swappable_with_impl::dummy_t test(long);

    using swap_return_type_1 = decltype(is_swappable_with_impl::test<T, U>(0));
    using swap_return_type_2 = decltype(is_swappable_with_impl::test<U, T>(0));

public:
    static constexpr bool value = !std::is_same<is_swappable_with_impl::swap_return_type_1, is_swappable_with_impl::dummy_t>::value &&
                                  !std::is_same<is_swappable_with_impl::swap_return_type_2, is_swappable_with_impl::dummy_t>::value;
};

template <typename T, typename U, bool IsSwappable = deep::core::detail::is_swappable_with_impl<T, U>::value>
struct is_nothrow_swappable_with_impl;

template <typename T, typename U>
struct is_nothrow_swappable_with_impl<T, U, false> : std::false_type {};

template <typename T, typename U>
struct is_nothrow_swappable_with_impl<T, U, true> {
    static constexpr bool value = noexcept(swappable_adl_helper::test_swap(std::declval<T>(), std::declval<U>())) &&
                                  noexcept(swappable_adl_helper::test_swap(std::declval<U>(), std::declval<T>()));
};

/* Esta struct contém os detalhes de implementação da expressão INVOKE() definido no n4762 (item 19.14.3, paragrafo 1) */
template <typename Func>
struct invoke_traits_base
{
    using functor_type = Func;

    template <typename... Args>
    static constexpr std::enable_if_t<sizeof...(Args) == 0, bool> first_argument_is_a_reference_wrapper() noexcept {
        return false;
    }

    template <typename... Args>
    static constexpr std::enable_if_t<sizeof...(Args) != 0, bool> first_argument_is_a_reference_wrapper() noexcept {
        return deep::core::detail::is_reference_wrapper<deep::core::remove_cvref_t<std::tuple_element_t<0, std::tuple<Args...>>>>::value;
    }
};

template <typename Func>
struct invoke_traits_impl : deep::core::detail::invoke_traits_base<Func>
{
    template <typename...>
    static constexpr bool first_argument_can_be_used_as_an_object() noexcept {
        return false;
    }
};

template <typename MemberType, typename ClassType>
struct invoke_traits_impl<MemberType ClassType:: *> : deep::core::detail::invoke_traits_base<MemberType ClassType:: *>
{
    using class_type = ClassType;
    using member_type = MemberType;

    template <typename... Args>
    static constexpr std::enable_if_t<sizeof...(Args) == 0, bool> first_argument_can_be_used_as_an_object() noexcept {
        return false;
    }

    template <typename... Args>
    static constexpr std::enable_if_t<sizeof...(Args) != 0, bool> first_argument_can_be_used_as_an_object() noexcept {
        return std::is_base_of<invoke_traits_impl::class_type, std::remove_reference_t<std::tuple_element_t<0, std::tuple<Args...>>>>::value;
    }
};

template <typename Func>
struct invoke_traits : private deep::core::detail::invoke_traits_impl<std::decay_t<Func>>
{
private:
    using base_type = deep::core::detail::invoke_traits_impl<std::decay_t<Func>>;

public:
    using functor_type = typename base_type::functor_type;

    template <typename... Args>
    static constexpr bool satisfy_the_bullet_1() noexcept {
        return std::is_member_function_pointer<invoke_traits::functor_type>::value &&
               base_type::template first_argument_can_be_used_as_an_object<Args...>();
    }

    template <typename... Args>
    static constexpr bool satisfy_the_bullet_2() noexcept {
        return std::is_member_function_pointer<invoke_traits::functor_type>::value &&
               base_type::template first_argument_is_a_reference_wrapper<Args...>();
    }

    template <typename... Args>
    static constexpr bool satisfy_the_bullet_3() noexcept {
        return std::is_member_function_pointer<invoke_traits::functor_type>::value &&
               !invoke_traits::satisfy_the_bullet_1<Args...>() &&
               !invoke_traits::satisfy_the_bullet_2<Args...>();
    }

    template <typename... Args>
    static constexpr bool satisfy_the_bullet_4() noexcept {
        return sizeof...(Args) == 1 &&
               std::is_member_object_pointer<invoke_traits::functor_type>::value &&
               base_type::template first_argument_can_be_used_as_an_object<Args...>();
    }

    template <typename... Args>
    static constexpr bool satisfy_the_bullet_5() noexcept {
        return sizeof...(Args) == 0 &&
               std::is_member_object_pointer<invoke_traits::functor_type>::value &&
               base_type::template first_argument_is_a_reference_wrapper<Args...>();
    }

    template <typename... Args>
    static constexpr bool satisfy_the_bullet_6() noexcept {
        return sizeof...(Args) == 1 &&
               std::is_member_object_pointer<invoke_traits::functor_type>::value &&
               !invoke_traits::satisfy_the_bullet_4<Args...>() &&
               !invoke_traits::satisfy_the_bullet_5<Args...>();
    }

    template <typename... Args>
    static constexpr bool satisfy_the_bullet_7() noexcept {
        return !invoke_traits::satisfy_the_bullet_1<Args...>() &&
               !invoke_traits::satisfy_the_bullet_2<Args...>() &&
               !invoke_traits::satisfy_the_bullet_3<Args...>() &&
               !invoke_traits::satisfy_the_bullet_4<Args...>() &&
               !invoke_traits::satisfy_the_bullet_5<Args...>() &&
               !invoke_traits::satisfy_the_bullet_6<Args...>();
    }
};

struct invoke_impl
{
private:
    struct dummy_t {};
    struct any_t { any_t(...); };

public:
    template <typename... Args>
    static invoke_impl::dummy_t do_invoke(invoke_impl::any_t, Args&&...);

    template <typename... Args>
    static invoke_impl::dummy_t do_invoke_constexpr(invoke_impl::any_t, Args&&...);

#define DEEPBASE_GENERATE_INVOKE_BODY(...) \
    noexcept(noexcept(__VA_ARGS__)) -> decltype(__VA_ARGS__) \
    { \
        return __VA_ARGS__; \
    }

    template <
        typename Func,
        typename Class,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_1<Class &&, Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto do_invoke(Func &&f, Class &&obj, Args&&... a) DEEPBASE_GENERATE_INVOKE_BODY((std::forward<Class>(obj).*f)(std::forward<Args>(a)...))

    template <
        typename Func,
        typename Class,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_1<Class &&, Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto do_invoke_constexpr(Func &&f, Class &&obj, Args&&... a) DEEPBASE_GENERATE_INVOKE_BODY((std::forward<Class>(obj).*f)(std::forward<Args>(a)...))

    template <
        typename Func,
        typename Class,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_2<Class &&, Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto do_invoke(Func &&f, Class &&obj, Args&&... a) DEEPBASE_GENERATE_INVOKE_BODY((obj.get().*f)(std::forward<Args>(a)...))

    template <
        typename Func,
        typename Class,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_2<Class &&, Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto do_invoke_constexpr(Func &&f, Class &&obj, Args&&... a) DEEPBASE_GENERATE_INVOKE_BODY((obj.get().*f)(std::forward<Args>(a)...))

    template <
        typename Func,
        typename Class,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_3<Class &&, Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto do_invoke(Func &&f, Class &&obj, Args&&... a) DEEPBASE_GENERATE_INVOKE_BODY(((*std::forward<Class>(obj)).*f)(std::forward<Args>(a)...))

    template <
        typename Func,
        typename Class,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_3<Class &&, Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto do_invoke_constexpr(Func &&f, Class &&obj, Args&&... a) DEEPBASE_GENERATE_INVOKE_BODY(((*std::forward<Class>(obj)).*f)(std::forward<Args>(a)...))

    template <
        typename Func,
        typename Arg,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_4<Arg &&>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto do_invoke(Func &&f, Arg &&a) DEEPBASE_GENERATE_INVOKE_BODY(std::forward<Arg>(a).*f)

    template <
        typename Func,
        typename Arg,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_4<Arg &&>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto do_invoke_constexpr(Func &&f, Arg &&a) DEEPBASE_GENERATE_INVOKE_BODY(std::forward<Arg>(a).*f)

    template <
        typename Func,
        typename Arg,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_5<Arg &&>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto do_invoke(Func &&f, Arg &&a) DEEPBASE_GENERATE_INVOKE_BODY(a.get().*f)

    template <
        typename Func,
        typename Arg,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_5<Arg &&>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto do_invoke_constexpr(Func &&f, Arg &&a) DEEPBASE_GENERATE_INVOKE_BODY(a.get().*f)

    template <
        typename Func,
        typename Arg,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_6<Arg &&>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto do_invoke(Func &&f, Arg &&a) DEEPBASE_GENERATE_INVOKE_BODY((*std::forward<Arg>(a)).*f)

    template <
        typename Func,
        typename Arg,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_6<Arg &&>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto do_invoke_constexpr(Func &&f, Arg &&a) DEEPBASE_GENERATE_INVOKE_BODY((*std::forward<Arg>(a)).*f)

    template <
        typename Func,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_7<Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto do_invoke(Func &&f, Args &&... a) DEEPBASE_GENERATE_INVOKE_BODY(std::forward<Func>(f)(std::forward<Args>(a)...))

    template <
        typename Func,
        typename... Args,
        std::enable_if_t<deep::core::detail::invoke_traits<Func>::template satisfy_the_bullet_7<Args&&...>(), int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto do_invoke_constexpr(Func &&f, Args &&... a) DEEPBASE_GENERATE_INVOKE_BODY(std::forward<Func>(f)(std::forward<Args>(a)...))

#undef DEEPBASE_GENERATE_INVOKE_BODY

private:
    template <typename Result, typename Func, typename... Args> struct is_invocable_impl {
        using result_type = decltype(invoke_impl::do_invoke(std::declval<Func>(), std::declval<Args>()...));

        static constexpr bool value = !std::is_same<result_type, invoke_impl::dummy_t>::value &&
                                      (std::is_void<Result>::value || std::is_convertible<result_type, Result>::value);
    };


    template <typename Result, typename Func, typename... Args> struct is_nothrow_invocable_impl : private invoke_impl::is_invocable_impl<Result, Func, Args...>
    {
#if !defined(DEEPBASE_CORE_ENABLE_NOTHROW_INVOCABLE)
        static_assert(std::is_class<deep::core::remove_cvref_t<Func>>::value, "You can use this trait only with class types");
#endif

    private:
        using base_type = invoke_impl::is_invocable_impl<Result, Func, Args...>;

    public:
        using result_type = typename base_type::result_type;
        static constexpr bool value = base_type::value && noexcept(invoke_impl::do_invoke(std::declval<Func>(), std::declval<Args>()...));
    };

public:
    template <typename Result, typename Func, typename... Args>
    struct is_invocable : invoke_impl::is_invocable_impl<Result, Func, Args...> {};

    template <typename Result, typename Func, typename... Args>
    struct is_nothrow_invocable : invoke_impl::is_nothrow_invocable_impl<Result, Func, Args...> {};
};

template <bool IsInvocable, typename Func, typename... Args> struct invoke_result_impl;

template <typename Func, typename... Args> struct invoke_result_impl<false, Func, Args...> {};
template <typename Func, typename... Args> struct invoke_result_impl<true, Func, Args...> {
    using type = typename deep::core::detail::invoke_impl::is_invocable<void, Func, Args...>::result_type;
};

/*
* Isto foi necesário porque:
*   1) Antes do C++20, a std::underlying_type não possuia
*      comportamento definido (de propósito) para quando o tipo informado não
*      fosse um 'enum'.
*
*   2) O MSVC (denovo :D) continua tentando resolver muita coisa do template
*      quando não deveria porque ele não implementa 'two-phase dependent lookup'
*      corretamente (mesmo no visual studio 2017).
*/
template <typename T, bool IsEnum>
struct to_underlying_impl;

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE to_underlying_impl<T, true>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static constexpr auto run(T v) noexcept {
        return static_cast<std::underlying_type_t<T>>(v);
    }
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE to_underlying_impl<T, false>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static constexpr void run(T) noexcept {}
};

} /* detail */

/* [C++17]: std::is[_nothrow]_swappable[_with] */
template <typename T, typename U>
struct is_swappable_with : std::integral_constant<bool, deep::core::detail::is_swappable_with_impl<T, U>::value> {};

template <typename T, typename U>
struct is_nothrow_swappable_with : std::integral_constant<bool, deep::core::detail::is_nothrow_swappable_with_impl<T, U>::value> {};

template <typename T>
struct is_swappable : std::conditional_t<
                          deep::core::detail::is_refereceable<T>::value,
                          deep::core::is_swappable_with<
                              std::add_lvalue_reference_t<T>,
                              std::add_lvalue_reference_t<T>
                          >,
                          std::false_type
                      >
{
};

template <typename T>
struct is_nothrow_swappable : std::conditional_t<
                                  deep::core::detail::is_refereceable<T>::value,
                                  deep::core::is_nothrow_swappable_with<
                                      std::add_lvalue_reference_t<T>,
                                      std::add_lvalue_reference_t<T>
                                  >,
                                  std::false_type
                              >
{
};

/* [C++17]: std::is_invocable */
template <typename Func, typename... Args>
struct is_invocable : std::integral_constant<bool, deep::core::detail::invoke_impl::is_invocable<void, Func, Args...>::value> {};

/* [C++17]: std::is_invocable_r */
template <typename Result, typename Func, typename... Args>
struct is_invocable_r : std::integral_constant<bool, deep::core::detail::invoke_impl::is_invocable<Result, Func, Args...>::value> {};

/* [C++17]: std::is_nothrow_invocable */
template <typename Func, typename... Args>
struct is_nothrow_invocable : std::integral_constant<bool, deep::core::detail::invoke_impl::is_nothrow_invocable<void, Func, Args...>::value> {};

/* [C++17]: std::is_nothrow_invocable_r */
template <typename Result, typename Func, typename... Args>
struct is_nothrow_invocable_r : std::integral_constant<bool, deep::core::detail::invoke_impl::is_nothrow_invocable<Result, Func, Args...>::value> {};

/* [C++17]: std::invoke_result */
template <typename Func, typename... Args>
struct invoke_result : deep::core::detail::invoke_result_impl<deep::core::is_invocable<Func, Args...>::value, Func, Args...> {};

template <typename Func, typename... Args>
using invoke_result_t = typename deep::core::invoke_result<Func, Args...>::type;

/* [C++23]: std::to_underlying (http://wg21.link/p1682r1) */
template <typename T, std::enable_if_t<std::is_enum<T>::value, int> = 0>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto to_underlying(T v) noexcept
{
    return deep::core::detail::to_underlying_impl<T, std::is_enum<T>::value>::run(v);
}

/* [Library Fundamentals v2]: std::experimental::is_detected and friends */
namespace detail {

template <typename Default, typename Dummy, template <class...> class Op, typename... Args>
struct detector {
    using type = Default;
    using value_t = std::false_type;
};

template <typename Default, template <class...> class Op, typename... Args>
struct detector<Default, deep::core::void_t<Op<Args...>>, Op, Args...>
{
    using type = Op<Args...>;
    using value_t = std::true_type;
};

} /* detail */

struct nonesuch
{
    nonesuch(const nonesuch &) = delete;
    ~nonesuch() = delete;

    nonesuch &operator=(const nonesuch &) = delete;
};

template <template <class...> class Op, typename... Args>
using is_detected = typename deep::core::detail::detector<deep::core::nonesuch, void, Op, Args...>::value_t;

template <template <class...> class Op, typename... Args>
using detected_t = typename deep::core::detail::detector<deep::core::nonesuch, void, Op, Args...>::type;

template <typename Default, template <class...> class Op, typename... Args>
using detected_or = typename deep::core::detail::detector<Default, void, Op, Args...>::type;

/* [P2098R0 (C++23)]: std::is_specialization_of */
template <typename T, template <class...> class Primary>
struct is_specialization_of : std::false_type {};

template <template <class...> class Primary, typename... Args>
struct is_specialization_of<Primary<Args...>, Primary> : std::true_type {};

/* [C++20]: std::type_identity */
template <typename T>
struct type_identity {
    using type = T;
};

template <typename T>
using type_identity_t = typename deep::core::type_identity<T>::type;

/* [C++20]: std::is_nothrow_convertible */
namespace detail {

template <typename To, typename From>
void nothrow_convertible_test(From) noexcept;

template <
    typename From,
    typename To,
    bool IsVoid = std::is_void<From>::value && std::is_void<To>::value,
    bool IsConvertible = std::is_convertible<From, To>::value
> struct is_nothrow_convertible_impl;

template <typename From, typename To, bool IsVoid>
struct is_nothrow_convertible_impl<From, To, IsVoid, false> : std::false_type
{
};

template <typename From, typename To>
struct is_nothrow_convertible_impl<From, To, true, true> : std::true_type
{
};

template <typename From, typename To>
struct is_nothrow_convertible_impl<From, To, false, true>
    : std::integral_constant<bool, noexcept(deep::core::detail::nothrow_convertible_test<To>(std::declval<From>()))>
{
};

} /* detail */

template <typename From, typename To>
struct is_nothrow_convertible : deep::core::detail::is_nothrow_convertible_impl<From, To>
{
};

/*
* A partir desse ponto estão as definições dos 'traits' adicionais que (ao menos no
* momento da implementação) não estão implementados no C++ std.
*/
namespace detail {

template <typename T>
struct is_char_impl : deep::core::disjunction<
                          std::is_same<T, char>,
                          std::is_same<T, wchar_t>,
//#if defined(__cpp_char8_t) && __cpp_char8_t >= 201811L
//                          std::is_same<T, char8_t>,
//#endif
                          std::is_same<T, char16_t>,
                          std::is_same<T, char32_t>
                      >
{
};

} /* detail */

template <typename T>
struct is_char : deep::core::detail::is_char_impl<std::remove_cv_t<T>> {};

template <typename To, typename From>
struct copy_cvref
{
private:
    using UnrefFrom = std::remove_reference_t<From>;

    using U1 = std::conditional_t<std::is_const<UnrefFrom>::value, std::add_const_t<To>, To>;
    using U2 = std::conditional_t<std::is_volatile<UnrefFrom>::value, std::add_volatile_t<U1>, U1>;
    using U3 = std::conditional_t<std::is_lvalue_reference<From>::value, std::add_lvalue_reference_t<U2>, U2>;
    using U4 = std::conditional_t<std::is_rvalue_reference<From>::value, std::add_rvalue_reference_t<U3>, U3>;

public:
    using type = U4;
};

template <typename To, typename From>
using copy_cvref_t = typename deep::core::copy_cvref<To, From>::type;

/*** por favor, faça backport dos type_traits antes deste bloco ***/

/* [???]: não está disponível em nenhuma versão c++ */
/* antes de dar merge, descidir onde isso deve ficar */
template <typename...>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE type_pack
{
};

namespace detail {

template <typename TypePack, typename OptionPack>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_available_impl;

template <typename TypePack>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_available_impl<TypePack, type_pack<>> : std::false_type
{
};

template <typename TypePack, typename FirstOption, typename... AvailableTypes>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_available_impl<TypePack, type_pack<FirstOption, AvailableTypes...>> : is_available_impl<TypePack, type_pack<AvailableTypes...>>
{
};

template <typename TypePack, typename... AvailableOption>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_available_impl<TypePack, type_pack<TypePack, AvailableOption...>> : std::true_type
{
};

} /* detail */

template <typename TypePack, typename... AvailableTypes>
using is_available = detail::is_available_impl<TypePack, AvailableTypes...>;

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_TYPETRAITS_HPP_INCLUDED */
