#include "deep/json/boolean.hpp"
#include "deep/json/detail/boolean_impl.hpp"

deep::json::boolean::boolean() noexcept = default;
deep::json::boolean::boolean(deep::json::boolean &&) noexcept = default;

deep::json::boolean::boolean(const deep::json::boolean &other)
    : boolean()
{
    if(other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

deep::json::boolean::~boolean() = default;

void deep::json::boolean::swap(deep::json::boolean &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

void deep::json::boolean::set_bool(bool b)
{
    this->impl_.emplace(deep::json::detail::boolean_impl(b));
}

bool deep::json::boolean::get_bool() const noexcept
{
    return this->impl_ != nullptr && this->impl_->get_bool();
}

deep::json::boolean::operator bool() const noexcept
{
    return this->get_bool();
}

deep::json::boolean &deep::json::boolean::operator=(deep::json::boolean &&) noexcept = default;

deep::json::boolean &deep::json::boolean::operator=(const deep::json::boolean &other)
{
    deep::json::boolean tmp(other);
    this->swap(tmp);
    return *this;
}

bool deep::json::boolean::operator==(const deep::json::boolean &other) const noexcept
{
    return this->get_bool() == other.get_bool();
}

bool deep::json::boolean::operator!=(const deep::json::boolean &other) const noexcept
{
    return this->get_bool() == other.get_bool();
}
