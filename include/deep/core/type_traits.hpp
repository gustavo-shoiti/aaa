#ifndef DEEP_CORE_TYPETRAITS_HPP_INCLUDED
#define DEEP_CORE_TYPETRAITS_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <type_traits>
#include <utility>
#include <functional>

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

/* [C++20]: std::type_identity */
template <typename T> struct type_identity {
    using type = T;
};

/* [C++20]: std::type_identity_t */
template <typename T>
using type_identity_t = typename deep::core::type_identity<T>::type;

/* [C++20]: std::is_bounded_array */
template <typename T>
struct is_bounded_array : std::false_type {};

template <typename T, std::size_t N>
struct is_bounded_array<T[N]> : std::true_type {};

/* [C++20]: std::is_unbounded_array */
template <typename T>
struct is_unbounded_array : std::false_type {};

template <typename T>
struct is_unbounded_array<T[]> : std::true_type {};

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
    static decltype(swap(std::declval<L>(), std::declval<R>())) test(int);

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
    static constexpr bool value = noexcept(swap(std::declval<T>(), std::declval<U>())) &&
                                  noexcept(swap(std::declval<U>(), std::declval<T>()));
};

/* A implementação do INVOKE() foi feita baseada no n4800 (itens 19.15.6, 19.14.3 e 19.14.4) */
namespace invoke_impl {

template <typename T>
struct class_of_member_pointer {};

template <typename MemberType, typename MemberClass>
struct class_of_member_pointer<MemberType MemberClass::*> {
    using type = MemberClass;
};

template <typename T>
using class_of_member_pointer_t = typename deep::core::detail::invoke_impl::class_of_member_pointer<T>::type;

/* Paragraph 1, bullet 1 */
template <typename Func, typename FirstArgument, bool IsMemberFunction = std::is_member_function_pointer<Func>::value>
struct satisfy_the_bullet_1_impl;

template <typename Func, typename FirstArgument>
struct satisfy_the_bullet_1_impl<Func, FirstArgument, false> : std::false_type {};

template <typename MemberFunction, typename FirstArgument>
struct satisfy_the_bullet_1_impl<MemberFunction, FirstArgument, true>
    : std::is_base_of<deep::core::detail::invoke_impl::class_of_member_pointer_t<MemberFunction>, std::remove_reference_t<FirstArgument>>
{
};

template <typename... T>
struct satisfy_the_bullet_1 : std::false_type {};

template <typename Func, typename FirstArgument, typename... Args>
struct satisfy_the_bullet_1<Func, FirstArgument, Args...>
    : deep::core::detail::invoke_impl::satisfy_the_bullet_1_impl<Func, FirstArgument>
{
};

/* Paragraph 1, bullet 2 */
template <typename... T>
struct satisfy_the_bullet_2 : std::false_type {};

template <typename Func, typename FirstArgument, typename... Args>
struct satisfy_the_bullet_2<Func, FirstArgument, Args...> : deep::core::conjunction<
                                                                std::is_member_function_pointer<Func>,
                                                                deep::core::detail::is_reference_wrapper<deep::core::remove_cvref_t<FirstArgument>>
                                                            >
{
};

/* Paragraph 1, bullet 3 */
template <typename... T>
struct satisfy_the_bullet_3 : std::false_type {};

template <typename Func, typename FirstArgument, typename... Args>
struct satisfy_the_bullet_3<Func, FirstArgument, Args...> : deep::core::conjunction<
                                                                std::is_member_function_pointer<Func>,
                                                                deep::core::negation<
                                                                    deep::core::disjunction<
                                                                        deep::core::detail::invoke_impl::satisfy_the_bullet_1<Func, FirstArgument, Args...>,
                                                                        deep::core::detail::invoke_impl::satisfy_the_bullet_2<Func, FirstArgument, Args...>
                                                                    >
                                                                >
                                                            >
{
};

/* Paragraph 1, bullet 4 */
template <typename Func, typename Argument, bool IsMemberFunction = std::is_member_object_pointer<Func>::value>
struct satisfy_the_bullet_4_impl;

template <typename Func, typename Argument>
struct satisfy_the_bullet_4_impl<Func, Argument, false> : std::false_type {};

template <typename DataMember, typename Argument>
struct satisfy_the_bullet_4_impl<DataMember, Argument, true>
    : std::is_base_of<deep::core::detail::invoke_impl::class_of_member_pointer_t<DataMember>, std::remove_reference_t<Argument>>
{
};

template <typename... T>
struct satisfy_the_bullet_4 : std::false_type {};

template <typename Func, typename Argument>
struct satisfy_the_bullet_4<Func, Argument>
    : deep::core::detail::invoke_impl::satisfy_the_bullet_4_impl<Func, Argument>
{
};

/* Paragraph 1, bullet 5 */
template <typename... T>
struct satisfy_the_bullet_5 : std::false_type {};

template <typename Func, typename Argument>
struct satisfy_the_bullet_5<Func, Argument> : deep::core::conjunction<
                                                  std::is_member_object_pointer<Func>,
                                                  deep::core::detail::is_reference_wrapper<deep::core::remove_cvref_t<Argument>>
                                              >
{
};

/* Paragraph 1, bullet 6 */
template <typename... T>
struct satisfy_the_bullet_6 : std::false_type {};

template <typename Func, typename Argument>
struct satisfy_the_bullet_6<Func, Argument> : deep::core::conjunction<
                                                  std::is_member_object_pointer<Func>,
                                                  deep::core::negation<
                                                      deep::core::disjunction<
                                                          deep::core::detail::invoke_impl::satisfy_the_bullet_4<Func, Argument>,
                                                          deep::core::detail::invoke_impl::satisfy_the_bullet_5<Func, Argument>
                                                      >
                                                  >
                                              >
{
};

/* Paragraph 1, bullet 7 */
template <typename... T>
struct satisfy_the_bullet_7 : deep::core::negation<
                                  deep::core::disjunction<
                                      deep::core::detail::invoke_impl::satisfy_the_bullet_1<T...>,
                                      deep::core::detail::invoke_impl::satisfy_the_bullet_2<T...>,
                                      deep::core::detail::invoke_impl::satisfy_the_bullet_3<T...>,
                                      deep::core::detail::invoke_impl::satisfy_the_bullet_4<T...>,
                                      deep::core::detail::invoke_impl::satisfy_the_bullet_5<T...>,
                                      deep::core::detail::invoke_impl::satisfy_the_bullet_6<T...>
                                  >
                              >
{
};

/*
* Considere o código abaixo:
*
*     struct S {
*         void f() const &;
*     };
*
*     auto f_ptr = &S::f;
*
*     S().f();         // 1
*     (S().*f_ptr)();  // 2
*
* Desde que passou a ser possível qualificar as funções membro com referencias a linha
* '1' é válida, porém, a linha '2' passou a ser permitida somente no C++20 (proposta
* feita no documento [P0704](wg21.link/p0704)).
*
* Acontece que o MSVC permite o comportamento da linha '2' em qualquer versão do C++
* fazendo com que haja uma diferença de comportamento no deep::core::invoke() (e
* std::invoke()) entre este e os demais compiladores (testado no GCC e Clang).
*
* Para corrigir esta incompatibilidade foi decidido que este comportamento vai ser desabilitado
* no MSVC caso a versão do C++ requisitada não seja a 20 ou superior.
*/
#if (!defined(DEEP_COMPILER_MSVC) && __cplusplus > 201703L) || (defined(DEEP_COMPILER_MSVC) && _MSVC_LANG > 201703L)
template <typename MemberFunction, typename Object>
struct disable_p0704_behaviour : std::false_type {};
#else
template <typename MemberFunction, typename Object>
struct disable_p0704_behaviour : std::false_type {};

template <typename MemberReturn, typename MemberClass, typename... MemberArgs, typename Object>
struct disable_p0704_behaviour<MemberReturn (MemberClass::*)(MemberArgs...) const &, Object>
    : deep::core::negation<std::is_lvalue_reference<Object>>
{
};

#if (!defined(DEEP_COMPILER_MSVC) && __cplusplus >= 201703L) || (defined(DEEP_COMPILER_MSVC) && _MSVC_LANG >= 201703L)
template <typename MemberReturn, typename MemberClass, typename... MemberArgs, typename Object>
struct disable_p0704_behaviour<MemberReturn (MemberClass::*)(MemberArgs...) const & noexcept, Object>
    : deep::core::negation<std::is_lvalue_reference<Object>>
{
};
#endif
#endif

struct dummy_t {};
struct any_t { any_t(...); };

template <typename... Args>
deep::core::detail::invoke_impl::dummy_t do_invoke(deep::core::detail::invoke_impl::any_t, Args &&...);

template <typename... Args>
deep::core::detail::invoke_impl::dummy_t do_invoke_constexpr(deep::core::detail::invoke_impl::any_t, Args &&...);

#define DEEPBASE_CORE_GENERATE_INVOKE(...) \
    noexcept(noexcept(__VA_ARGS__)) -> decltype(__VA_ARGS__) \
    { \
        return __VA_ARGS__; \
    }

template <
    typename MemberFunction,
    typename Class,
    typename... Args,
    std::enable_if_t<
        deep::core::detail::invoke_impl::satisfy_the_bullet_1<MemberFunction, Class, Args...>::value &&
        !deep::core::detail::invoke_impl::disable_p0704_behaviour<MemberFunction, Class>::value,
        int
    > = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto do_invoke(MemberFunction &&mf, Class &&obj, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE((std::forward<Class>(obj).*mf)(std::forward<Args>(a)...))

template <
    typename MemberFunction,
    typename Class,
    typename... Args,
    std::enable_if_t<
        deep::core::detail::invoke_impl::satisfy_the_bullet_1<MemberFunction, Class, Args...>::value &&
        !deep::core::detail::invoke_impl::disable_p0704_behaviour<MemberFunction, Class>::value,
        int
    > = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto do_invoke_constexpr(MemberFunction &&mf, Class &&obj, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE((std::forward<Class>(obj).*mf)(std::forward<Args>(a)...))

template <
    typename MemberFunction,
    typename ReferenceWrapper,
    typename... Args,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_2<MemberFunction, ReferenceWrapper, Args...>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto do_invoke(MemberFunction &&mf, ReferenceWrapper &&r, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE((r.get().*mf)(std::forward<Args>(a)...))

template <
    typename MemberFunction,
    typename ReferenceWrapper,
    typename... Args,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_2<MemberFunction, ReferenceWrapper, Args...>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto do_invoke_constexpr(MemberFunction &&mf, ReferenceWrapper &&r, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE((r.get().*mf)(std::forward<Args>(a)...))

template <
    typename MemberFunction,
    typename Class,
    typename... Args,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_3<MemberFunction, Class, Args...>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto do_invoke(MemberFunction &&mf, Class &&obj, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE(((*obj).*mf)(std::forward<Args>(a)...))

template <
    typename MemberFunction,
    typename Class,
    typename... Args,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_3<MemberFunction, Class, Args...>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto do_invoke_constexpr(MemberFunction &&mf, Class &&obj, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE(((*obj).*mf)(std::forward<Args>(a)...))

template <
    typename DataMember,
    typename Class,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_4<DataMember, Class>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto do_invoke(DataMember &&dm, Class &&obj)
      DEEPBASE_CORE_GENERATE_INVOKE(std::forward<Class>(obj).*dm)

template <
    typename DataMember,
    typename Class,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_4<DataMember, Class>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto do_invoke_constexpr(DataMember &&dm, Class &&obj)
      DEEPBASE_CORE_GENERATE_INVOKE(std::forward<Class>(obj).*dm)

template <
    typename DataMember,
    typename ReferenceWrapper,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_5<DataMember, ReferenceWrapper>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto do_invoke(DataMember &&dm, ReferenceWrapper &&r)
      DEEPBASE_CORE_GENERATE_INVOKE(r.get().*dm)

template <
    typename DataMember,
    typename ReferenceWrapper,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_5<DataMember, ReferenceWrapper>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto do_invoke_constexpr(DataMember &&dm, ReferenceWrapper &&r)
      DEEPBASE_CORE_GENERATE_INVOKE(r.get().*dm)

template <
    typename DataMember,
    typename Class,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_6<DataMember, Class>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto do_invoke(DataMember &&dm, Class &&obj)
      DEEPBASE_CORE_GENERATE_INVOKE((*obj).*dm)

template <
    typename DataMember,
    typename Class,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_6<DataMember, Class>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto do_invoke_constexpr(DataMember &&dm, Class &&obj)
      DEEPBASE_CORE_GENERATE_INVOKE((*obj).*dm)

template <
    typename Func,
    typename... Args,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_7<Func, Args...>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto do_invoke(Func &&f, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE(std::forward<Func>(f)(std::forward<Args>(a)...))

template <
    typename Func,
    typename... Args,
    std::enable_if_t<deep::core::detail::invoke_impl::satisfy_the_bullet_7<Func, Args...>::value, int> = 0
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto do_invoke_constexpr(Func &&f, Args &&... a)
      DEEPBASE_CORE_GENERATE_INVOKE(std::forward<Func>(f)(std::forward<Args>(a)...))

#undef DEEPBASE_CORE_GENERATE_INVOKE

template <typename DetectedReturn, typename RequiredReturn, typename Func, typename... Args>
struct invocable_properties
{
    using detected_return_type = DetectedReturn;

    static constexpr bool is_invocable = deep::core::disjunction<
                                             std::is_void<RequiredReturn>,
                                             std::is_convertible<DetectedReturn, RequiredReturn>
                                         >::value;
};

template <typename RequiredReturn, typename Func, typename... Args>
struct invocable_properties<deep::core::detail::invoke_impl::dummy_t, RequiredReturn, Func, Args...>
{
    static constexpr bool is_invocable = false;
};

/* FIXME: Implementar verificação se os tipos são: "...complete types, cv void, or arrays of unknown bound" */
template <typename RequiredReturn, typename Func, typename... Args>
using invocable_properties_t = deep::core::detail::invoke_impl::invocable_properties<
                                   decltype(deep::core::detail::invoke_impl::do_invoke(std::declval<Func>(), std::declval<Args>()...)),
                                   RequiredReturn,
                                   Func,
                                   Args...
                               >;


template <bool IsInvocable, typename Func, typename... Args>
struct invoke_result_impl;

template <typename Func, typename... Args>
struct invoke_result_impl<false, Func, Args...> {};

template <typename Func, typename... Args>
struct invoke_result_impl<true, Func, Args...> {
    using type = typename deep::core::detail::invoke_impl::invocable_properties_t<void, Func, Args...>::detected_return_type;
};

} /* invoke_impl */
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
struct is_invocable : std::integral_constant<
                          bool,
                          deep::core::detail::invoke_impl::invocable_properties_t<
                              void,
                              Func,
                              Args...
                          >::is_invocable
                      >
{
};

/* [C++17]: std::is_invocable_r */
template <typename R, typename Func, typename... Args>
struct is_invocable_r : std::integral_constant<
                            bool,
                            deep::core::detail::invoke_impl::invocable_properties_t<
                                R,
                                Func,
                                Args...
                            >::is_invocable
                        >
{
};

/* [C++17]: std::invoke_result */
template <typename Func, typename... Args>
struct invoke_result : deep::core::detail::invoke_impl::invoke_result_impl<deep::core::is_invocable<Func, Args...>::value, Func, Args...> {};

/* [C++17]: std::invoke_result_t */
template <typename Func, typename... Args>
using invoke_result_t = typename deep::core::invoke_result<Func, Args...>::type;

/* [extension]: deep::core::copy_cv */
template <typename T, typename U>
struct copy_cv
{
private:
    using VT = std::conditional_t<
                   std::is_volatile<U>::value,
                   std::add_volatile_t<T>,
                   T
               >;

public:
    using type = std::conditional_t<
                     std::is_const<U>::value,
                     std::add_const_t<VT>,
                     VT
                 >;
};

/* [extension]: deep::core::copy_cv_t */
template <typename T, typename U>
using copy_cv_t = typename deep::core::copy_cv<T, U>::type;

/* [extension]: deep::core::copy_reference */
template <typename T, typename U>
struct copy_reference
{
    using type = std::conditional_t<
                     std::is_rvalue_reference<U>::value,
                     std::add_rvalue_reference_t<T>,
                     std::conditional_t<
                         std::is_lvalue_reference<U>::value,
                         std::add_lvalue_reference_t<T>,
                         T
                     >
                 >;
};

/* [extension]: deep::core::copy_reference_t */
template <typename T, typename U>
using copy_reference_t = typename deep::core::copy_reference<T, U>::type;

/* [extension]: deep::core::copy_cv_ref */
template <typename T, typename U>
struct copy_cv_ref
{
    using type = deep::core::copy_reference_t<
                     deep::core::copy_cv_t<
                         T,
                         std::remove_reference_t<U>
                     >,
                     U
                 >;
};

/* [extension]: deep::core::copy_cv_ref_t */
template <typename T, typename U>
using copy_cv_ref_t = typename deep::core::copy_cv_ref<T, U>::type;

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_TYPETRAITS_HPP_INCLUDED */
