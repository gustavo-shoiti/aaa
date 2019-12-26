#include "deep/json/array.hpp"
#include "deep/json/detail/array_data.hpp"
#include "deep/json/value.hpp"
#include "deep/json/null.hpp"

deep::json::array::array() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::array *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::array::array(deep::json::array &&other) noexcept
    : array()
{
    this->swap(other);
}

deep::json::array::array(const deep::json::array &other)
    : array()
{
    auto &other_d = deep::core::pimpl::get(&other);

    if(other_d != nullptr)
        deep::core::pimpl::get(this) = new deep::json::detail::array_data(*other_d);
}

deep::json::array::~array()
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

bool deep::json::array::is_empty() const noexcept
{
    return this->get_size() == 0;
}

std::size_t deep::json::array::get_size() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        return 0;

    return d->values_.size();
}

deep::json::value *deep::json::array::get_data() noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr || d->values_.empty())
        return nullptr;

    return d->values_.data();
}

const deep::json::value *deep::json::array::get_data() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr || d->values_.empty())
        return nullptr;

    return d->values_.data();
}

void deep::json::array::swap(deep::json::array &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::json::array::clear() noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d != nullptr)
        d->values_.clear();
}

void deep::json::array::append(deep::json::value &&v)
{
    this->insert(this->get_size(), std::move(v));
}

void deep::json::array::append(const deep::json::value &v)
{
    this->insert(this->get_size(), v);
}

void deep::json::array::prepend(deep::json::value &&v)
{
    return this->insert(0, std::move(v));
}

void deep::json::array::prepend(const deep::json::value &v)
{
    return this->insert(0, v);
}

void deep::json::array::insert(std::size_t index, deep::json::value &&v)
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        d = new deep::json::detail::array_data;

    d->values_.insert(d->values_.begin() + index, std::move(v));
}

void deep::json::array::insert(std::size_t index, const deep::json::value &v)
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        d = new deep::json::detail::array_data;

    d->values_.insert(d->values_.begin() + index, v);
}

void deep::json::array::remove(std::size_t index)
{
    this->remove(index, 1);
}

void deep::json::array::remove(std::size_t index, std::size_t count)
{
    if(count < 1)
        return;

    deep::json::detail::array_data *d = deep::core::pimpl::get(this);

    d->values_.erase(d->values_.begin() + index, d->values_.begin() + index + count);
}

void deep::json::array::resize(std::size_t count)
{
    this->resize(count, deep::json::null());
}

void deep::json::array::resize(std::size_t count, const deep::json::value &v)
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        d = new deep::json::detail::array_data;

    d->values_.resize(count, v);
}

deep::json::array &deep::json::array::operator=(deep::json::array &&other) noexcept
{
    deep::json::array(std::move(other)).swap(*this);
    return *this;
}

deep::json::array &deep::json::array::operator=(const deep::json::array &other)
{
    deep::json::array(other).swap(*this);
    return *this;
}

deep::json::value &deep::json::array::operator[](std::size_t n) &
{
    return deep::core::pimpl::get(this)->values_[n];
}

const deep::json::value &deep::json::array::operator[](std::size_t n) const &
{
    return deep::core::pimpl::get(this)->values_[n];
}

deep::json::value &&deep::json::array::operator[](std::size_t n) &&
{
    return std::move(deep::core::pimpl::get(this)->values_[n]);
}

const deep::json::value &&deep::json::array::operator[](std::size_t n) const &&
{
    return std::move(deep::core::pimpl::get(this)->values_[n]);
}
