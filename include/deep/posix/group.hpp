#ifndef DEEP_POSIX_GROUP_HPP_INCLUDED
#define DEEP_POSIX_GROUP_HPP_INCLUDED

#include "deep/posix/config.h"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_POSIX_VISIBILITY_CLASS group
{
public:
    struct pimpl_allocator_type;

    group();
    group(const group &);
    group(group &&) noexcept;
    ~group();

    void swap(group &);

    group &operator=(const group &);
    group &operator=(const group &&) noexcept;

    bool operator==(const group &) noexcept;
    bool operator!=(const group &) noexcept;

private:
    deep::core::pimpl::storage<group> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_GROUP_HPP_INCLUDED */
