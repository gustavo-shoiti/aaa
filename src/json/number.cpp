#include "deep/json/number.hpp"
#include "deep/json/status_code.hpp"

#include "deep/core/variant.hpp"

#include <limits>

namespace {

template <typename ReqType>
struct get_value
{
    template <typename ActualType>
    ReqType operator()(ActualType value) const
    {
        return static_cast<ReqType>(value);
    }
};

template <typename T>
struct is_value
{
    template <typename E>
    std::enable_if_t<
        (std::is_unsigned<E>::value == std::is_unsigned<T>::value) && (std::is_signed<E>::value == std::is_signed<T>::value),
        bool
    > operator()(E value) const
    {
        return value >= std::numeric_limits<T>::lowest() && value <= std::numeric_limits<T>::max();
    }

    template <typename E>
    std::enable_if_t<
        std::is_unsigned<T>::value && std::is_signed<E>::value,
        bool
    > operator()(E value) const
    {
        if (value < 0)
            return false;

        return static_cast<std::make_unsigned_t<E>>(value) <= std::numeric_limits<T>::max();
    }
    
    template <typename E>
    std::enable_if_t<
        std::is_signed<T>::value && std::is_unsigned<E>::value,
        bool
    > operator()(E value) const
    {
        return value <= static_cast<std::make_unsigned_t<T>>(std::numeric_limits<T>::max());
    }
};

}

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::number::data
{
    deep::core::variant<int, unsigned int, long int, unsigned long int, long long int, unsigned long long int> tipo_;
};

deep::json::number::number() = default;
deep::json::number::number(deep::json::number &&) = default;
deep::json::number::number(const deep::json::number &) = default;
deep::json::number::~number() noexcept = default;

void deep::json::number::set_number(int value) noexcept { this->impl_->tipo_ = value; }

void deep::json::number::set_number(unsigned int value) noexcept { this->impl_->tipo_ = value; }

void deep::json::number::set_number(long int value) noexcept { this->impl_->tipo_ = value; }

void deep::json::number::set_number(unsigned long int value) noexcept { this->impl_->tipo_ = value; }

void deep::json::number::set_number(long long int value) noexcept { this->impl_->tipo_ = value; }

void deep::json::number::set_number(unsigned long long int value) noexcept { this->impl_->tipo_ = value; }

bool deep::json::number::is_int() const noexcept
{
    return deep::core::visit(is_value<int>(), this->impl_->tipo_);
}

int deep::json::number::get_int() const
{
    return deep::core::visit(get_value<int>(), this->impl_->tipo_);
}

bool deep::json::number::is_uint() const noexcept
{
    return deep::core::visit(is_value<unsigned int>(), this->impl_->tipo_);
}

unsigned int deep::json::number::get_uint() const
{
    return deep::core::visit(get_value<unsigned int>(), this->impl_->tipo_);
}

bool deep::json::number::is_lint() const noexcept
{
    return deep::core::visit(is_value<long int>(), this->impl_->tipo_);
}

long int deep::json::number::get_lint() const
{
    return deep::core::visit(get_value<long int>(), this->impl_->tipo_);
}

bool deep::json::number::is_ulint() const noexcept
{
    return deep::core::visit(is_value<unsigned long int>(), this->impl_->tipo_);
}

unsigned long int deep::json::number::get_ulint() const
{
    return deep::core::visit(get_value<unsigned long int>(), this->impl_->tipo_);
}

bool deep::json::number::is_llint() const noexcept
{

    return deep::core::visit(is_value<long long int>(), this->impl_->tipo_);
}

long long int deep::json::number::get_llint() const
{
    return deep::core::visit(get_value<long long int>(), this->impl_->tipo_);
}

bool deep::json::number::is_ullint() const noexcept
{
    return deep::core::visit(is_value<unsigned long long int>(), this->impl_->tipo_);
}

unsigned long long int deep::json::number::get_ullint() const
{
    return deep::core::visit(get_value<unsigned long long int>(), this->impl_->tipo_);
}

deep::json::number &deep::json::number::operator=(const deep::json::number &) noexcept = default;
deep::json::number &deep::json::number::operator=(deep::json::number &&) noexcept = default;
