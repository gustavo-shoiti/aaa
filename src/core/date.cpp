#include "deep/core/date.hpp"
#include "deep/core/detail/datetime.hpp"

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::date::data
{
    deep::core::detail::julian_day_number jd_;
};

deep::core::date::date() = default;

deep::core::date::date(unsigned int d, unsigned int m, int y)
{
    this->impl_->jd_.set_dmy(d, m, y);
}

deep::core::date::date(const deep::core::date &) = default;

deep::core::date::date(deep::core::date &&) noexcept = default;
deep::core::date::~date() = default;

void deep::core::date::set_day(unsigned int day)
{
    this->impl_->jd_.set_day(day);
}

unsigned int deep::core::date::get_day() const noexcept
{
    return this->impl_->jd_.get_day();
}

void deep::core::date::set_month(unsigned int month)
{
    this->impl_->jd_.set_month(month);
}

unsigned int deep::core::date::get_month() const noexcept
{
    return this->impl_->jd_.get_month();
}

void deep::core::date::set_year(int year)
{
    this->impl_->jd_.set_year(year);
}

int deep::core::date::get_year() const noexcept
{
    return this->impl_->jd_.get_year();
}

long long int deep::core::date::to_julian_day() const noexcept
{
    return this->impl_->jd_.get_value_in_julian_day_number();
}

deep::core::date deep::core::date::from_julian_day(long long int julian_day)
{
    deep::core::date d;
    d.impl_->jd_.set_value_in_julian_day_number(julian_day);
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

deep::core::date &deep::core::date::operator=(const deep::core::date &) = default;
deep::core::date &deep::core::date::operator=(deep::core::date &&) noexcept = default;

namespace {

template <typename T>
deep::core::formatter_status get_value(deep::core::chars_formatter<T> formatter, char *ptr, std::size_t &begin, std::size_t &end, T value)
{
    deep::core::formatter_status fs;
    std::size_t size = end - begin;

    fs = deep::core::to_chars(formatter, &ptr[begin], size, value);
    if (fs != deep::core::formatter_status::success) {
        end = size + begin;
        return fs;
    }

    begin += size;
    return deep::core::formatter_status::success;
}

}

deep::core::formatter_status deep::core::chars_formatter<deep::core::date>::make_chars(char *buffer, std::size_t &buffer_size, deep::core::date date)
{
    if (buffer_size < 11) {
        buffer_size = 11;
        return deep::core::formatter_status::insufficient_buffer;
    }

    char str[11];
    std::size_t index = 0;
    std::size_t end = 11;

    deep::core::formatter_status fs;

    deep::core::chars_formatter<int> formatter;
    formatter.minimum_ = 4;
    formatter.maximum_ = 5;

    fs = get_value(formatter, str, index, end, date.get_year());
    if (fs != deep::core::formatter_status::success)
        return fs;

    deep::core::chars_formatter<unsigned int> uformatter;
    uformatter.minimum_ = 2;
    uformatter.maximum_ = 2;

    str[index++] = '-';

    fs = get_value(uformatter, str, index, end, date.get_month());
    if (fs != deep::core::formatter_status::success)
        return fs;

    str[index++] = '-';

    fs = get_value(uformatter, str, index, end, date.get_day());
    if (fs != deep::core::formatter_status::success)
        return fs;

    std::memcpy(buffer, str, index);
    buffer_size = index;

    return deep::core::formatter_status::success;
}

deep::core::formatter_status deep::core::value_formatter<deep::core::date>::make_value(const char *str, std::size_t size, deep::core::date &date)
{
    static const deep::core::date invalid_date{0, 0, 0};

    if(size != 10 || str[4] != '-' || str[7] != '-') {
        date = invalid_date;
        return deep::core::formatter_status::unsupported_argument;
    }

    int y;
    deep::core::formatter_status fs;
    fs = deep::core::from_chars<int>(str, 4, y);
    if (fs != deep::core::formatter_status::success) {
        date = invalid_date;
        return fs;
    }

    unsigned int m;
    fs = deep::core::from_chars<unsigned int>(&str[5], 2, m);
    if (fs != deep::core::formatter_status::success) {
        date = invalid_date;
        return fs;
    }

    unsigned int d;
    fs = deep::core::from_chars<unsigned int>(&str[8], 2, d);
    if (fs != deep::core::formatter_status::success) {
        date = invalid_date;
        return fs;
    }

    date = deep::core::date{d, m, y};
    return deep::core::formatter_status::success;
}
