#include "deep/core/decimal.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/math.hpp"
#include "deep/core/propagate_const.hpp"

#include <cmath>
#include <locale>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace {

class lc_separator : public std::numpunct<char>
{
public:
    explicit lc_separator(char separator) : separator_(separator)
    {}

protected:
    char do_decimal_point() const override
    {
        return this->separator_;
    }

private:
    char separator_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN decimal_data
{
    decimal_data() = default;
    decimal_data(signed long long number, signed short factor)
    {
        number_ = number;
        factor_ = factor;
    }

    decimal_data(const decimal_data &) = default;
    decimal_data(decimal_data &&) noexcept = default;
    ~decimal_data() = default;
    decimal_data &operator=(const decimal_data &) = default;
    decimal_data &operator=(decimal_data &&) noexcept = default;

    signed short int factor_;
    signed long long int number_;
};

}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::decimal::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<decimal_data *>;

    static auto &get_storage(deep::core::decimal *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::core::decimal *i) noexcept {
        return i->impl_;
    }
};

deep::core::decimal::decimal()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::core::decimal::decimal(signed long long int number, signed short int factor)
    : decimal()
{
    auto &p = deep::core::pimpl::get(this);
    p = new decimal_data(number, factor);
} 

deep::core::decimal::decimal(const deep::core::decimal &other)
    : decimal()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new decimal_data(*p_other.get());
    }
}

deep::core::decimal::decimal(deep::core::decimal &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::core::decimal::~decimal()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

signed short deep::core::decimal::get_factor() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->factor_;
}

signed long long deep::core::decimal::get_number() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->number_;
}

std::string deep::core::decimal::to_string(unsigned int len_fractional, char separator) const
{
    long double numero = this->get_number() * std::pow(10.0L, this->get_factor());

    std::stringstream str;
    str.imbue(std::locale(str.getloc(), new ::lc_separator(separator)));

    str << std::fixed;
    str << std::setprecision(deep::core::adjust_integral<int>(len_fractional)) << numero;

    return str.str();
}

deep::core::decimal deep::core::decimal::operator+(const deep::core::decimal &b)
{
    long long int a_number = this->get_number();
    long long int b_number = b.get_number();
    const short int result_factor = std::min(this->get_factor(), b.get_factor());

    if(this->get_factor() > result_factor)
        a_number *= static_cast<long long int>(std::pow(10.0L, this->get_factor() - result_factor));

    if(b.get_factor() > result_factor)
        b_number *= static_cast<long long int>(std::pow(10.0L, b.get_factor() - result_factor));

    return deep::core::decimal(a_number + b_number, result_factor);
}

deep::core::decimal deep::core::decimal::operator-(const deep::core::decimal &b)
{
    long long int a_number = this->get_number();
    long long int b_number = b.get_number();
    const short int result_factor = std::min(this->get_factor(), b.get_factor());

    if(this->get_factor() > result_factor)
        a_number *= static_cast<long long int>(std::pow(10.0L, this->get_factor() - result_factor));

    if(b.get_factor() > result_factor)
        b_number *= static_cast<long long int>(std::pow(10.0L, b.get_factor() - result_factor));

    return deep::core::decimal(a_number - b_number, result_factor);
}

deep::core::decimal &deep::core::decimal::operator=(const deep::core::decimal &other)
{
    deep::core::decimal(other).swap(*this);
    return *this;
}

deep::core::decimal &deep::core::decimal::operator=(deep::core::decimal &&other) noexcept
{
    deep::core::decimal(std::move(other)).swap(*this);
    return *this;
}

void deep::core::decimal::swap(deep::core::decimal &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
    