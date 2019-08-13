#include "deep/archive/entry.hpp"
#include "deep/archive/detail/helper.hpp"

#include "deep/core/adjust_integral.hpp"

#include <ctime>
#include <sys/stat.h>

struct DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN deep::archive::entry::data
{
    static data *ensure_created(deep::core::pimpl_ptr<data> &p) {
        if(p != nullptr)
            return p.get();

        return p.emplace();
    }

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

deep::archive::entry::entry() = default;

deep::archive::entry::entry(const deep::archive::entry &other)
{
    if (other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

deep::archive::entry::~entry() = default;

void deep::archive::entry::swap(deep::archive::entry &other) noexcept
{
    using std::swap;
    swap(this->impl_, other.impl_);
}

std::string deep::archive::entry::get_name() const
{
    if (this->impl_ == nullptr)
        return {};

    return this->impl_->name_;
}

void deep::archive::entry::set_name(const std::string &name)
{
    deep::archive::entry::data::ensure_created(this->impl_)->name_ = name;
}

std::size_t deep::archive::entry::get_size() const
{
    if (this->impl_ == nullptr)
        return 0;

    return this->impl_->size_;
}

void deep::archive::entry::set_size(std::size_t s)
{
    deep::archive::entry::data::ensure_created(this->impl_)->size_ = s;
}

deep::archive::entry_type deep::archive::entry::get_type() const
{
    if (this->impl_ == nullptr)
        return {};

    return this->impl_->type_;
}

void deep::archive::entry::set_type(deep::archive::entry_type type)
{
    deep::archive::entry::data::ensure_created(this->impl_)->type_ = type;
}

deep::core::flags<deep::archive::entry_permission> deep::archive::entry::get_permissions() const
{
    if (this->impl_ == nullptr)
        return {};

    return this->impl_->permissions_;
}

void deep::archive::entry::set_permissions(deep::core::flags<deep::archive::entry_permission> permissions)
{
    deep::archive::entry::data::ensure_created(this->impl_)->permissions_ = permissions;
}

deep::core::datetime deep::archive::entry::get_access_time() const
{
    if (this->impl_ == nullptr)
        return {};

    return this->impl_->access_time_;
}

void deep::archive::entry::set_access_time(const deep::core::datetime &time)
{
    deep::archive::entry::data::ensure_created(this->impl_)->access_time_ = time;
}

deep::core::datetime deep::archive::entry::get_creation_time() const
{
    if (this->impl_ == nullptr)
        return {};

    return this->impl_->creation_time_;
}

void deep::archive::entry::set_creation_time(const deep::core::datetime &time)
{
    deep::archive::entry::data::ensure_created(this->impl_)->creation_time_ = time;
}

deep::core::datetime deep::archive::entry::get_property_change_time() const
{
    if (this->impl_ == nullptr)
        return {};

    return this->impl_->property_change_time_;
}

void deep::archive::entry::set_property_change_time(const deep::core::datetime &time)
{
    deep::archive::entry::data::ensure_created(this->impl_)->property_change_time_ = time;
}

deep::core::datetime deep::archive::entry::get_modification_time() const
{
    if (this->impl_ == nullptr)
        return {};

    return this->impl_->modification_time_;
}

void deep::archive::entry::set_modification_time(const deep::core::datetime &time)
{
    deep::archive::entry::data::ensure_created(this->impl_)->modification_time_ = time;
}

long long deep::archive::entry::get_user_id() const
{
    if (this->impl_ == nullptr)
        return 0;

    return this->impl_->id_;
}

void deep::archive::entry::set_user_id(long long id)
{
    deep::archive::entry::data::ensure_created(this->impl_)->id_ = id;
}

long long deep::archive::entry::get_group_id() const
{
    if (this->impl_ == nullptr)
        return 0;

    return this->impl_->group_id_;
}

void deep::archive::entry::set_group_id(long long group_id)
{
    deep::archive::entry::data::ensure_created(this->impl_)->group_id_ = group_id;
}

deep::archive::entry &deep::archive::entry::operator=(const deep::archive::entry &other) noexcept
{
    deep::archive::entry tmp(other);
    this->swap(tmp);
    return *this;
}
