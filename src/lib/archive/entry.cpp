#include "deep/archive/entry.hpp"
#include "deep/archive/detail/helper.hpp"

#include "deep/core/adjust_integral.hpp"

#include <ctime>
#include <sys/stat.h>

#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN entry_data
{
    entry_data() = default;
    entry_data(const entry_data &) = default;
    ~entry_data() = default;
    entry_data &operator=(const entry_data &) = default;

    std::string name_;
    std::size_t size_;
    deep::archive::entry_type type_;
    deep::core::flags<deep::archive::entry_permission> permissions_;

    deep::core::datetime access_time_;
    deep::core::datetime creation_time_;
    deep::core::datetime modification_time_;
    deep::core::datetime property_change_time_;

    long long id_;
    long long group_id_;
};

}

struct DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN deep::archive::entry::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<entry_data *>;

    static auto &get_storage(deep::archive::entry *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::archive::entry *i) noexcept {
        return i->impl_;
    }
};

deep::archive::entry::entry()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::archive::entry::entry(const deep::archive::entry &other)
    : entry()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new entry_data(*p_other.get());
    }
}

deep::archive::entry::~entry()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

std::string deep::archive::entry::get_name() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->name_;
}

void deep::archive::entry::set_name(const std::string &name)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->name_ = name;
}

std::size_t deep::archive::entry::get_size() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->size_;
}

void deep::archive::entry::set_size(std::size_t s)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->size_ = s;
}

deep::archive::entry_type deep::archive::entry::get_type() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->type_;
}

void deep::archive::entry::set_type(deep::archive::entry_type type)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->type_ = type;
}

deep::core::flags<deep::archive::entry_permission> deep::archive::entry::get_permissions() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->permissions_;
}

void deep::archive::entry::set_permissions(deep::core::flags<deep::archive::entry_permission> permissions)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->permissions_ = permissions;
}

deep::core::datetime deep::archive::entry::get_access_time() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->access_time_;
}

void deep::archive::entry::set_access_time(const deep::core::datetime &time)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->access_time_ = time;
}

deep::core::datetime deep::archive::entry::get_creation_time() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->creation_time_;
}

void deep::archive::entry::set_creation_time(const deep::core::datetime &time)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->creation_time_ = time;
}

deep::core::datetime deep::archive::entry::get_property_change_time() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->property_change_time_;
}

void deep::archive::entry::set_property_change_time(const deep::core::datetime &time)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->property_change_time_ = time;
}

deep::core::datetime deep::archive::entry::get_modification_time() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->modification_time_;
}

void deep::archive::entry::set_modification_time(const deep::core::datetime &time)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->modification_time_ = time;
}

long long deep::archive::entry::get_user_id() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->id_;
}

void deep::archive::entry::set_user_id(long long id)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->id_ = id;
}

long long deep::archive::entry::get_group_id() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->group_id_;
}

void deep::archive::entry::set_group_id(long long group_id)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new entry_data;

    p->group_id_ = group_id;
}

deep::archive::entry &deep::archive::entry::operator=(const deep::archive::entry &other)
{
    deep::archive::entry(other).swap(*this);
    return *this;
}

void deep::archive::entry::swap(deep::archive::entry &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
