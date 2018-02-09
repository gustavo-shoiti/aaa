#ifndef __DEEPFW_CORE_FUNCTIONAL_HPP_INCLUDED
#define __DEEPFW_CORE_FUNCTIONAL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/type_traits.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

template <typename Func, typename... Args>
deepfw::core::invoke_result_t<Func, Args...> invoke(Func &&f, Args&&... a)
#if defined(DEEPFW_ENABLE_NOTHROW_INVOCABLE)
    noexcept(deepfw::core::is_nothrow_invocable<Func, Args...>::value)
#endif
{
    return deepfw::core::detail::invoke_impl::do_invoke(std::forward<Func>(f), std::forward<Args>(a)...);
}

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_FUNCTIONAL_HPP_INCLUDED */
