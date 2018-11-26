#include "deep/core/result/status.hpp"

#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/static_storage.hpp"

template class deep::core::result::range<deep::core::result::status_item>;

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::result::detail::status_data
{
    deep::core::result::status::status_item_list items_;
};

namespace {

static deep::core::static_storage<deep::core::result::detail::status_data, 64> static_status_data;

deep::core::result::detail::status_data * construct()
{
    deep::core::result::detail::status_data * d = new (std::nothrow) deep::core::result::detail::status_data;
    if(d == nullptr) {
        d = static_status_data.construct();
        if(d == nullptr)
            deep::core::show_message_and_exit("Não foi possível obter um espaço estático para a construção de um status ", 1);
    }

    return d;
}

void destruct(deep::core::result::detail::status_data * status_data)
{
    if(static_status_data.contains(status_data)) {
        static_status_data.destruct(status_data);
    } else {
        delete status_data;
    }
}

}

deep::core::result::status::status() noexcept
    : impl_(construct())
{
}

deep::core::result::status::status(status &&other)
{
    this->impl_ = std::move(other.impl_);
    other.impl_ = nullptr;
}

deep::core::result::status::status(const status &other)
{
    if(other.impl_ == nullptr)
        return;

    this->impl_ = construct();
    this->impl_->items_ = other.impl_->items_;
}

deep::core::result::status::status(const status_item &item)
    : impl_(construct())
{
    if(this->impl_ == nullptr)
        return;

    this->impl_->items_.append(item);
}

deep::core::result::status &deep::core::result::status::operator=(status &&other)
{
    if(this->impl_ != nullptr)
        destruct(this->impl_);

    this->impl_ = other.impl_;
    other.impl_ = nullptr;

    return *this;
}

deep::core::result::status &deep::core::result::status::operator=(const status &other)
{
    if(this->impl_ == nullptr)
        this->impl_ = construct();

    this->impl_->items_ = other.impl_->items_;

    return *this;
}

deep::core::result::status &deep::core::result::status::operator=(const status_item &item)
{
    if(this->impl_ == nullptr)
        this->impl_ = construct();

    this->impl_->items_.clear();
    this->impl_->items_.append(item);

    return *this;
}

deep::core::result::status::~status()
{
    this->reset();
}

void deep::core::result::status::reset() noexcept
{
    if(this->impl_ != nullptr) {
        destruct(this->impl_);
        this->impl_ = nullptr;
    }
}

void deep::core::result::status::swap(deep::core::result::status &other) noexcept
{
    using std::swap;
    swap(this->impl_, other.impl_);
}

int deep::core::result::status::get_value() const noexcept
{
    return this->get_top().get_value();
}

bool deep::core::result::status::is_empty() const noexcept
{
    return this->impl_ == nullptr || this->impl_->items_.is_empty();
}

bool deep::core::result::status::has_failed() const noexcept
{
    if(this->is_empty())
        return false;

    return this->get_top().has_failed();
}

bool deep::core::result::status::has_succedded() const noexcept
{
    if(this->is_empty())
        return true;

    return this->get_top().has_succedded();
}

deep::core::result::severity deep::core::result::status::get_severity() const noexcept
{
    if(this->is_empty())
        return deep::core::result::severity::success;

    return this->get_top().get_severity();
}

const char * deep::core::result::status::get_message() const noexcept
{
    return this->get_top().get_message();
}

deep::core::result::status_item deep::core::result::status::get_top() const
{
    if(this->is_empty())
        return {};

    return *this->impl_->items_.begin();
}

void deep::core::result::status::append(deep::core::result::status_item &&item)
{
    this->impl_->items_.append(std::move(item));
}

void deep::core::result::status::append(const status_item &item)
{
    this->impl_->items_.append(item);
}

deep::core::result::status::status_item_list deep::core::result::status::get_items() const
{
    return this->impl_->items_;
}

deep::core::result::status::status_item_list &deep::core::result::status::get_item_range() noexcept
{
    return this->impl_->items_;
}

const deep::core::result::status::status_item_list &deep::core::result::status::get_item_range() const
{
    return this->impl_->items_;
}

bool deep::core::result::status::operator==(const deep::core::result::status &other) const noexcept
{
    deep::core::result::status_item this_item = this->get_top();
    deep::core::result::status_item other_item = other.get_top();

    return this_item == other_item;
}

bool deep::core::result::status::operator!=(const deep::core::result::status &other) const noexcept
{
    deep::core::result::status_item this_item = this->get_top();
    deep::core::result::status_item other_item = other.get_top();

    return this_item != other_item;
}
