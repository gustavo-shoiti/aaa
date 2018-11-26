#include "deep/core/result/status_item.hpp"
#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/static_storage.hpp"

#include <cstring>
#include <memory>

template class deep::core::result::range<deep::core::result::argument>;

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::detail::result::status_item_data
{
    int value_;
    deep::core::result::severity severity_;
    const deep::core::result::category * category_;
    deep::core::result::status_item::argument_list arguments_;
};

namespace {

class DEEPBASE_CORE_VISIBILITY_HIDDEN generic_status : public deep::core::result::category
{
public:
    ~generic_status();

    static constexpr deep::core::result::status_code<generic_status, 1> null_status{};

    const char * get_name() const noexcept {
        return "generic-status";
    }

    const char * get_message(deep::core::result::severity severity, int) const noexcept {
        switch(severity) {
        case deep::core::result::severity::success:
            return "Success";
        case deep::core::result::severity::warning:
            return "Warning";
        case deep::core::result::severity::error:
            return "Error";
        }

        this->item_not_found();
    }

    deep::core::result::category::id_value get_id() const noexcept {
        static char p;
        return reinterpret_cast<deep::core::result::category::id_value>(&p);
    }

    static deep::core::result::status_item create_success_status() noexcept {
        deep::core::result::status_item item(null_status);
        item.set_severity(deep::core::result::severity::success);
        return item;
    }

private:
    friend deep::core::result::status_item;
    static generic_status &instance() noexcept {
        static generic_status p;
        return p;
    }
};

deep::core::static_storage<deep::core::detail::result::status_item_data, 64> static_data_impl;

void destruct_status_item_impl(deep::core::detail::result::status_item_data *&ptr)
{
    if(ptr != nullptr && !static_data_impl.contains(ptr))
        delete ptr;

    ptr = nullptr;
}

}

generic_status::~generic_status()
{
}


deep::core::result::status_item::status_item() noexcept
    : status_item(generic_status::create_success_status())
{
}

deep::core::result::status_item::status_item(status_item &&other) noexcept
    : impl_(other.impl_)
{
    other.impl_ = nullptr;
}

deep::core::result::status_item::status_item(const status_item &other) noexcept
{
    this->impl_ = construct(other.get_value(), other.get_category());
    this->impl_->severity_ = other.get_severity();
    this->impl_->arguments_ = other.impl_->arguments_;
}

deep::core::result::status_item &deep::core::result::status_item::operator=(status_item &&other) noexcept
{
    //if(this->impl_ != nullptr && !static_data_impl.contains(this->impl_)) {
    //    delete this->impl_;
    //    this->impl_ = nullptr;
    //}

    destruct_status_item_impl(this->impl_);

    this->impl_ = other.impl_;
    other.impl_ = nullptr;

    return *this;
}

deep::core::result::status_item &deep::core::result::status_item::operator=(const status_item &other) noexcept
{
    if(this->impl_ != nullptr && !static_data_impl.contains(this->impl_))
        delete this->impl_;

    this->impl_ = construct(other.impl_->value_, other.get_category());

    this->impl_->value_ = other.impl_->value_;
    this->impl_->category_ = other.impl_->category_;
    this->impl_->severity_ = other.impl_->severity_;
    this->impl_->arguments_ = other.impl_->arguments_;

    return *this;
}

deep::core::result::status_item::~status_item()
{
    if(this->impl_ == nullptr)
        return;

    if(static_data_impl.contains(this->impl_))
        static_data_impl.destruct(this->impl_);
    else
        delete this->impl_;

    this->impl_ = nullptr;
}

deep::core::detail::result::status_item_data * deep::core::result::status_item::construct(int value, const category &category)
{
    deep::core::detail::result::status_item_data * d = new (std::nothrow) deep::core::detail::result::status_item_data;
    if(d == nullptr) {
        d = static_data_impl.construct();

        if(d == nullptr)
            deep::core::show_message_and_exit("Não foi possível construir um novo 'status item'", 1);
    }

    d->value_ = value;
    d->category_ = &category;
    d->severity_ = deep::core::result::severity::error;

    return d;
}

void deep::core::result::status_item::reset() noexcept
{
    //if(this->impl_ != nullptr && !static_data_impl.contains(this->impl_)) {
    //    delete this->impl_;
    //    this->impl_ = nullptr;
    //}
    destruct_status_item_impl(this->impl_);
    *this = generic_status::create_success_status();
}

void deep::core::result::status_item::swap(status_item &other) noexcept
{        
    std::swap(this->impl_, other.impl_);
}

bool deep::core::result::status_item::has_succedded() const noexcept
{
    return this->impl_->severity_ == deep::core::result::severity::success;
}

bool deep::core::result::status_item::has_failed() const noexcept
{
    return this->impl_->severity_ == deep::core::result::severity::error;
}

int deep::core::result::status_item::get_value() const noexcept
{
    return this->impl_->value_;
}

const deep::core::result::category &deep::core::result::status_item::get_category() const noexcept
{
    return *this->impl_->category_;
}

const char * deep::core::result::status_item::get_message() const noexcept
{
    return this->impl_->category_->get_message(this->impl_->severity_, this->impl_->value_);
}

void deep::core::result::status_item::set_severity(severity severity) noexcept
{
    if(this->impl_ == nullptr)
        *this = generic_status::create_success_status();

    this->impl_->severity_ = severity;
}

deep::core::result::severity deep::core::result::status_item::get_severity() const noexcept
{
    return this->impl_->severity_;
}

void deep::core::result::status_item::set_argument(const char * name, const char * value) noexcept
{
    if(this->impl_ == nullptr)
        *this = generic_status::create_success_status();

    this->impl_->arguments_.append(deep::core::result::argument(name, value));
}

void deep::core::result::status_item::set_argument(const std::string &name, const std::string &value)
{
    this->set_argument(name.data(), value.data());
}

void deep::core::result::status_item::set_arguments(const std::unordered_map<std::string, std::string> &arguments)
{
    if(this->impl_ != nullptr)
        this->impl_->arguments_.clear();

    for(decltype(auto) arg : arguments)
        this->set_argument(arg.first.data(), arg.second.data());
}

deep::core::result::status_item::argument_list deep::core::result::status_item::get_arguments() noexcept
{
    return this->impl_->arguments_;
}

deep::core::result::status_item::argument_list &deep::core::result::status_item::get_argument_range() noexcept
{
    return this->impl_->arguments_;
}

const deep::core::result::status_item::argument_list &deep::core::result::status_item::get_argument_range() const noexcept
{
    return this->impl_->arguments_;
}

const char * deep::core::result::status_item::get_argument_value(const std::string &name)
{
    for(decltype(auto) it : this->impl_->arguments_)
        if(std::strcmp(it.get_name(), name.data()) == 0)
            return it.get_value();

    return "";
}

bool deep::core::result::status_item::operator==(const deep::core::result::status_item &other) const noexcept
{
    return this->impl_->category_->get_id() == other.impl_->category_->get_id() &&
           this->impl_->value_ == other.impl_->value_;
}

bool deep::core::result::status_item::operator!=(const deep::core::result::status_item &other) const noexcept
{
    return this->impl_->category_->get_id() != other.impl_->category_->get_id() ||
           this->impl_->value_ != other.impl_->value_;
}

