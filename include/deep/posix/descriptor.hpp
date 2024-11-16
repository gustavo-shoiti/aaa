#ifndef DEEP_POSIX_DESCRIPTOR_HPP_INCLUDED
#define DEEP_POSIX_DESCRIPTOR_HPP_INCLUDED

#include "deep/posix/error_code.hpp"
#include "deep/posix/open.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/expected.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_POSIX_VISIBILITY_ENUM shutdown_flag
{
    read,
    write,
    read_write
};

enum class DEEPBASE_POSIX_VISIBILITY_ENUM seek_whence
{
    start,
    current,
    end
};

class DEEPBASE_POSIX_VISIBILITY_CLASS descriptor
{
public:
    struct pimpl_allocator_type;

    using value_type    = int;

    descriptor();
    descriptor(value_type value);
    descriptor(descriptor &&) noexcept;
    ~descriptor();

    descriptor &operator=(descriptor &&other) noexcept;

    value_type get_value() const;

private:
    deep::core::pimpl::storage<descriptor> impl_;
};

class DEEPBASE_POSIX_VISIBILITY_CLASS ipv4_socket_address
{
public:
    struct pimpl_allocator_type;

    using address_type  = std::uint32_t;
    using port_type     = std::uint16_t;

    ipv4_socket_address(address_type addr, port_type port);
    ipv4_socket_address(ipv4_socket_address &&) noexcept;
    ipv4_socket_address(const ipv4_socket_address &);
    ~ipv4_socket_address();

    address_type get_address() const;
    port_type get_port() const;

    void swap(ipv4_socket_address &other) noexcept;

private:
    ipv4_socket_address();

    deep::core::pimpl::storage<ipv4_socket_address> impl_;
};

class DEEPBASE_POSIX_VISIBILITY_CLASS socket_address
{
public:
    using size = unsigned int;

    struct pimpl_allocator_type;

    using ipv4_type = ipv4_socket_address;

    socket_address(const ipv4_type &ipv4);
    socket_address(socket_address &&) noexcept;
    socket_address(const socket_address &);
    ~socket_address();

    size get_size();

    void swap(socket_address &other) noexcept;

private:
    deep::core::pimpl::storage<socket_address> impl_;
};

DEEPBASE_POSIX_VISIBILITY_FUNCTION bool is_null(const descriptor &descriptor);

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<descriptor, deep::posix::error_code> open(const char * pathname, deep::core::flags<deep::posix::open_flag> flags);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<descriptor, deep::posix::error_code> open(const char * pathname, deep::core::flags<deep::posix::open_flag> flags, deep::core::flags<deep::posix::open_mode> mode);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<descriptor, deep::posix::error_code> create(const char * pathname, deep::core::flags<deep::posix::open_mode> mode);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<descriptor, deep::posix::error_code> create_socket(int domain, int family, int protocol);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> bind(const descriptor &descriptor, const socket_address &addr);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> listen(const descriptor &descriptor, int backlog);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<descriptor, deep::posix::error_code> accept(const descriptor &descriptor, socket_address &addr);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> connect(const descriptor &descriptor, const socket_address &addr);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<ssize_t, deep::posix::error_code> send(const descriptor &descriptor, const void * data, std::size_t size, int flags = 0);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<ssize_t, deep::posix::error_code> recv(const descriptor &descriptor, void * data, std::size_t size, int flags = 0);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<ssize_t, deep::posix::error_code> write(const descriptor &descriptor, const void * data, std::size_t size);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<ssize_t, deep::posix::error_code> read(const descriptor &descriptor, void * data, std::size_t size);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<::off_t, deep::posix::error_code> seek(const descriptor &descriptor, ::off_t offset, deep::posix::seek_whence whence);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<::off64_t, deep::posix::error_code> seek64(const descriptor &descriptor, ::off64_t offset, deep::posix::seek_whence whence);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<ssize_t, deep::posix::error_code> pwrite(const descriptor &descriptor, const void * data, std::size_t size, ::off_t offset);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<ssize_t, deep::posix::error_code> pread(const descriptor &descriptor, void * data, std::size_t size, ::off_t offset);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> shutdown(const descriptor &descriptor, shutdown_flag flag);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> close(descriptor &d);
//DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> get_socket_option(const descriptor &descriptor, int level, int name, const void * data, std::size_t size);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> set_socket_option(descriptor &descriptor, int level, int name, const void * data, socket_address::size size);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<int, deep::posix::error_code> get_descriptor_flags(const descriptor &d); // fcntl with get
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> set_descriptor_flags(const descriptor &descriptor, int flags); //fcntl with set
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<int, deep::posix::error_code> get_status_flags(const descriptor &d); // fcntl with get
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> set_status_flags(const descriptor &descriptor, int flags); //fcntl with set
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> truncate(const char * path, std::size_t size);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> ftruncate(const descriptor &descriptor, std::size_t size);


DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_DESCRIPTOR_HPP_INCLUDED */
