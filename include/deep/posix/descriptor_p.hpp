#ifndef DEEP_POSIX_DESCRIPTORP_HPP_INCLUDED
#define DEEP_POSIX_DESCRIPTORP_HPP_INCLUDED

#include "deep/posix/descriptor.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::descriptor::pimpl_allocator_type
{
    using private_type = int;

    static auto &get_storage(deep::posix::descriptor *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::descriptor *i) noexcept {
        return i->impl_;
    }
};

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_DESCRIPTORP_HPP_INCLUDED */
