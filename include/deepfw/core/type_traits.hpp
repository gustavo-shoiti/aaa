#ifndef __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED
#define __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <type_traits>
#include <utility>

/*
* Antes do C++17 as "exception specifications" não faziam parte do tipo das funções.
* Isso torna impossível implementar algo 100% compatível com o std::is_nothrow_invocable[_r]
* no C++11 ou C++14.
*
* A macro abaixo pode ser descomentada para habilitar o deepfw::core::is_nothrow_invocable[_r]
* mais isso não é recomendável porque pode gerar incompatibilidade binária entre libs compiladas
* no C++17 (ou superior) e no C++14 (ou inferior).
*/
//#define DEEPFW_ENABLE_NOTHROW_INVOCABLE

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

namespace invoke_impl {

template <typename> struct class_from_member_pointer {};
template <typename R, typename C>
struct class_from_member_pointer<R (C::*)> {
    using type = C;
};

template <typename T>
using class_from_member_pointer_t = typename deepfw::core::detail::invoke_impl::class_from_member_pointer<T>::type;

template <typename T>
struct is_reference_wrapper_impl : std::false_type {};

template <typename T>
struct is_reference_wrapper_impl<std::reference_wrapper<T>> : std::true_type {};

template <typename T>
struct is_reference_wrapper : deepfw::core::detail::invoke_impl::is_reference_wrapper_impl<std::remove_cv_t<T>> {};

/* As definições para esses enable_if_*_t foram obtidas daqui: http://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf */

/* [func.require] paragraph 1 bullet 1 */
template <typename F, typename Arg, typename ClassType = deepfw::core::detail::invoke_impl::class_from_member_pointer_t<std::decay_t<F>>>
using enable_if_member_function_ref_t = std::enable_if_t<
    std::is_member_function_pointer<std::decay_t<F>>::value &&
    std::is_base_of<ClassType, std::decay_t<Arg>>::value
>;

/* [func.require] paragraph 1 bullet 2 */
template <typename F, typename Arg>
using enable_if_member_function_ref_wrapper_t = std::enable_if_t<
    std::is_member_function_pointer<std::decay_t<F>>::value &&
    deepfw::core::detail::invoke_impl::is_reference_wrapper<std::decay_t<Arg>>::value
>;

/* [func.require] paragraph 1 bullet 3 */
template <typename F, typename Arg, typename ClassType = deepfw::core::detail::invoke_impl::class_from_member_pointer_t<std::decay_t<F>>>
using enable_if_member_function_pointer_t = std::enable_if_t<
    std::is_member_function_pointer<std::decay_t<F>>::value &&
    !std::is_base_of<ClassType, std::decay_t<Arg>>::value &&
    !deepfw::core::detail::invoke_impl::is_reference_wrapper<std::decay_t<Arg>>::value
>;

/* [func.require] paragraph 1 bullet 4 */
template <typename F, typename Arg, typename ClassType = deepfw::core::detail::invoke_impl::class_from_member_pointer_t<std::decay_t<F>>>
using enable_if_member_object_ref_t = std::enable_if_t<
    std::is_member_object_pointer<std::decay_t<F>>::value &&
    std::is_base_of<ClassType, std::decay_t<Arg>>::value
>;

/* [func.require] paragraph 1 bullet 5 */
template <typename F, typename Arg>
using enable_if_member_object_ref_wrapper_t = std::enable_if_t<
    std::is_member_object_pointer<std::decay_t<F>>::value &&
    deepfw::core::detail::invoke_impl::is_reference_wrapper<std::decay_t<Arg>>::value
>;

/* [func.require] paragraph 1 bullet 6 */
template <typename F, typename Arg, typename ClassType = deepfw::core::detail::invoke_impl::class_from_member_pointer_t<std::decay_t<F>>>
using enable_if_member_object_pointer_t = std::enable_if_t<
    std::is_member_object_pointer<std::decay_t<F>>::value &&
    !std::is_base_of<ClassType, std::decay_t<Arg>>::value &&
    !deepfw::core::detail::invoke_impl::is_reference_wrapper<std::decay_t<Arg>>::value
>;

template <typename... Args>
deepfw::core::detail::dummy_type do_invoke(deepfw::core::detail::any_type, Args&&...);

template <typename... Args>
deepfw::core::detail::dummy_type do_invoke_constexpr(deepfw::core::detail::any_type, Args&&...);

/* Um minuto de silêncio! */
#define DEEPFW_GENERATE_INVOKE_BODY(...) \
    noexcept(noexcept(__VA_ARGS__)) -> decltype(__VA_ARGS__) \
    { \
        return __VA_ARGS__; \
    }

template <typename F, typename Class, typename... Args, typename = deepfw::core::detail::invoke_impl::enable_if_member_function_ref_t<F, Class>>
auto do_invoke(F &&f, Class &&obj, Args&&... args) DEEPFW_GENERATE_INVOKE_BODY((std::forward<Class>(obj).*f)(std::forward<Args>(args)...))

template <typename F, typename Class, typename... Args, typename = deepfw::core::detail::invoke_impl::enable_if_member_function_ref_t<F, Class>>
constexpr auto do_invoke_constexpr(F &&f, Class &&obj, Args&&... args) DEEPFW_GENERATE_INVOKE_BODY((std::forward<Class>(obj).*f)(std::forward<Args>(args)...))

template <typename F, typename Class, typename... Args, typename = deepfw::core::detail::invoke_impl::enable_if_member_function_ref_wrapper_t<F, Class>>
auto do_invoke(F &&f, Class &&obj, Args&&... args) DEEPFW_GENERATE_INVOKE_BODY((std::forward<Class>(obj).get().*f)(std::forward<Args>(args)...))

template <typename F, typename Class, typename... Args, typename = deepfw::core::detail::invoke_impl::enable_if_member_function_ref_wrapper_t<F, Class>>
constexpr auto do_invoke_constexpr(F &&f, Class &&obj, Args&&... args) DEEPFW_GENERATE_INVOKE_BODY((std::forward<Class>(obj).get().*f)(std::forward<Args>(args)...))

template <typename F, typename Class, typename... Args, typename = deepfw::core::detail::invoke_impl::enable_if_member_function_pointer_t<F, Class>>
auto do_invoke(F &&f, Class &&obj, Args&&... args) DEEPFW_GENERATE_INVOKE_BODY(((*std::forward<Class>(obj)).*f)(std::forward<Args>(args)...))

template <typename F, typename Class, typename... Args, typename = deepfw::core::detail::invoke_impl::enable_if_member_function_pointer_t<F, Class>>
constexpr auto do_invoke_constexpr(F &&f, Class &&obj, Args&&... args) DEEPFW_GENERATE_INVOKE_BODY(((*std::forward<Class>(obj)).*f)(std::forward<Args>(args)...))

template <typename F, typename Class, typename = deepfw::core::detail::invoke_impl::enable_if_member_object_ref_t<F, Class>>
auto do_invoke(F &&f, Class &&obj) DEEPFW_GENERATE_INVOKE_BODY(std::forward<Class>(obj).*f)

template <typename F, typename Class, typename = deepfw::core::detail::invoke_impl::enable_if_member_object_ref_t<F, Class>>
constexpr auto do_invoke_constexpr(F &&f, Class &&obj) DEEPFW_GENERATE_INVOKE_BODY(std::forward<Class>(obj).*f)

template <typename F, typename Class, typename = deepfw::core::detail::invoke_impl::enable_if_member_object_ref_wrapper_t<F, Class>>
auto do_invoke(F &&f, Class &&obj) DEEPFW_GENERATE_INVOKE_BODY(obj.get().*f)

template <typename F, typename Class, typename = deepfw::core::detail::invoke_impl::enable_if_member_object_ref_wrapper_t<F, Class>>
constexpr auto do_invoke_constexpr(F &&f, Class &&obj) DEEPFW_GENERATE_INVOKE_BODY(obj.get().*f)

template <typename F, typename Class, typename = deepfw::core::detail::invoke_impl::enable_if_member_object_pointer_t<F, Class>>
auto do_invoke(F &&f, Class &&obj) DEEPFW_GENERATE_INVOKE_BODY((*std::forward<Class>(obj)).*f)

template <typename F, typename Class, typename = deepfw::core::detail::invoke_impl::enable_if_member_object_pointer_t<F, Class>>
constexpr auto do_invoke_constexpr(F &&f, Class &&obj) DEEPFW_GENERATE_INVOKE_BODY((*std::forward<Class>(obj)).*f)

/* [func.require] paragraph 1 bullet 6 */
template <typename F, typename... Args>
auto do_invoke(F &&f, Args&&... a) DEEPFW_GENERATE_INVOKE_BODY(std::forward<F>(f)(std::forward<Args>(a)...))

template <typename F, typename... Args>
constexpr auto do_invoke_constexpr(F &&f, Args&&... a) DEEPFW_GENERATE_INVOKE_BODY(std::forward<F>(f)(std::forward<Args>(a)...))

#undef DEEPFW_GENERATE_DO_INVOKE_BODY

template <typename ReturnType, typename Func, typename... Args>
struct is_invocable_r_impl
{
    /* FIXME: tem que verificar se os tipos envolvidos são incompletos */

    using invoke_result_type = decltype(deepfw::core::detail::invoke_impl::do_invoke(std::declval<Func>(), std::declval<Args>()...));

    static constexpr bool value = std::conditional_t<
                                      !std::is_same<invoke_result_type, deepfw::core::detail::dummy_type>::value,
                                      std::conditional_t<
                                          std::is_same<ReturnType, deepfw::core::detail::dummy_type>::value,
                                          std::true_type,
                                          std::is_convertible<invoke_result_type, ReturnType>
                                      >,
                                      std::false_type
                                  >::value;
};

template <typename Func, typename... Args>
struct is_invocable_impl : deepfw::core::detail::invoke_impl::is_invocable_r_impl<deepfw::core::detail::dummy_type, Func, Args...> {};

#if defined(DEEPFW_ENABLE_NOTHROW_INVOCABLE)
template <bool IsInvocable, typename ReturnType, typename Func, typename... Args>
struct is_nothrow_invocable_r_impl {
    static constexpr bool value = false;
};

template <typename ReturnType, typename Func, typename... Args>
struct is_nothrow_invocable_r_impl<true, ReturnType, Func, Args...> {
    template <typename U>
    static void convert_return_type(U) noexcept; /* TODO: utilizar o deepfw::core::identity aqui para evitar a dedução de U */

    static constexpr bool value =
            noexcept(is_nothrow_invocable_r_impl::convert_return_type<ReturnType>(
                         deepfw::core::detail::invoke_impl::do_invoke(std::declval<Func>(), std::declval<Args>()...)
            ));
};

template <typename Func, typename... Args>
struct is_nothrow_invocable_r_impl<true, deepfw::core::detail::dummy_type, Func, Args...> {
    static constexpr bool value = noexcept(deepfw::core::detail::invoke_impl::do_invoke(std::declval<Func>(), std::declval<Args>()...));
};

template <bool IsInvocable, typename Func, typename... Args>
struct is_nothrow_invocable_impl
    : deepfw::core::detail::invoke_impl::is_nothrow_invocable_r_impl<IsInvocable, deepfw::core::detail::dummy_type, Func, Args...> {};
#endif

template <bool IsInvocable, typename Func, typename... Args>
struct invoke_result_impl {};

template <typename Func, typename... Args>
struct invoke_result_impl<true, Func, Args...> {
    using type = typename deepfw::core::detail::invoke_impl::is_invocable_impl<Func, Args...>::invoke_result_type;
};

} /* invoke_impl */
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

/* [C++17]: std::is_invocable */
template <typename F, typename... Args>
struct is_invocable : std::integral_constant<bool, deepfw::core::detail::invoke_impl::is_invocable_impl<F, Args...>::value> {};

/* [C++17]: std::is_invocable_r */
template <typename R, typename F, typename... Args>
struct is_invocable_r : std::integral_constant<bool, deepfw::core::detail::invoke_impl::is_invocable_r_impl<R, F, Args...>::value> {};

#if defined(DEEPFW_ENABLE_NOTHROW_INVOCABLE)
/* [C++17]: std::is_nothrow_invocable */
template <typename F, typename... Args>
struct is_nothrow_invocable
        : std::integral_constant<
              bool,
              deepfw::core::detail::invoke_impl::is_nothrow_invocable_impl<
                  deepfw::core::is_invocable<F, Args...>::value, F, Args...
              >::value
          >
{
};

/* [C++17]: std::is_nothrow_invocable_r */
template <typename R, typename F, typename... Args>
struct is_nothrow_invocable_r
        : std::integral_constant<
              bool,
              deepfw::core::detail::invoke_impl::is_nothrow_invocable_r_impl<
                  deepfw::core::is_invocable_r<R, F, Args...>::value, R, F, Args...
              >::value
          >
{
};
#endif

/* [C++17]: std::invoke_result e std::invoke_result_t */
template <typename Func, typename... Args>
struct invoke_result : deepfw::core::detail::invoke_impl::invoke_result_impl<deepfw::core::is_invocable<Func, Args...>::value, Func, Args...> {};

template <typename Func, typename... Args>
using invoke_result_t = typename deepfw::core::invoke_result<Func, Args...>::type;

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED */
