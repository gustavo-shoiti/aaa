#ifndef DEEP_ARCHIVE_DETAIL_HELPER_HPP_INCLUDED
#define DEEP_ARCHIVE_DETAIL_HELPER_HPP_INCLUDED

#include "deep/archive/config.hpp"
#include "deep/archive/error.hpp"

#include "deep/core/result_status.hpp"

#include <archive.h>

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

inline deep::core::result_status translate_libarchive_error(struct ::archive *a, int ret)
{
    const int en = ::archive_errno(a);
    const char * const msg = ::archive_error_string(a);

    deep::core::result_status rs;

    rs = deep::archive::error_code::generic_error;
    rs.set_argument("return_value", std::to_string(ret));
    rs.set_argument("errno", std::to_string(en));
    rs.set_argument("message", msg);

    return rs;
}

template <typename... Args>
inline struct ::archive *get_archive_pointer_argument(struct ::archive *a, Args &&...)
{
    return a;
}

template <typename Func, typename... Args>
inline std::enable_if_t<deep::core::is_invocable<Func, Args...>::value &&
                        std::is_same<int, deep::core::invoke_result_t<Func, Args...>>::value>
execute_archive_function(deep::core::result_status &rs, Func &&f, Args &&... a)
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
