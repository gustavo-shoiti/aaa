#ifndef DEEP_POSIX_OPENP_HPP_INCLUDED
#define DEEP_POSIX_OPENP_HPP_INCLUDED

#include "deep/posix/open.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

DEEPBASE_POSIX_VISIBILITY_HIDDEN int get_integer_posix_mode(const deep::core::flags<deep::posix::open_mode> &flags);
DEEPBASE_POSIX_VISIBILITY_HIDDEN int get_integer_posix_open_flags(const deep::core::flags<deep::posix::open_flag> &flags);

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_OPENP_HPP_INCLUDED */
