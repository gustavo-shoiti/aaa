#include "deep/json/boolean.hpp"
#include "deep/json/detail/boolean_data.hpp"

#include "deep/core/utility.hpp"

deep::json::boolean::boolean() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::boolean *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::boolean::boolean(deep::json::boolean &&other) noexcept
    : boolean()
{
    this->swap(other);
}

deep::json::boolean::boolean(const deep::json::boolean &other)
    : boolean()
{
    auto &other_d = deep::core::pimpl::get(&other);

    if(other_d != nullptr)
        deep::core::pimpl::get(this) = new deep::json::detail::boolean_data(*other_d);
}

deep::json::boolean::~boolean()
{
    {
        auto &d = deep::core::pimpl::get(this);

        if(d != nullptr) {
            delete d.get();
            d = nullptr;
        }
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::json::boolean::swap(deep::json::boolean &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::json::boolean::set_bool(bool b)
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr && b)
        d = new deep::json::detail::boolean_data;

    if(d != nullptr)
        d->b_ = b;
}

bool deep::json::boolean::get_bool() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    return d != nullptr && d->b_;
}

deep::json::boolean::operator bool() const noexcept
{
    return this->get_bool();
}

deep::json::boolean &deep::json::boolean::operator=(deep::json::boolean &&other) noexcept
{
    deep::json::boolean(std::move(other)).swap(*this);
    return *this;
}

deep::json::boolean &deep::json::boolean::operator=(const deep::json::boolean &other)
{
    deep::json::boolean(other).swap(*this);
    return *this;
}
