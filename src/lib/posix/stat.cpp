#include "deep/posix/stat.hpp"

#include "deep/posix/descriptor_p.hpp"
#include "deep/posix/directory.hpp"
#include "deep/posix/user_p.hpp"
#include "deep/posix/group_p.hpp"

#include "deep/core/propagate_const.hpp"

#include <cstring>

#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

namespace {

int get_statat_flags(const deep::core::flags<deep::posix::statat_flags> &flags)
{
    int value = 0;

#ifdef DEEP_POSIX_STAT_AT_EMPTY_PATH
    if (flags & deep::posix::statat_flags::at_empty_path)
        value = AT_EMPTY_PATH;
#endif

#ifdef DEEP_POSIX_STAT_AT_NO_AUTOMOUNT
    if (flags & deep::posix::statat_flags::at_no_automount)
        value = AT_NO_AUTOMOUNT;
#endif

    if (flags & deep::posix::statat_flags::at_symlink_nofollow)
        value = AT_SYMLINK_NOFOLLOW;

    return value;
}

deep::core::datetime get_datetime_from_timespec(const ::timespec &t)
{
    std::uint64_t msecs = t.tv_sec * 1000;

    if (t.tv_nsec > 10e9) {
        std::uint64_t adjust = t.tv_nsec / 10e6;
        msecs += adjust;
    }

    return deep::core::datetime::from_msecs_since_epoch(msecs);
}

}

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::status::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<struct ::stat *>;

    static auto &get_storage(deep::posix::status *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::status *i) noexcept {
        return i->impl_;
    }
};

deep::posix::status::status()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::posix::status::status(const status &other)
    : status()
{
    auto &d_other = deep::core::pimpl::get(&other);
    if (d_other != nullptr) {
        auto &d = deep::core::pimpl::get(this);
        d = new struct ::stat();

        // A ::stat não tem nenhum ponteiro, por isso foi possível fazer a cópia
        std::memcpy(d.get(), d_other.get(), sizeof(struct ::stat));
    }
}

deep::posix::status::status(status &&other) noexcept
    : status()
{
    this->swap(other);
}

deep::posix::status::~status()
{
    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr) {
        delete d.get();
        d = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::posix::status &deep::posix::status::operator=(const status &other)
{
    status(other).swap(*this);
    return *this;
}

deep::posix::status &deep::posix::status::operator=(status &&other) noexcept
{
    status(std::move(other)).swap(*this);
    return *this;
}

void deep::posix::status::swap(status &other)
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

std::size_t deep::posix::status::get_size() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return 0;

    return d->st_size;
}

deep::core::flags<deep::posix::directory::entity::type> deep::posix::status::get_types() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    deep::core::flags<deep::posix::directory::entity::type> flags;

    if (S_ISREG(d->st_mode))
        flags |= deep::posix::directory::entity::type::regular_file;

    if (S_ISDIR(d->st_mode))
        flags |= deep::posix::directory::entity::type::directory;

    if (S_ISCHR(d->st_mode))
        flags |= deep::posix::directory::entity::type::character_device;

    if (S_ISBLK(d->st_mode))
        flags |= deep::posix::directory::entity::type::block_device;

    if (S_ISFIFO(d->st_mode))
        flags |= deep::posix::directory::entity::type::named_pipe;

    if (S_ISLNK(d->st_mode))
        flags |= deep::posix::directory::entity::type::symbolic_link;

    if (S_ISSOCK(d->st_mode))
        flags |= deep::posix::directory::entity::type::unix_domain_socket;

    return flags;
}

deep::core::flags<deep::posix::open_mode> deep::posix::status::get_mode() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    deep::core::flags<deep::posix::open_mode> flags;

    if (d->st_mode & S_IRWXU)
        flags |= deep::posix::open_mode::irwxu;

    if (d->st_mode & S_IRUSR)
        flags |= deep::posix::open_mode::irusr;

    if (d->st_mode & S_IWUSR)
        flags |= deep::posix::open_mode::iwusr;

    if (d->st_mode & S_IXUSR)
        flags |= deep::posix::open_mode::ixusr;

    if (d->st_mode & S_IRWXG)
        flags |= deep::posix::open_mode::irwxg;

    if (d->st_mode & S_IRGRP)
        flags |= deep::posix::open_mode::irgrp;

    if (d->st_mode & S_IWGRP)
        flags |= deep::posix::open_mode::iwgrp;

    if (d->st_mode & S_IXGRP)
        flags |= deep::posix::open_mode::ixgrp;

    if (d->st_mode & S_IRWXO)
        flags |= deep::posix::open_mode::irwxo;

    if (d->st_mode & S_IROTH)
        flags |= deep::posix::open_mode::iroth;

    if (d->st_mode & S_IWOTH)
        flags |= deep::posix::open_mode::iwoth;

    if (d->st_mode & S_IXOTH)
        flags |= deep::posix::open_mode::ixoth;

    if (d->st_mode & S_ISUID)
        flags |= deep::posix::open_mode::isuid;

    if (d->st_mode & S_ISGID)
        flags |= deep::posix::open_mode::isgid;

    if (d->st_mode & S_ISVTX)
        flags |= deep::posix::open_mode::isvtx;

    return flags;
}

deep::posix::user deep::posix::status::get_owner_user_id() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    deep::posix::user user;
    auto &user_d = deep::core::pimpl::get(&user);
    user_d = d->st_uid;

    return user;
}

deep::posix::group deep::posix::status::get_owner_group_id() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    deep::posix::group group;
    auto &group_d = deep::core::pimpl::get(&group);
    group_d = d->st_gid;

    return group;
}

deep::core::datetime deep::posix::status::get_las_access() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    return get_datetime_from_timespec(d->st_atim);
}

deep::core::datetime deep::posix::status::get_last_modification() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    return get_datetime_from_timespec(d->st_mtim);
}

deep::core::datetime deep::posix::status::get_last_status_change() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        return {};

    return get_datetime_from_timespec(d->st_ctim);
}

deep::core::expected<deep::posix::status, deep::posix::error_code> deep::posix::stat(const char * path)
{
    deep::posix::status status;
    auto &d = deep::core::pimpl::get(&status);
    d = new struct ::stat();

    int ret = ::stat(path, d.get());
    if (-1 == ret)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return status;
}

deep::core::expected<deep::posix::status, deep::posix::error_code> deep::posix::fstat(const descriptor &descriptor)
{
    deep::posix::status status;
    auto &d = deep::core::pimpl::get(&status);
    d = new struct ::stat();

    auto &descriptor_d = deep::core::pimpl::get(&descriptor);

    int ret = ::fstat(descriptor_d, d.get());
    if (-1 == ret)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return status;
}

deep::core::expected<deep::posix::status, deep::posix::error_code> deep::posix::lstat(const char * path)
{
    deep::posix::status status;
    auto &d = deep::core::pimpl::get(&status);
    d = new struct ::stat();

    int ret = ::lstat(path, d.get());
    if (-1 == ret)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return status;
}

deep::core::expected<deep::posix::status, deep::posix::error_code> deep::posix::fstatat(directory &directory, const char * path, const deep::core::flags<statat_flags> &flags)
{
    deep::posix::status status;
    auto &d = deep::core::pimpl::get(&status);
    d = new struct ::stat();

    auto descriptor = deep::posix::dirfd(directory);
    if (!descriptor.has_value())
        return deep::core::make_unexpected(descriptor.error());

    auto descriptor_d = deep::core::pimpl::get(&(*descriptor));

    int ret = :: fstatat(descriptor_d, path, d.get(), get_statat_flags(flags));
    if (-1 == ret)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return status;
}
