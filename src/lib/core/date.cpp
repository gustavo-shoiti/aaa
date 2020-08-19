#include "deep/core/date.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/detail/datetime.hpp"

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::date::pimpl_allocator_type
    : deep::core::detail::datetime_pimpl_allocator_impl<pimpl_allocator_type, deep::core::date, deep::core::detail::julian_day_number>
{
    static auto &get_storage_impl(deep::core::date *d) noexcept {
        return d->impl_;
    }

    static const auto &get_storage_impl(const deep::core::date *d) noexcept {
        return d->impl_;
    }
};

deep::core::date::date() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::core::date *>())))
{
    deep::core::pimpl::construct_on(this);
}

deep::core::date::date(unsigned int d, unsigned int m, int y)
    : date()
{
    deep::core::pimpl::get(this).set_dmy(d, m, y);
}

deep::core::date::date(const deep::core::date &other)
    : date()
{
    deep::core::pimpl::get(this) = deep::core::pimpl::get(&other);
}

#if !defined(DEEP_PROCESSOR_IA32)
deep::core::date::date(deep::core::date &&other) noexcept
    : date()
{
    this->swap(other);
}
#endif

deep::core::date::~date()
{
    deep::core::pimpl::destruct_on(this);
}

void deep::core::date::swap(deep::core::date &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::core::date::set_day(unsigned int day)
{
    deep::core::pimpl::get(this).set_day(day);
}

unsigned int deep::core::date::get_day() const noexcept
{
    return deep::core::pimpl::get(this).get_day();
}

void deep::core::date::set_month(unsigned int month)
{
    deep::core::pimpl::get(this).set_month(month);
}

unsigned int deep::core::date::get_month() const noexcept
{
    return deep::core::pimpl::get(this).get_month();
}

void deep::core::date::set_year(int year)
{
    deep::core::pimpl::get(this).set_year(year);
}

int deep::core::date::get_year() const noexcept
{
    return deep::core::pimpl::get(this).get_year();
}

long long int deep::core::date::to_julian_day() const noexcept
{
    return deep::core::pimpl::get(this).get_value_in_julian_day_number();
}

deep::core::date deep::core::date::from_julian_day(long long int julian_day)
{
    deep::core::date d;

    deep::core::pimpl::get(&d).set_value_in_julian_day_number(julian_day);

    return d;
}

bool deep::core::date::operator<(const deep::core::date &other) const
{
    return this->to_julian_day() < other.to_julian_day();
}

bool deep::core::date::operator>(const deep::core::date &other) const
{
    return this->to_julian_day() > other.to_julian_day();
}

bool deep::core::date::operator<=(const deep::core::date &other) const
{
    return this->to_julian_day() <= other.to_julian_day();
}

bool deep::core::date::operator>=(const deep::core::date &other) const
{
    return this->to_julian_day() >= other.to_julian_day();
}

bool deep::core::date::operator==(const deep::core::date &other) const
{
    return this->to_julian_day() == other.to_julian_day();
}

bool deep::core::date::operator!=(const deep::core::date &other) const
{
    return this->to_julian_day() != other.to_julian_day();
}

deep::core::date &deep::core::date::operator=(const deep::core::date &other)
{
    deep::core::date(other).swap(*this);
    return *this;
}

#if !defined(DEEP_PROCESSOR_IA32)
deep::core::date &deep::core::date::operator=(deep::core::date &&other) noexcept
{
    deep::core::date(std::move(other)).swap(*this);
    return *this;
}
#endif

namespace {

template <typename T>
deep::core::converter_status get_value(deep::core::chars_converter<T> converter, char *ptr, std::size_t &begin, std::size_t &end, T value)
{
    deep::core::converter_status cs;
    std::size_t size = end - begin;

    cs = deep::core::to_chars(converter, &ptr[begin], size, value);
    if (cs != deep::core::converter_status::success) {
        end = size + begin;
        return cs;
    }

    begin += size;
    return deep::core::converter_status::success;
}

}

deep::core::converter_status deep::core::chars_converter<deep::core::date>::make_chars(char *buffer, std::size_t &buffer_size, deep::core::date date)
{
    if (buffer_size < 11) {
        buffer_size = 11;
        return deep::core::converter_status::insufficient_buffer;
    }

    char str[11];
    std::size_t index = 0;
    std::size_t end = 11;

    deep::core::converter_status cs;

    deep::core::chars_converter<int> converter;
    converter.minimum_ = 4;
    converter.maximum_ = 5;

    cs = get_value(converter, str, index, end, date.get_year());
    if (cs != deep::core::converter_status::success)
        return cs;

    deep::core::chars_converter<unsigned int> uconverter;
    uconverter.minimum_ = 2;
    uconverter.maximum_ = 2;

    str[index++] = '-';

    cs = get_value(uconverter, str, index, end, date.get_month());
    if (cs != deep::core::converter_status::success)
        return cs;

    str[index++] = '-';

    cs = get_value(uconverter, str, index, end, date.get_day());
    if (cs != deep::core::converter_status::success)
        return cs;

    std::memcpy(buffer, str, index);
    buffer_size = index;

    return deep::core::converter_status::success;
}

deep::core::converter_status deep::core::value_converter<deep::core::date>::make_value(deep::core::date &date, const char *str, std::size_t size)
{
    static const deep::core::date invalid_date{0, 0, 0};

    if(size != 10 || str[4] != '-' || str[7] != '-') {
        date = invalid_date;
        return deep::core::converter_status::unsupported_argument;
    }

    int y;
    deep::core::converter_status cs;
    cs = deep::core::from_chars(y, str, 4);
    if (cs != deep::core::converter_status::success) {
        date = invalid_date;
        return cs;
    }

    unsigned int m;
    cs = deep::core::from_chars(m, &str[5], 2);
    if (cs != deep::core::converter_status::success) {
        date = invalid_date;
        return cs;
    }

    unsigned int d;
    cs = deep::core::from_chars(d, &str[8], 2);
    if (cs != deep::core::converter_status::success) {
        date = invalid_date;
        return cs;
    }

    date = deep::core::date{d, m, y};
    return deep::core::converter_status::success;
}
