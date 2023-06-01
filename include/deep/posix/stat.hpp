#ifndef DEEP_POSIX_STAT_HPP_INCLUDED
#define DEEP_POSIX_STAT_HPP_INCLUDED

#include "deep/posix/descriptor.hpp"
#include "deep/posix/directory.hpp"
#include "deep/posix/user.hpp"
#include "deep/posix/group.hpp"
#include "deep/posix/stat_available.hpp"

#include "deep/core/datetime.hpp"


namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_POSIX_VISIBILITY_ENUM statat_flags
{
#ifdef DEEP_POSIX_STAT_AT_EMPTY_PATH
    at_empty_path,
#endif
#ifdef DEEP_POSIX_STAT_AT_NO_AUTOMOUNT
    at_no_automount,
#endif
    at_symlink_nofollow
};

class DEEPBASE_POSIX_VISIBILITY_CLASS status
{
public:
    struct pimpl_allocator_type;

    status();
    status(const status &);
    status(status &&) noexcept;
    ~status();

    status &operator=(const status &);
    status &operator=(status &&) noexcept;

    void swap(status &);

    std::size_t get_size() const;

    // Obtidos pelo atributo 'st_mode'
    deep::core::flags<deep::posix::directory::entity::type> get_types() const;
    deep::core::flags<deep::posix::open_mode> get_mode() const;

    user get_owner_user_id() const;
    group get_owner_group_id() const;

    deep::core::datetime get_las_access() const;
    deep::core::datetime get_last_modification() const;
    deep::core::datetime get_last_status_change() const;

private:
    deep::core::pimpl::storage<status> impl_;
};

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<status, deep::posix::error_code> stat(const char * path);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<status, deep::posix::error_code> fstat(const descriptor &descriptor);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<status, deep::posix::error_code> lstat(const char * path);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<status, deep::posix::error_code> fstatat(directory &directory, const char * path, const deep::core::flags<statat_flags> &flags);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct is_flag<deep::posix::statat_flags> : std::true_type {};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_POSIX_STAT_HPP_INCLUDED */
