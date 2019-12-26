#ifndef DEEP_JSON_STDLIBCONVERSIONS_HPP_INCLUDED
#define DEEP_JSON_STDLIBCONVERSIONS_HPP_INCLUDED

#include "deep/json/config.h"

#include "deep/core/type_traits.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class value;
class string;

namespace detail {

template <typename T>
using has_key_type_t = typename deep::core::remove_cvref_t<T>::key_type;

template <typename T>
using has_mapped_type_t = typename deep::core::remove_cvref_t<T>::mapped_type;

template <typename T>
using has_begin_function_member_t = decltype(std::declval<T>().begin());

template <typename T>
using has_end_function_member_t = decltype(std::declval<T>().end());

template <typename T>
using has_cstr_function_member_t = decltype(std::declval<T>().c_str());

template <typename T>
using has_length_function_member_t = decltype(std::declval<T>().length());

template <typename T, typename U>
using has_not_equals_operator_t = decltype(std::declval<T>() != std::declval<U>());

template <typename T>
using has_prefix_increment_operator_t = decltype(++std::declval<T>());

template <typename T>
using has_indirecton_operator_t = decltype(*std::declval<T>());

template <typename BeginReturnType, typename EndReturnType>
struct can_be_used_in_a_ranged_for_loop_base
    : deep::core::conjunction<
#if __cplusplus < 201703L
          std::is_same<BeginReturnType, EndReturnType>,
#endif
          deep::core::is_detected<deep::json::detail::has_not_equals_operator_t, BeginReturnType, EndReturnType>,
          deep::core::is_detected<deep::json::detail::has_prefix_increment_operator_t, BeginReturnType>,
          deep::core::is_detected<deep::json::detail::has_indirecton_operator_t, BeginReturnType>,
          std::is_convertible<deep::core::detected_t<deep::json::detail::has_not_equals_operator_t, BeginReturnType, EndReturnType>, bool>
      >
{
    using element_type = deep::core::detected_or<void, deep::json::detail::has_indirecton_operator_t, BeginReturnType>;
};

template <
    typename T,
    bool HasBeginFunctionMember = deep::core::is_detected<deep::json::detail::has_begin_function_member_t, T>::value,
    bool HasEndFunctionMember = deep::core::is_detected<deep::json::detail::has_end_function_member_t, T>::value
> struct can_be_used_in_a_ranged_for_loop_impl
    : std::false_type
{
};

template <typename T>
struct can_be_used_in_a_ranged_for_loop_impl<T, true, true>
    : deep::json::detail::can_be_used_in_a_ranged_for_loop_base<
          deep::core::detected_t<deep::json::detail::has_begin_function_member_t, T>,
          deep::core::detected_t<deep::json::detail::has_end_function_member_t, T>
      >
{
};

template <typename T>
struct can_be_used_in_a_ranged_for_loop : deep::json::detail::can_be_used_in_a_ranged_for_loop_impl<T> {};

template <
    typename T,
    bool HasCStrFunctionMember = deep::core::is_detected<deep::json::detail::has_cstr_function_member_t, T>::value,
    bool HasLengthFunctionMember = deep::core::is_detected<deep::json::detail::has_length_function_member_t, T>::value
> struct is_std_string_like_impl : std::false_type {};

template <typename T>
struct is_std_string_like_impl<T, true, true>
    : deep::core::conjunction<
          std::is_convertible<const char *, deep::core::detected_t<deep::json::detail::has_cstr_function_member_t, T>>,
          std::is_convertible<std::size_t, deep::core::detected_t<deep::json::detail::has_length_function_member_t, T>>
      >
{
};

template <typename T>
struct is_std_string_like
    : deep::json::detail::is_std_string_like_impl<deep::core::remove_cvref_t<T>>
{
};

template <typename T, bool CanBeUsedInARangedForLoop = deep::json::detail::can_be_used_in_a_ranged_for_loop<T>::value>
struct is_std_container_compatible_with_array_impl : std::false_type {};

template <typename T>
struct is_std_container_compatible_with_array_impl<T, true>
    : deep::core::conjunction<
          std::is_constructible<
              deep::json::value,
              deep::core::copy_cvref_t<
                  typename deep::json::detail::can_be_used_in_a_ranged_for_loop<T>::element_type,
                  T &&
              >
          >,
          deep::core::negation<
              deep::core::is_char<
                  deep::core::remove_cvref_t<typename deep::json::detail::can_be_used_in_a_ranged_for_loop<T>::element_type>
              >
          >
      >
{
};

template <typename T>
struct is_std_container_compatible_with_array
    : deep::json::detail::is_std_container_compatible_with_array_impl<T>
{
};

template <
    typename T,
    bool CanBeUsedInARangedForLoop = deep::json::detail::can_be_used_in_a_ranged_for_loop<T>::value,
    bool HasKeyType = deep::core::is_detected<deep::json::detail::has_key_type_t, T>::value,
    bool HasValueType = deep::core::is_detected<deep::json::detail::has_mapped_type_t, T>::value
> struct is_std_container_compatible_with_object_impl : std::false_type {};

template <typename T>
struct is_std_container_compatible_with_object_impl<T, true, true, true>
    : deep::core::conjunction<
          std::is_constructible<deep::json::string, deep::core::copy_cvref_t<deep::core::detected_t<deep::json::detail::has_key_type_t, T>, T &&>>,
          std::is_constructible<deep::json::value, deep::core::copy_cvref_t<deep::core::detected_t<deep::json::detail::has_mapped_type_t, T>, T &&>>
      >
{
    using key_type = deep::core::detected_t<deep::json::detail::has_key_type_t, T>;
    using value_type = deep::core::detected_t<deep::json::detail::has_mapped_type_t, T>;
};

template <typename T>
struct is_std_container_compatible_with_object : deep::json::detail::is_std_container_compatible_with_object_impl<T> {};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_STDLIBCONVERSIONS_HPP_INCLUDED */
