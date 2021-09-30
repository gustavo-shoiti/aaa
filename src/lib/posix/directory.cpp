#include "deep/posix/directory.hpp"
#include "deep/posix/open_p.hpp"

#include "deep/core/propagate_const.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::directory::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<::DIR *>;

    static auto &get_storage(deep::posix::directory *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::directory *i) noexcept {
        return i->impl_;
    }
};

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::directory::entity::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<::dirent *>;

    static auto &get_storage(deep::posix::directory::entity *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::directory::entity *i) noexcept {
        return i->impl_;
    }
};

deep::posix::directory::directory()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::posix::directory::directory(directory &&other) noexcept
    : directory()
{
    this->swap(other);
}

deep::posix::directory::~directory()
{
    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr) {
        ::closedir(d);
        d = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::posix::directory &deep::posix::directory::operator=(directory &&other) noexcept
{
    if (!deep::posix::closedir(*this).has_value())
        deep::core::show_message_and_exit("Não foi possível fechar um diretório no operador de atribuição 'deep::posix::directory::operator=(directory &&)'", 1);

    this->swap(other);

    return *this;
}

void deep::posix::directory::swap(directory &other)
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::posix::directory::entity::entity()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::posix::directory::entity::entity(entity &&other) noexcept
    : entity()
{
    this->swap(other);
}

deep::posix::directory::entity::~entity()
{
    deep::core::pimpl::destruct_on(this);
}

deep::posix::directory::entity &deep::posix::directory::entity::operator=(entity &&other) noexcept
{
    entity(std::move(other)).swap(*this);
    return *this;
}

void deep::posix::directory::entity::swap(entity &other)
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::posix::directory::entity::type deep::posix::directory::entity::get_type() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return deep::posix::directory::entity::type::unknown;

    switch (d->d_type) {
    case DT_BLK:
        return deep::posix::directory::entity::type::block_device;

    case DT_CHR:
        return deep::posix::directory::entity::type::character_device;

    case DT_DIR:
        return deep::posix::directory::entity::type::directory;

    case DT_FIFO:
        return deep::posix::directory::entity::type::named_pipe;

    case DT_LNK:
        return deep::posix::directory::entity::type::symbolic_link;

    case DT_REG:
        return deep::posix::directory::entity::type::regular_file;

    case DT_SOCK:
        return deep::posix::directory::entity::type::unix_domain_socket;

    case DT_UNKNOWN:
        return deep::posix::directory::entity::type::unknown;
    }

    return deep::posix::directory::entity::type::unknown;
}

std::string deep::posix::directory::entity::get_name()
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    return std::string(d->d_name);
}

deep::core::expected<deep::posix::descriptor, deep::posix::error_code> deep::posix::mkdir(const char * name, const deep::core::flags<deep::posix::open_mode> &mode)
{
    int fd = ::mkdir(name, deep::posix::detail::get_integer_posix_mode(mode));
    if (fd == -1)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return deep::posix::descriptor(fd);
}

deep::core::expected<deep::posix::descriptor, deep::posix::error_code> deep::posix::dirfd(directory &directory)
{
    auto &d = deep::core::pimpl::get(&directory);

    int fd = ::dirfd(d.get());
    if (-1 == fd)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return descriptor(fd);
}

deep::core::expected<deep::posix::directory, deep::posix::error_code> deep::posix::opendir(const char * name)
{
    ::DIR * dirp = ::opendir(name);
    if (dirp == nullptr)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    deep::posix::directory dir;
    auto &d = deep::core::pimpl::get(&dir);
    d = dirp;

#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(8, 1, 0)
    return std::move(dir);
#else
    return dir;
#endif
}

deep::core::expected<deep::posix::directory, deep::posix::error_code> deep::posix::fdopendir(const deep::posix::descriptor &descriptor)
{
    ::DIR * dirp = ::fdopendir(descriptor.get_value());
    if (dirp == nullptr)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    deep::posix::directory dir;
    auto &d = deep::core::pimpl::get(&dir);
    d = dirp;

#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(8, 1, 0)
    return std::move(dir);
#else
    return dir;
#endif
}

deep::core::expected<void, deep::posix::error_code> deep::posix::closedir(directory &directory)
{
    auto &d = deep::core::pimpl::get(&directory);
    if (d != nullptr) {
        if (-1 == ::closedir(d))
            return deep::core::make_unexpected(deep::posix::get_current_error_code());

        d = nullptr;
    }

    return {};
}

deep::core::expected<char *, deep::posix::error_code> deep::posix::getcwd(char * buffer, std::size_t size)
{
    char * path = ::getcwd(buffer, size);
    if (path == nullptr)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return path;
}

deep::core::expected<deep::core::optional<deep::posix::directory::entity>, deep::posix::error_code> deep::posix::readdir(directory &directory)
{
    auto &d = deep::core::pimpl::get(&directory);
    if (d == nullptr)
        return {};

    errno = 0;

    struct ::dirent * entp = ::readdir(d.get());
    int errno_value = errno;

    if (entp == nullptr) {
        if (errno_value != 0)
            return deep::core::make_unexpected(deep::posix::get_error_code_from_errno_value(errno_value));
        else
            return {};
    }

    deep::posix::directory::entity entity;
    deep::core::pimpl::get(&entity) = entp;

#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(8, 1, 0)
    return std::move(entity);
#else
    return entity;
#endif
}
