#ifndef DEEP_POSIX_USER_HPP_INCLUDED
#define DEEP_POSIX_USER_HPP_INCLUDED

#include "deep/posix/config.h"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_POSIX_VISIBILITY_CLASS user
{
public:
    struct pimpl_allocator_type;

    user();
    user(const user &);
    user(user &&) noexcept;
    ~user();

    void swap(user &);

    user &operator=(const user &);
    user &operator=(const user &&) noexcept;

    bool operator==(const user &) noexcept;
    bool operator!=(const user &) noexcept;

private:
    deep::core::pimpl::storage<user> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_USER_HPP_INCLUDED */
