#ifndef DEEP_CORE_TAGINVOKE_HPP_INCLUDED
#define DEEP_CORE_TAGINVOKE_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace tag_invoke_ns {

void tag_invoke();

struct DEEPBASE_CORE_VISIBILITY_CLASS tag_invoke_fn
{
    template <typename Tag, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE inline constexpr auto operator()(Tag &&t, Args &&... a) const noexcept(noexcept(tag_invoke(std::forward<Tag>(t), std::forward<Args>(a)...)))
        -> decltype(tag_invoke(std::forward<Tag>(t), std::forward<Args>(a)...))
    {
        return tag_invoke(std::forward<Tag>(t), std::forward<Args>(a)...);
    }
};

template <typename Tag, typename... Args>
auto can_call_tag_invoke(int) noexcept(noexcept(tag_invoke(std::declval<Tag>(), std::declval<Args>()...)))
    -> decltype(static_cast<void>(tag_invoke(std::declval<Tag>(), std::declval<Args>()...)), std::true_type{});

template <typename Tag, typename... Args>
std::false_type can_call_tag_invoke(...) noexcept(false);

template <typename T>
constexpr T static_const_var{};

} /* tag_invoke_ns */
} /* detail */

namespace {

DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr const auto &tag_invoke = deep::core::detail::tag_invoke_ns::static_const_var<
                                                                       deep::core::detail::tag_invoke_ns::tag_invoke_fn
                                                                   >;

}

namespace detail {

template <bool IsInvocable, typename Tag, typename... Args>
struct tag_invoke_result_impl;

template <typename Tag, typename... Args>
struct tag_invoke_result_impl<false, Tag, Args...> {};

template <typename Tag, typename... Args>
struct tag_invoke_result_impl<true, Tag, Args...>
{
    using type = decltype(deep::core::tag_invoke(std::declval<Tag>(), std::declval<Args>()...));
};

} /* detail */

#if __cplusplus >= 201703L
template <auto &Tag>
using tag_t = std::decay_t<decltype(Tag)>;

#define DEEP_CORE_TAG_T(_m_Tag) deep::core::tag_t<_m_Tag>
#else
#define DEEP_CORE_TAG_T(_m_Tag) std::decay_t<decltype(_m_Tag)>
#endif

template <typename Tag, typename... Args>
struct is_tag_invocable : decltype(deep::core::detail::tag_invoke_ns::can_call_tag_invoke<Tag, Args...>(0))
{
};

template <typename Tag, typename... Args>
struct is_nothrow_tag_invocable : std::integral_constant<bool, noexcept(deep::core::detail::tag_invoke_ns::can_call_tag_invoke<Tag, Args...>(0))>
{
};

template <typename Tag, typename... Args>
struct tag_invoke_result : deep::core::detail::tag_invoke_result_impl<
                               deep::core::is_tag_invocable<Tag, Args...>::value,
                               Tag,
                               Args...
                           >
{
};

template <typename Tag, typename... Args>
using tag_invoke_result_t = typename deep::core::tag_invoke_result<Tag, Args...>::type;

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_TAGINVOKE_HPP_INCLUDED */
