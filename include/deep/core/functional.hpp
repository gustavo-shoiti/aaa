#ifndef DEEP_CORE_FUNCTIONAL_HPP_INCLUDED
#define DEEP_CORE_FUNCTIONAL_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

/* [C++17]: std::invoke */
template <typename Func, typename... Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::invoke_result_t<Func, Args...> invoke(Func &&f, Args&&... a)
#if defined(DEEPBASE_CORE_ENABLE_NOTHROW_INVOCABLE)
#if DEEPBASE_CORE_ENABLE_NOTHROW_INVOCABLE
noexcept(deep::core::is_nothrow_invocable<Func, Args...>::value)
#endif
#endif
{
    return deep::core::detail::invoke_impl::do_invoke(std::forward<Func>(f), std::forward<Args>(a)...);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_FUNCTIONAL_HPP_INCLUDED */
