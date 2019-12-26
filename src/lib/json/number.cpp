#include "deep/json/number.hpp"
#include "deep/json/detail/number_data.hpp"

deep::json::number::number() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::number *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::number::number(deep::json::number &&other) noexcept
    : number()
{
    deep::core::pimpl::get(this) = std::move(deep::core::pimpl::get(&other));
}

deep::json::number::number(const deep::json::number &other)
    : number()
{
    auto &other_d = deep::core::pimpl::get(&other);

    if(other_d != nullptr)
        deep::core::pimpl::get(this) = new deep::json::detail::number_data(*other_d);
}

deep::json::number::~number()
{
    {
        auto &d = deep::core::pimpl::get(this);

        if(d == nullptr) {
            delete d.get();
            d = nullptr;
        }
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::json::number::swap(deep::json::number &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

signed long long int deep::json::number::get_integer() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        return 0;

    return d->value_;
}

void deep::json::number::set_integer(signed long long int n)
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        d = new deep::json::detail::number_data;

    d->value_ = n;
}

deep::json::number &deep::json::number::operator=(deep::json::number &&other) noexcept
{
    deep::json::number(std::move(other)).swap(*this);
    return *this;
}

deep::json::number &deep::json::number::operator=(const deep::json::number &other)
{
    deep::json::number(other).swap(*this);
    return *this;
}
