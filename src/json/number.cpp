#include "deep/json/number.hpp"
#include "deep/json/detail/number_impl.hpp"

namespace {

template <typename T>
bool deepjson_number_is_impl(const deep::core::pimpl_ptr<deep::json::detail::number_impl> &p)
{
    return p == nullptr || p->current_value_fits_in<T>();
}

template <typename T>
T deepjson_number_get_impl(const deep::core::pimpl_ptr<deep::json::detail::number_impl> &p)
{
    if(p == nullptr)
        return 0;

    return p->get_value<T>();
}

}

deep::json::number::number() noexcept = default;
deep::json::number::number(deep::json::number &&) noexcept = default;

deep::json::number::number(const deep::json::number &other)
    : number()
{
    if(other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

void deep::json::number::swap(deep::json::number &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

deep::json::number::~number() = default;

bool deep::json::number::is_int() const
{
    return deepjson_number_is_impl<int>(this->impl_);
}

int deep::json::number::get_int() const
{
    return deepjson_number_get_impl<int>(this->impl_);
}

bool deep::json::number::is_uint() const
{
    return deepjson_number_is_impl<unsigned int>(this->impl_);
}

unsigned int deep::json::number::get_uint() const
{
    return deepjson_number_get_impl<unsigned int>(this->impl_);
}

bool deep::json::number::is_lint() const
{
    return deepjson_number_is_impl<long int>(this->impl_);
}

long int deep::json::number::get_lint() const
{
    return deepjson_number_get_impl<long int>(this->impl_);
}

bool deep::json::number::is_ulint() const
{
    return deepjson_number_is_impl<unsigned long int>(this->impl_);
}

unsigned long int deep::json::number::get_ulint() const
{
    return deepjson_number_get_impl<unsigned long int>(this->impl_);
}

bool deep::json::number::is_llint() const
{
    return deepjson_number_is_impl<long long int>(this->impl_);
}

long long int deep::json::number::get_llint() const
{
    return deepjson_number_get_impl<long long int>(this->impl_);
}

bool deep::json::number::is_ullint() const
{
    return deepjson_number_is_impl<unsigned long long int>(this->impl_);
}

unsigned long long int deep::json::number::get_ullint() const
{
    return deepjson_number_get_impl<unsigned long long int>(this->impl_);
}

deep::json::number &deep::json::number::operator=(deep::json::number &&) noexcept = default;

deep::json::number &deep::json::number::operator=(const deep::json::number &other)
{
    deep::json::number tmp(other);
    this->swap(tmp);
    return *this;
}

void deep::json::number::set_number(long long value)
{
    this->impl_.emplace(value);
}

void deep::json::number::set_number(unsigned long long value)
{
    this->impl_.emplace(value);
}
