#include "deep/json/value.hpp"
#include "deep/json/status_code.hpp"
#include "deep/json/null.hpp"
#include "deep/json/string.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/number.hpp"
#include "deep/json/array.hpp"
#include "deep/json/object.hpp"
#include "deep/json/detail/value_impl.hpp"
#include "deep/json/detail/string_impl.hpp"
#include "deep/json/detail/boolean_impl.hpp"
#include "deep/json/detail/number_impl.hpp"
#include "deep/json/detail/array_impl.hpp"
#include "deep/json/detail/object_impl.hpp"

deep::json::value::value() noexcept = default;
deep::json::value::value(deep::json::value &&) noexcept = default;

deep::json::value::value(const deep::json::value &other)
    : value()
{
    if(other.impl_ == nullptr)
        return;

    this->impl_ = other.impl_->copy_to_pimpl_of_base();
}

deep::json::value::value(deep::json::null &&) noexcept
    : value()
{
}

deep::json::value::value(const deep::json::null &)
    : value()
{
}

deep::json::value::value(deep::json::string &&str) noexcept
    : impl_(std::move(str.impl_))
{
}

deep::json::value::value(const deep::json::string &str)
    : impl_(str.impl_->copy_to_pimpl_of_base())
{
}

deep::json::value::value(deep::json::boolean &&b) noexcept
    : impl_(std::move(b.impl_))
{
}

deep::json::value::value(const deep::json::boolean &b)
    : impl_(b.impl_->copy_to_pimpl_of_base())
{
}

deep::json::value::value(deep::json::number &&n) noexcept
    : impl_(std::move(n.impl_))
{
}

deep::json::value::value(const deep::json::number &n)
    : impl_(n.impl_->copy_to_pimpl_of_base())
{
}

deep::json::value::value(deep::json::array &&a) noexcept
    : impl_(std::move(a.impl_))
{
}

deep::json::value::value(const deep::json::array &a)
    : impl_(a.impl_->copy_to_pimpl_of_base())
{
}

deep::json::value::value(deep::json::object &&obj) noexcept
    : impl_(std::move(obj.impl_))
{
}

deep::json::value::value(const deep::json::object &obj)
    : impl_(obj.impl_->copy_to_pimpl_of_base())
{
}

void deep::json::value::swap(deep::json::value &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

deep::json::value::~value() = default;

bool deep::json::value::is_null() const noexcept
{
    return this->impl_ == nullptr;
}

deep::json::null deep::json::value::to_null() const
{
    return {};
}

bool deep::json::value::is_string() const noexcept
{
    return this->impl_ != nullptr && this->impl_->get_type() == deep::json::detail::value_type::string;
}

deep::json::string deep::json::value::to_string() const
{
    deep::json::string str;

    if(this->is_string())
        str.impl_.emplace(static_cast<const deep::json::detail::string_impl &>(*this->impl_.get()));

    return str;
}

bool deep::json::value::is_boolean() const noexcept
{
    return this->impl_ != nullptr && this->impl_->get_type() == deep::json::detail::value_type::boolean;
}

deep::json::boolean deep::json::value::to_boolean() const
{
    deep::json::boolean b;

    if(this->is_boolean())
        b.impl_.emplace(static_cast<const deep::json::detail::boolean_impl &>(*this->impl_.get()));

    return b;
}

bool deep::json::value::is_number() const noexcept
{
    return this->impl_ != nullptr && this->impl_->get_type() == deep::json::detail::value_type::number;
}

deep::json::number deep::json::value::to_number() const
{
    deep::json::number n;

    if(this->is_number())
        n.impl_.emplace(static_cast<const deep::json::detail::number_impl &>(*this->impl_.get()));

    return n;
}

bool deep::json::value::is_array() const noexcept
{
    return this->impl_ != nullptr && this->impl_->get_type() == deep::json::detail::value_type::array;
}

deep::json::array deep::json::value::to_array() const
{
    deep::json::array a;

    if(this->is_array())
        a.impl_.emplace(static_cast<const deep::json::detail::array_impl &>(*this->impl_.get()));

    return a;
}

bool deep::json::value::is_object() const noexcept
{
    return this->impl_ != nullptr && this->impl_->get_type() == deep::json::detail::value_type::object;
}

deep::json::object deep::json::value::to_object() const
{
    deep::json::object obj;

    if(this->is_object())
        obj.impl_.emplace(static_cast<const deep::json::detail::object_impl &>(*this->impl_.get()));

    return obj;
}

deep::json::value &deep::json::value::operator=(deep::json::value &&) noexcept = default;

deep::json::value &deep::json::value::operator=(const deep::json::value &other)
{
    deep::json::value tmp(other);
    this->swap(tmp);
    return *this;
}
