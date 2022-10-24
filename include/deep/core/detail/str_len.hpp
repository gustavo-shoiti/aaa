#ifndef DEEP_CORE_DETAIL_STRLEN_HPP_INCLUDED
#define DEEP_CORE_DETAIL_STRLEN_HPP_INCLUDED

#include "deep/core/config.h"

#include <cstddef>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr std::size_t str_len(const char *str) {
    std::size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }

    return len;
}

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_STRLEN_HPP_INCLUDED */
