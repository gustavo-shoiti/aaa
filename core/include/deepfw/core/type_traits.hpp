#ifndef __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED
#define __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

namespace deepfw {
namespace core {
namespace detail {

struct no_type { char c[1]; };
struct yes_type { char c[2]; };
struct ref_gen_failed {};

template <typename T> T &try_gen_ref(int);
template <typename T> deepfw::core::detail::ref_gen_failed try_gen_ref(...);

template <typename T> deepfw::core::detail::no_type ref_was_generated(deepfw::core::detail::ref_gen_failed);
template <typename T> deepfw::core::detail::yes_type ref_was_generated(...);

template <typename T> deepfw::core::detail::yes_type ref_may_be_a_function(T *);
template <typename T> deepfw::core::detail::yes_type ref_may_be_a_function(deepfw::core::detail::ref_gen_failed);
template <typename T> deepfw::core::detail::no_type ref_may_be_a_function(...);

} /* detail */

/* [C++11]: std::integral_constant */
template <typename T, T V> struct integral_constant {
    typedef T value_type;
    typedef integral_constant type;

    static const T value = V;

    operator value_type() const /* [C++11]: noexcept, constexpr */ {
        return value;
    }
};

/* [C++11]: std::true_type and std::false_type */
typedef deepfw::core::integral_constant<bool, true> true_type;
typedef deepfw::core::integral_constant<bool, false> false_type;

/* [C++11]: std::is_const */
template <typename T> struct is_const : deepfw::core::false_type {};
template <typename T> struct is_const<const T> : deepfw::core::true_type {};

/* [C++11]: std::is_volatile */
template <typename T> struct is_volatile : deepfw::core::false_type {};
template <typename T> struct is_volatile<volatile T> : deepfw::core::true_type {};

/* [C++11]: std::is_same */
template <typename T, typename U> struct is_same : deepfw::core::false_type {};
template <typename T> struct is_same<T, T> : deepfw::core::true_type {};

/* [C++11]: std::is_lvalue_reference */
template <typename T> struct is_lvalue_reference : deepfw::core::false_type {};
template <typename T> struct is_lvalue_reference<T &> : deepfw::core::true_type {};

/* [C++11]: std::is_reference */
template <typename T> struct is_reference : deepfw::core::integral_constant<bool, deepfw::core::is_lvalue_reference<T>::value> {};

/* [C++11]: use alignof */
template <typename T> struct alignment_of
{
private:
    struct __alignment_of_helper {
        char a;
        T b;
    };

public:
    static const unsigned value = sizeof(__alignment_of_helper) - sizeof(T);
};

template <typename T> struct alignment_of<T &> : deepfw::core::alignment_of<T> {};
template <typename T> struct alignment_of<T[]> : deepfw::core::alignment_of<T> {};

/* [C++11]: std::conditional */
template <bool B, typename T, typename U> struct conditional { typedef U type; };
template <typename T, typename U> struct conditional<true, T, U> { typedef T type; };

/* [C++11]: std::enable_if */
template <bool B, typename T = void> struct enable_if {};
template <typename T> struct enable_if<true, T> { typedef T type; };

/* [C++11]: std::remove_const */
template <typename T> struct remove_const { typedef T type; };
template <typename T> struct remove_const<const T> { typedef T type; };

/* [C++11]: std::remove_volatile */
template <typename T> struct remove_volatile { typedef T type; };
template <typename T> struct remove_volatile<volatile T> { typedef T type; };

/* [C++11]: std::remove_cv */
template <typename T> struct remove_cv {
    typedef typename deepfw::core::remove_const<typename deepfw::core::remove_volatile<T>::type>::type type;
};

/* [C++11]: std::remove_reference */
template <typename T> struct remove_reference { typedef T type; };
template <typename T> struct remove_reference<T &> { typedef T type; };

/* [C++11]: std::remove_pointer */
template <typename T> struct remove_pointer { typedef T type; };
template <typename T> struct remove_pointer<T *> { typedef T type; };
template <typename T> struct remove_pointer<T * const> { typedef T type; };
template <typename T> struct remove_pointer<T * volatile> { typedef T type; };
template <typename T> struct remove_pointer<T * const volatile> { typedef T type; };

/* [C++11]: std::remove_extent */
template <typename T> struct remove_extent { typedef T type; };
template <typename T> struct remove_extent<T[]> { typedef T type; };
template <typename T, unsigned N> struct remove_extent<T[N]> { typedef T type; };

/* [C++11]: std::is_void */
template <typename T> struct is_void : deepfw::core::is_same<void, typename deepfw::core::remove_cv<T>::type> {};

namespace detail {

/*
* FIXME: Adicionar todos os tipos inteiros que os compiladores
*        utilizados suportam (long long, __int64 e __int128, por exemplo).
*/
template <typename T> struct is_integral_impl               : deepfw::core::false_type {};
template <> struct is_integral_impl<bool>                   : deepfw::core::true_type {};
template <> struct is_integral_impl<char>                   : deepfw::core::true_type {};
template <> struct is_integral_impl<signed char>            : deepfw::core::true_type {};
template <> struct is_integral_impl<unsigned char>          : deepfw::core::true_type {};
//template <> struct is_integral_impl<char16_t>               : deepfw::core::true_type {};
//template <> struct is_integral_impl<char32_t>               : deepfw::core::true_type {};
template <> struct is_integral_impl<wchar_t>                : deepfw::core::true_type {};
template <> struct is_integral_impl<short int>              : deepfw::core::true_type {};
template <> struct is_integral_impl<unsigned short int>     : deepfw::core::true_type {};
template <> struct is_integral_impl<int>                    : deepfw::core::true_type {};
template <> struct is_integral_impl<unsigned int>           : deepfw::core::true_type {};
template <> struct is_integral_impl<long int>               : deepfw::core::true_type {};
template <> struct is_integral_impl<unsigned long int>      : deepfw::core::true_type {};
//template <> struct is_integral_impl<long long int>          : deepfw::core::true_type {};
//template <> struct is_integral_impl<unsigned long long int> : deepfw::core::true_type {};

template <typename T> struct is_floating_point_impl    : deepfw::core::false_type {};
template <> struct is_floating_point_impl<float>       : deepfw::core::true_type {};
template <> struct is_floating_point_impl<double>      : deepfw::core::true_type {};
template <> struct is_floating_point_impl<long double> : deepfw::core::true_type {};

template <typename T> struct is_pointer_impl      : deepfw::core::false_type {};
template <typename T> struct is_pointer_impl<T *> : deepfw::core::true_type {};

template <typename T> struct is_member_pointer_impl                     : deepfw::core::false_type {};
template <typename T, typename U> struct is_member_pointer_impl<T U::*> : deepfw::core::true_type {};

} /* detail */

/* [C++11]: std::is_integral */
template <typename T> struct is_integral : deepfw::core::detail::is_integral_impl<typename deepfw::core::remove_cv<T>::type> {};

/* [C++11]: std::is_floating_point */
template <typename T> struct is_floating_point : deepfw::core::detail::is_floating_point_impl<typename deepfw::core::remove_cv<T>::type> {};

/* [C++11]: std::is_arithmetic */
template <typename T> struct is_arithmetic : deepfw::core::integral_constant<bool, deepfw::core::is_integral<T>::value ||
                                                                                   deepfw::core::is_floating_point<T>::value> {};

namespace detail {

template <typename T, bool = deepfw::core::is_arithmetic<T>::value>
struct is_signed_impl : deepfw::core::integral_constant<bool, (T(-1) < T(0))> {};

template <typename T> struct is_signed_impl<T, false> : deepfw::core::false_type {};

}

/* [C++11]: std::is_signed */
template <typename T> struct is_signed : deepfw::core::integral_constant<bool, deepfw::core::detail::is_signed_impl<T>::value> {};

namespace detail {

template <typename T, bool = deepfw::core::is_arithmetic<T>::value>
struct is_unsigned_impl : deepfw::core::integral_constant<bool, (T(0) < T(-1))> {};

template <typename T> struct is_unsigned_impl<T, false> : deepfw::core::false_type {};

}

/* [C++11]: std::is_unsigned */
template <typename T> struct is_unsigned : deepfw::core::integral_constant<bool, deepfw::core::detail::is_unsigned_impl<T>::value> {};

/* [C++11]: std::is_enum */
#if defined(DEEPFW_COMPILER_GCC) && DEEPFW_GCC_VERSION >= DEEPFW_GCC_MAKEVERSION(4, 3, 0)
template <typename T> struct is_enum : deepfw::core::integral_constant<bool, __is_enum(T)> {};
#else
/*
* FIXME: implementar is_enum. Alguma coisa parecida com essa deve funcionar:
*
* template <class _Tp> struct is_enum : public integral_constant<bool, !is_void<_Tp>::value             &&
*                                                                      !is_integral<_Tp>::value         &&
*                                                                      !is_floating_point<_Tp>::value   &&
*                                                                      !is_array<_Tp>::value            &&
*                                                                      !is_pointer<_Tp>::value          &&
*                                                                      !is_reference<_Tp>::value        &&
*                                                                      !is_member_pointer<_Tp>::value   &&
*                                                                      !is_union<_Tp>::value            &&
*                                                                      !is_class<_Tp>::value            &&
*                                                                      !is_function<_Tp>::value         > {};
*
*/
#endif

/* [C++11]: std::is_pointer */
template <typename T> struct is_pointer : deepfw::core::detail::is_pointer_impl<typename deepfw::core::remove_cv<T>::type> {};

/* [C++11]: std::is_member_pointer */
template <typename T> struct is_member_pointer : deepfw::core::detail::is_member_pointer_impl<typename deepfw::core::remove_cv<T>::type> {};

/* [C++11]: std::is_scalar */
template <typename T> struct is_scalar : deepfw::core::integral_constant<bool, deepfw::core::is_arithmetic<T>::value ||
                                                                               deepfw::core::is_enum<T>::value ||
                                                                               deepfw::core::is_pointer<T>::value ||
                                                                               deepfw::core::is_member_pointer<T>::value ||
                                                                               deepfw::core::is_same<DEEPFW_NULLPTR_T, typename deepfw::core::remove_cv<T>::type>::value> {};

/* [C++11]: std::is_array */
template <typename T> struct is_array                   : deepfw::core::false_type {};
template <typename T> struct is_array<T[]>              : deepfw::core::true_type {};
template <typename T, unsigned N> struct is_array<T[N]> : deepfw::core::true_type {};

/* [C++11]: std::is_union */
#if defined(DEEPFW_COMPILER_GCC) && DEEPFW_GCC_VERSION >= DEEPFW_GCC_MAKEVERSION(4, 3, 0)
template <typename T> struct is_union : deepfw::core::integral_constant<bool, __is_union(T)> {};
#else
/* FIXME: implementar is_union */
#endif

/* [C++11]: std::is_class */
#if defined(DEEPFW_COMPILER_GCC) && DEEPFW_GCC_VERSION >= DEEPFW_GCC_MAKEVERSION(4, 3, 0)
template <typename T> struct is_class : deepfw::core::integral_constant<bool, __is_class(T)> {};
#else
/* FIXME: implementar is_class */
#endif

/* [C++11]: std::is_base_of */
#if defined(DEEPFW_COMPILER_GCC) && DEEPFW_GCC_VERSION >= DEEPFW_GCC_MAKEVERSION(4, 3, 0)
template <typename B, typename D> struct is_base_of : deepfw::core::integral_constant<bool, __is_base_of(B, D)> {};
#else
/* FIXME: implementar is_base_of */
#endif

/* [C++11]: std::is_object */
template <typename T> struct is_object : deepfw::core::integral_constant<bool, deepfw::core::is_scalar<T>::value ||
                                                                               deepfw::core::is_array<T>::value ||
                                                                               deepfw::core::is_union<T>::value ||
                                                                               deepfw::core::is_class<T>::value> {};

namespace detail {

template <typename T, bool = !deepfw::core::is_class<T>::value &&
                             !deepfw::core::is_union<T>::value &&
                             !deepfw::core::is_reference<T>::value &&
                             !deepfw::core::is_void<T>::value &&
                             !deepfw::core::is_same<DEEPFW_NULLPTR_T, typename deepfw::core::remove_cv<T>::type>::value
          > struct is_function_impl : deepfw::core::false_type
{
};

template <typename T> struct is_function_impl<T, true>
        : deepfw::core::integral_constant<bool,
                                          sizeof(deepfw::core::detail::ref_may_be_a_function<T>(deepfw::core::detail::try_gen_ref<T>(0))) ==
                                          sizeof(deepfw::core::detail::yes_type)>
{
};

} /* detail */

/* [C++11]: std::is_function */
template <typename T> struct is_function : deepfw::core::detail::is_function_impl<T> {};

namespace detail {

/* http://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf#subsection.20.3.18 */
/*
* FIXME: O GCC permitie a criação de referências para funções qualificadas com const/volatile
*        utilizando templates nas versões anteriores à 4.9.0 (aparentemente o Clang também possui este
*        comportamento em versões ateriores à 3.5).
*/
template <typename T> struct is_referenceable
        : deepfw::core::integral_constant<bool, sizeof(deepfw::core::detail::ref_was_generated<T>(deepfw::core::detail::try_gen_ref<T>(0))) ==
                                                sizeof(deepfw::core::detail::yes_type)>
{
};

template <typename T, bool = deepfw::core::is_void<T>::value ||
                             deepfw::core::detail::is_referenceable<T>::value>
struct add_pointer_impl {
    typedef typename deepfw::core::remove_reference<T>::type * type;
};

template <typename T> struct add_pointer_impl<T, false> {
    typedef T type;
};

} /* detail */

/* [C++11]: std::add_pointer */
template <typename T> struct add_pointer : deepfw::core::detail::add_pointer_impl<T> {};

/* [C++11]: std::decay */
template <typename T> struct decay
{
private:
    typedef typename deepfw::core::remove_reference<T>::type U;

public:
    typedef typename deepfw::core::conditional<deepfw::core::is_array<U>::value,
                                               typename deepfw::core::remove_extent<U>::type *,
                                               typename deepfw::core::conditional<deepfw::core::is_function<U>::value,
                                                                                  typename deepfw::core::add_pointer<U>::type,
                                                                                  typename deepfw::core::remove_cv<U>::type
                                               >::type
            >::type type;
};

namespace detail {

template <typename T, bool CanAddConst = !deepfw::core::is_reference<T>::value &&
                                         !deepfw::core::is_function<T>::value &&
                                         !deepfw::core::is_const<T>::value>
struct add_const_impl {
    typedef const T type;
};

template <typename T> struct add_const_impl<T, false> {
    typedef T type;
};

}

/* [C++11]: add_const */
template <typename T> struct add_const {
    typedef typename deepfw::core::detail::add_const_impl<T>::type type;
};

namespace detail {

template <typename T, bool IsIntegral = deepfw::core::is_integral<T>::value && !deepfw::core::is_same<T, bool>::value,
                      bool IsUnsigned = deepfw::core::is_unsigned<T>::value,
                      bool IsEnum = deepfw::core::is_enum<T>::value> struct make_unsigned_impl;

/*
* FIXME: Adicionar todos os tipos inteiros que os compiladores
*        utilizados suportam (long long, __int64 e __int128, por exemplo).
*/
template <> struct make_unsigned_impl<char, true, false, false> { typedef unsigned char type; };
template <> struct make_unsigned_impl<signed char, true, false, false> { typedef unsigned char type; };
template <> struct make_unsigned_impl<signed short int, true, false, false> { typedef unsigned short int type; };
template <> struct make_unsigned_impl<signed int, true, false, false> { typedef unsigned int type; };
template <> struct make_unsigned_impl<signed long int, true, false, false> { typedef unsigned long int type; };
//template <> struct make_unsigned_impl<signed long long int, true, true, false> { typedef unsigned long long int type; };

template <typename T> struct make_unsigned_impl<T, true, true, false> {
    typedef T type;
};

/*
* FIXME: implementar para enum
*
* template <typename T> struct make_unsigned_impl<T, false, false, true>
*/

template <typename Target, typename Source, bool IsConst = deepfw::core::is_const<Source>::value,
                                            bool IsVolatile = deepfw::core::is_volatile<Source>::value> struct copy_cv;

template <typename Target, typename Source> struct copy_cv<Target, Source, true, true> {
    typedef const volatile Target type;
};

template <typename Target, typename Source> struct copy_cv<Target, Source, false, false> {
    typedef Target type;
};

template <typename Target, typename Source> struct copy_cv<Target, Source, true, false> {
    typedef const Target type;
};

template <typename Target, typename Source> struct copy_cv<Target, Source, false, true> {
    typedef volatile Target type;
};

template <typename Target, typename Source> struct copy_cv<Target, Source &, true, true> {
    typedef const volatile Target & type;
};

template <typename Target, typename Source> struct copy_cv<Target, Source &, false, false> {
    typedef Target & type;
};

template <typename Target, typename Source> struct copy_cv<Target, Source &, true, false> {
    typedef const Target & type;
};

template <typename Target, typename Source> struct copy_cv<Target, Source &, false, true> {
    typedef volatile Target & type;
};

} /* detail */

/* [C++11]: std::make_unsigned */
template <typename T> struct make_unsigned {
    typedef typename deepfw::core::detail::copy_cv<
                typename deepfw::core::detail::make_unsigned_impl<typename deepfw::core::decay<T>::type>::type,
                T
            >::type type;
};

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED */
