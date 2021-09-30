#ifndef DEEP_POSIX_DIRECTORY_HPP_INCLUDED
#define DEEP_POSIX_DIRECTORY_HPP_INCLUDED

#include "deep/posix/descriptor.hpp"

#include "deep/core/expected.hpp"
#include "deep/core/optional.hpp"
#include "deep/core/pimpl.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_POSIX_VISIBILITY_CLASS directory
{
public:
    struct pimpl_allocator_type;

    class entity;

    directory();
    directory(directory &&) noexcept;
    ~directory();

    directory &operator=(directory &&) noexcept;

    void swap(directory &);

private:
    deep::core::pimpl::storage<directory> impl_;
};

class DEEPBASE_POSIX_VISIBILITY_CLASS directory::entity
{
public:
    struct pimpl_allocator_type;

    enum type {
        block_device        = 0x01,
        character_device    = 0x02,
        directory           = 0x04,
        named_pipe          = 0x08,
        symbolic_link       = 0x10,
        regular_file        = 0x20,
        unix_domain_socket  = 0x40,
        unknown             = 0x80
    };

    entity();
    entity(entity &&) noexcept;
    ~entity();

    entity &operator=(entity &&) noexcept;

    void swap(entity &);

    type get_type() const;
    std::string get_name();

private:
    deep::core::pimpl::storage<entity> impl_;
};

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<descriptor, deep::posix::error_code> mkdir(const char * name, const deep::core::flags<deep::posix::open_mode> &mode);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<descriptor, deep::posix::error_code> dirfd(directory &directory);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<directory, deep::posix::error_code> opendir(const char * name);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<directory, deep::posix::error_code> fdopendir(const deep::posix::descriptor &);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> closedir(directory &directory);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<char *, deep::posix::error_code> getcwd(char * buffer, std::size_t size);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<deep::core::optional<directory::entity>, deep::posix::error_code> readdir(directory &);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct is_flag<deep::posix::directory::entity::type> : std::true_type {};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_POSIX_DIRECTORY_HPP_INCLUDED */
