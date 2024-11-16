#include "deep/posix/descriptor.hpp"
#include "deep/posix/descriptor_p.hpp"

#include "deep/posix/open_p.hpp"

#include "deep/core/propagate_const.hpp"
#include "deep/core/variant.hpp"

#include <cstring>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

namespace {

int deep_posix_get_integer_whence(deep::posix::seek_whence whence)
{
    switch (whence)
    {
    case deep::posix::seek_whence::start:
        return SEEK_SET;
    case deep::posix::seek_whence::current:
        return SEEK_CUR;
    case deep::posix::seek_whence::end:
        return SEEK_END;
    }

    return {};
}

}

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::ipv4_socket_address::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<::sockaddr_in *>;

    static auto &get_storage(deep::posix::ipv4_socket_address *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::ipv4_socket_address *i) noexcept {
        return i->impl_;
    }
};

namespace {

struct socket_address_data
{
    enum type {
        v4,
        v6
    };

    socket_address_data(const deep::posix::socket_address::ipv4_type &ipv4)
        : type_(type::v4)
    {
        auto &d_ipv4 = deep::core::pimpl::get(&ipv4);
        std::memcpy(&this->addr_v4, d_ipv4.get(), sizeof(deep::posix::socket_address::ipv4_type::pimpl_allocator_type::private_type::element_type));
    }

    socket_address_data(const socket_address_data &other)
        : type_(other.type_)
    {
        switch(this->type_) {
        case type::v4:
            this->addr_v4 = other.addr_v4;
            break;

        case type::v6:
            this->addr_v6 = other.addr_v6;
            break;
        }
    }

    ::sockaddr * get_sock_addr_pointer()
    {
        switch (this->type_) {
        case type::v4:
            return reinterpret_cast<::sockaddr *>(&this->addr_v4);

        case type::v6:
            return reinterpret_cast<::sockaddr *>(&this->addr_v6);
        }

        return nullptr;
    }

    const ::sockaddr * get_sock_addr_pointer() const
    {
        switch (this->type_) {
        case type::v4:
            return reinterpret_cast<const ::sockaddr *>(&this->addr_v4);

        case type::v6:
            return reinterpret_cast<const ::sockaddr *>(&this->addr_v6);
        }

        return nullptr;
    }

    ::socklen_t get_addr_size() const
    {
        switch (this->type_) {
        case type::v4:
            return sizeof(this->addr_v4);

        case type::v6:
            return sizeof(this->addr_v6);
        }

        return 0;
    }

    type type_;
    union {
        ::sockaddr_in addr_v4;
        ::sockaddr_in6 addr_v6;
    };
};

constexpr int invalid_descriptor_value = -1;

}

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::socket_address::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<socket_address_data *>;

    static auto &get_storage(deep::posix::socket_address *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::socket_address *i) noexcept {
        return i->impl_;
    }
};

deep::posix::descriptor::descriptor()
{
    deep::core::pimpl::construct_on(this, invalid_descriptor_value);
}

deep::posix::descriptor::descriptor(value_type value)
{
    deep::core::pimpl::construct_on(this, value);
}

deep::posix::descriptor::descriptor(descriptor &&other) noexcept
{
    auto &d_other = deep::core::pimpl::get(&other);
    deep::core::pimpl::construct_on(this, d_other);

    d_other = invalid_descriptor_value;
}

deep::posix::descriptor::~descriptor()
{
    deep::core::pimpl::destruct_on(this);
}

deep::posix::descriptor &deep::posix::descriptor::operator=(descriptor &&other) noexcept
{
    auto &d = deep::core::pimpl::get(this);
    auto &d_other = deep::core::pimpl::get(&other);

    d = d_other;
    d_other = invalid_descriptor_value;

    return *this;
}

deep::posix::descriptor::value_type deep::posix::descriptor::get_value() const
{
    return deep::core::pimpl::get(this);
}

deep::posix::ipv4_socket_address::ipv4_socket_address()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::posix::ipv4_socket_address::ipv4_socket_address(address_type addr, port_type port)
    : ipv4_socket_address()
{
    auto &d = deep::core::pimpl::get(this);
    d = new ::sockaddr_in;

    d->sin_family = AF_INET;
    d->sin_port = htons(port);
    d->sin_addr.s_addr = htonl(addr);
}

deep::posix::ipv4_socket_address::ipv4_socket_address(ipv4_socket_address &&other) noexcept
    : ipv4_socket_address()
{
    this->swap(other);
}

deep::posix::ipv4_socket_address::ipv4_socket_address(const ipv4_socket_address &other)
    : ipv4_socket_address()
{
    auto &d = deep::core::pimpl::get(this);
    d = new ::sockaddr_in;

    auto &d_other = deep::core::pimpl::get(&other);

    std::memcpy(d.get(), d_other.get(), sizeof(pimpl_allocator_type::private_type::element_type));
}

deep::posix::ipv4_socket_address::~ipv4_socket_address()
{
    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr) {
        delete d.get();
        d = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::posix::ipv4_socket_address::address_type deep::posix::ipv4_socket_address::get_address() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    return d->sin_addr.s_addr;
}

deep::posix::ipv4_socket_address::port_type deep::posix::ipv4_socket_address::get_port() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    return d->sin_port;
}

void deep::posix::ipv4_socket_address::swap(ipv4_socket_address &other) noexcept
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::posix::socket_address::socket_address(const ipv4_type &ipv4)
{
    deep::core::pimpl::construct_on(this, new socket_address_data(ipv4));
}

deep::posix::socket_address::socket_address(socket_address &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::posix::socket_address::socket_address(const socket_address &other)
{
    auto &d = deep::core::pimpl::construct_on(this, nullptr);
    auto &d_other = deep::core::pimpl::get(&other);

    if (d_other != nullptr)
        d = new socket_address_data(*d_other);
}

deep::posix::socket_address::~socket_address()
{
    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr) {
        delete d.get();
        d = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::posix::socket_address::size deep::posix::socket_address::get_size()
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return 0;

    return d->get_addr_size();
}

void deep::posix::socket_address::swap(socket_address &other) noexcept
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

bool deep::posix::is_null(const descriptor &descriptor)
{
    return invalid_descriptor_value == deep::core::pimpl::get(&descriptor);
}

deep::core::expected<deep::posix::descriptor, deep::posix::error_code> deep::posix::open(const char * pathname, deep::core::flags<deep::posix::open_flag> flags)
{
    int value = ::open(pathname, deep::posix::detail::get_integer_posix_open_flags(flags));
    if (invalid_descriptor_value == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return descriptor{value};
}

deep::core::expected<deep::posix::descriptor, deep::posix::error_code> deep::posix::open(const char * pathname, deep::core::flags<deep::posix::open_flag> flags, deep::core::flags<deep::posix::open_mode> mode)
{
    int value = ::open(pathname, deep::posix::detail::get_integer_posix_open_flags(flags), deep::posix::detail::get_integer_posix_mode(mode));
    if (invalid_descriptor_value == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return descriptor{value};
}

deep::core::expected<deep::posix::descriptor, deep::posix::error_code> deep::posix::create(const char * pathname, deep::core::flags<deep::posix::open_mode> mode)
{
    int value = ::creat(pathname, deep::posix::detail::get_integer_posix_mode(mode));
    if (invalid_descriptor_value == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return descriptor{value};
}

deep::core::expected<deep::posix::descriptor, deep::posix::error_code> deep::posix::create_socket(int domain, int family, int protocol)
{
    int value = ::socket(domain, family, protocol);
    if (invalid_descriptor_value == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return descriptor{value};
}

deep::core::expected<void, deep::posix::error_code> deep::posix::bind(const descriptor &descriptor, const socket_address &addr)
{
    auto &d_descriptor = deep::core::pimpl::get(&descriptor);
    auto &d_addr = deep::core::pimpl::get(&addr);

    if (0 != ::bind(d_descriptor, d_addr->get_sock_addr_pointer(), d_addr->get_addr_size()))
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<void, deep::posix::error_code> deep::posix::listen(const descriptor &descriptor, int backlog)
{
    auto d = deep::core::pimpl::get(&descriptor);

    if (0 != ::listen(d, backlog))
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<deep::posix::descriptor, deep::posix::error_code> deep::posix::accept(const descriptor &descriptor, socket_address &addr)
{
    auto d = deep::core::pimpl::get(&descriptor);
    auto &sockaddr = deep::core::pimpl::get(&addr);

    ::sockaddr * addr_pointer = sockaddr->get_sock_addr_pointer();
    ::socklen_t addr_size = sockaddr->get_addr_size();

    deep::posix::descriptor::value_type value = ::accept(d, addr_pointer, &addr_size);
    if (value == -1)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return deep::posix::descriptor(value);
}

deep::core::expected<void, deep::posix::error_code> deep::posix::connect(const deep::posix::descriptor &descriptor, const socket_address &addr)
{
    auto d = deep::core::pimpl::get(&descriptor);
    auto &sockaddr = deep::core::pimpl::get(&addr);

    if (0 != ::connect(d, sockaddr->get_sock_addr_pointer(), sockaddr->get_addr_size()))
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<ssize_t, deep::posix::error_code> deep::posix::send(const descriptor &descriptor, const void * data, std::size_t size, int flags)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::ssize_t sent = ::send(d, data, size, flags);
    if (-1 == sent)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return sent;
}

deep::core::expected<ssize_t, deep::posix::error_code> deep::posix::recv(const descriptor &descriptor, void * data, std::size_t size, int flags)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::ssize_t received = ::recv(d, data, size, flags);
    if (-1 == received)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return received;
}

deep::core::expected<ssize_t, deep::posix::error_code> deep::posix::write(const descriptor &descriptor, const void * data, std::size_t size)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::ssize_t sent = ::write(d, data, size);
    if (-1 == sent)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return sent;
}

deep::core::expected<ssize_t, deep::posix::error_code> deep::posix::read(const descriptor &descriptor, void * data, std::size_t size)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::ssize_t received = ::read(d, data, size);
    if (-1 == received)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return received;
}

deep::core::expected<::off_t, deep::posix::error_code> deep::posix::seek(const descriptor &descriptor,
                                                                         ::off_t offset,
                                                                         deep::posix::seek_whence whence)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::off_t result_offset = ::lseek(d, offset, deep_posix_get_integer_whence(whence));
    if (-1 == result_offset)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return result_offset;
}

deep::core::expected<::off64_t, deep::posix::error_code> deep::posix::seek64(const descriptor &descriptor,
                                                                             ::off64_t offset,
                                                                             deep::posix::seek_whence whence)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::off64_t result_offset = ::lseek64(d, offset, deep_posix_get_integer_whence(whence));
    if (-1 == result_offset)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return result_offset;
}

deep::core::expected<ssize_t, deep::posix::error_code> deep::posix::pwrite(const descriptor &descriptor, const void * data, std::size_t size, ::off_t offset)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::ssize_t written = ::pwrite(d, data, size, offset);
    if (-1 == written)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return written;
}

deep::core::expected<ssize_t, deep::posix::error_code> deep::posix::pread(const descriptor &descriptor, void * data, std::size_t size, ::off_t offset)
{
    auto d = deep::core::pimpl::get(&descriptor);

    ::ssize_t read = ::pread(d, data, size, offset);
    if (-1 == read)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return read;
}

deep::core::expected<void, deep::posix::error_code> deep::posix::shutdown(const descriptor &descriptor, shutdown_flag flag)
{
    auto d = deep::core::pimpl::get(&descriptor);

    int integer_flags = 0;
    switch (flag) {
    case shutdown_flag::read:
        integer_flags = SHUT_RD;
        break;
    case shutdown_flag::write:
        integer_flags = SHUT_WR;
        break;
    case shutdown_flag::read_write:
        integer_flags = SHUT_RDWR;
        break;
    }

    if (::shutdown(d, integer_flags) < 0)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<void, deep::posix::error_code> deep::posix::close(descriptor &descriptor)
{
    auto &d = deep::core::pimpl::get(&descriptor);

    if (d >= 0) {
        if (::close(d) < 0)
            return deep::core::make_unexpected(deep::posix::get_current_error_code());

        d = invalid_descriptor_value;
    }

    return {};
}

deep::core::expected<void, deep::posix::error_code> deep::posix::set_socket_option(descriptor &descriptor, int level, int name, const void * data, socket_address::size size)
{
    auto d = deep::core::pimpl::get(&descriptor);

    if (-1 == ::setsockopt(d, level, name, data, size))
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

// TODO: juntar em apenas uma função a manipulação dessas flags

deep::core::expected<int, deep::posix::error_code> deep::posix::get_descriptor_flags(const descriptor &descriptor) // fcntl with get
{
    auto d = deep::core::pimpl::get(&descriptor);
    int value = ::fcntl(d, F_GETFD);

    if (-1 == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return value;
}

deep::core::expected<void, deep::posix::error_code> deep::posix::set_descriptor_flags(const descriptor &descriptor, int flags) // fcntl with set
{
    auto d = deep::core::pimpl::get(&descriptor);
    int value = ::fcntl(d, F_SETFD, flags);

    if (-1 == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<int, deep::posix::error_code> deep::posix::get_status_flags(const descriptor &descriptor) // fcntl with get
{
    auto d = deep::core::pimpl::get(&descriptor);
    int value = ::fcntl(d, F_GETFL);

    if (-1 == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return value;
}

deep::core::expected<void, deep::posix::error_code> deep::posix::set_status_flags(const descriptor &descriptor, int flags) // fcntl with set
{
    auto d = deep::core::pimpl::get(&descriptor);
    int value = ::fcntl(d, F_SETFL, flags);

    if (-1 == value)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

// end TODO

deep::core::expected<void, deep::posix::error_code> deep::posix::truncate(const char * path, std::size_t size)
{
    int ret = ::truncate(path, size);
    if (-1 == ret)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<void, deep::posix::error_code> deep::posix::ftruncate(const descriptor &descriptor, std::size_t size)
{
    const auto &d = deep::core::pimpl::get(&descriptor);

    int ret = ::ftruncate(d, size);
    if (-1 == ret)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

