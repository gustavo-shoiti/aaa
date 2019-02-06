#ifndef DEEP_ARCHIVE_DETAIL_HELPER_HPP_INCLUDED
#define DEEP_ARCHIVE_DETAIL_HELPER_HPP_INCLUDED

#include "deep/archive/config.hpp"
#include "deep/archive/error.hpp"

#include "deep/core/result/stack.hpp"
#include "deep/core/type_traits.hpp"

#include <archive.h>

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN inline deep::core::result::stack translate_libarchive_error(struct ::archive *a, int ret)
{
    deep::core::result::stack rs;

    rs.assign(deep::archive::result_code::generic_error_t(), ret, ::archive_errno(a), ::archive_error_string(a));

    return rs;
}

template <typename... Args>
DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN inline struct ::archive *get_archive_pointer_argument(struct ::archive *a, Args &&...)
{
    return a;
}

template <typename Func, typename... Args>
DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN
inline std::enable_if_t<
           deep::core::is_invocable<Func, Args...>::value &&
           std::is_same<int, deep::core::invoke_result_t<Func, Args...>>::value
       > execute_archive_function(deep::core::result::stack &rs, Func &&f, Args &&... a)
{
    int ret;

    do {
        ret = std::forward<Func>(f)(std::forward<Args>(a)...);
    } while(ret == ARCHIVE_RETRY);

    if(ret != ARCHIVE_OK && ret != ARCHIVE_WARN)
        rs = deep::archive::detail::translate_libarchive_error(deep::archive::detail::get_archive_pointer_argument(std::forward<Args>(a)...), ret);
}

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

#endif /* DEEP_ARCHIVE_DETAIL_HELPER_HPP_INCLUDED */
