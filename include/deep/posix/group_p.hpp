#ifndef DEEP_POSIX_GROUPP_HPP_INCLUDED
#define DEEP_POSIX_GROUPP_HPP_INCLUDED

#include "deep/posix/group.hpp"

#include "deep/core/propagate_const.hpp"

#include <unistd.h>

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::group::pimpl_allocator_type
{
    using private_type = ::uid_t;

    static auto &get_storage(deep::posix::group *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::group *i) noexcept {
        return i->impl_;
    }
};

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_GROUPP_HPP_INCLUDED */
