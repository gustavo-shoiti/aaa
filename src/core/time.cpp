#include "deep/core/time.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/detail/datetime.hpp"

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::time::data
{
    deep::core::detail::time_in_msecs tm_;
};

deep::core::time::time() = default;
deep::core::time::time(const deep::core::time &) = default;
deep::core::time::time(deep::core::time &&) noexcept = default;

deep::core::time::time(int hour, unsigned int minute, unsigned int second, unsigned int milliseconds)
{
    this->impl_->tm_.set_hms(hour, minute, second, milliseconds);
}

deep::core::time::~time() = default;

void deep::core::time::set_hour(int hour)
{
    this->impl_->tm_.set_hour(hour);
}

int deep::core::time::get_hour() const noexcept
{
    return this->impl_->tm_.get_hour();
}

void deep::core::time::set_minute(unsigned int minute)
{
    this->impl_->tm_.set_minute(minute);
}

unsigned int deep::core::time::get_minute() const noexcept
{
    return this->impl_->tm_.get_minute();
}

void deep::core::time::set_second(unsigned int second)
{
    this->impl_->tm_.set_second(second);
}

unsigned int deep::core::time::get_second() const noexcept
{
    return this->impl_->tm_.get_second();
}

void deep::core::time::set_milliseconds(unsigned int milliseconds)
{
    this->impl_->tm_.set_milliseconds(milliseconds);
}

unsigned int deep::core::time::get_milliseconds() const noexcept
{
    return this->impl_->tm_.get_milliseconds();
}

std::int32_t deep::core::time::to_milliseconds() const
{
    return this->impl_->tm_.get_value_in_milliseconds();
}

deep::core::time deep::core::time::from_milliseconds(std::int32_t milliseconds)
{
    deep::core::time t;
    t.impl_->tm_.set_value_in_milliseconds(milliseconds);
    return t;
}

bool deep::core::time::operator<(const deep::core::time &other) const
{
    return this->to_milliseconds() < other.to_milliseconds();
}

bool deep::core::time::operator>(const deep::core::time &other) const
{
    return this->to_milliseconds() > other.to_milliseconds();
}

bool deep::core::time::operator<=(const deep::core::time &other) const
{
    return this->to_milliseconds() <= other.to_milliseconds();
}

bool deep::core::time::operator>=(const deep::core::time &other) const
{
    return this->to_milliseconds() >= other.to_milliseconds();
}

bool deep::core::time::operator==(const deep::core::time &other) const
{
    return this->to_milliseconds() == other.to_milliseconds();
}

bool deep::core::time::operator!=(const deep::core::time &other) const
{
    return this->to_milliseconds() != other.to_milliseconds();
}

deep::core::time &deep::core::time::operator=(const deep::core::time &) = default;
deep::core::time &deep::core::time::operator=(deep::core::time &&) noexcept = default;

namespace  {

template <typename T>
deep::core::converter_status get_value(deep::core::chars_converter<T> form, char *str, std::size_t &begin, std::size_t &end, T value)
{
    if (begin == 8 || begin == 9) {
        str[begin++] = '.';

    } else if (begin != 0) {
        str[begin++] = ':';
    }

    std::size_t size = end - begin;
    deep::core::converter_status cs;

    cs = deep::core::to_chars(form, &str[begin], size, value);
    if (cs != deep::core::converter_status::success) {
        end = size + begin;
        return cs;
    }

    begin += size;
    return deep::core::converter_status::success;
}

}

deep::core::converter_status deep::core::chars_converter<deep::core::time>::make_chars(char *buffer, std::size_t &buffer_size, deep::core::time time)
{
    /* -00:00:00.000 */
    if (buffer_size < 13) {
        buffer_size = 13;
        return deep::core::converter_status::insufficient_buffer;
    }

    char str[13];
    std::size_t index = 0;
    std::size_t end = 13;

    deep::core::chars_converter<int> formatter;
    formatter.minimum_ = 2;
    formatter.maximum_ = 3;

    deep::core::chars_converter<unsigned int> uformatter;
    uformatter.minimum_ = 2;
    uformatter.maximum_ = 2;

    deep::core::converter_status cs;

    cs = get_value(formatter, str, index, end, time.get_hour());
    if (cs != deep::core::converter_status::success)
        return cs;

    cs = get_value(uformatter, str, index, end, time.get_minute());
    if (cs != deep::core::converter_status::success)
        return cs;

    cs = get_value(uformatter, str, index, end, time.get_second());
    if (cs != deep::core::converter_status::success)
        return cs;

    if (time.get_milliseconds() > 0) {
        uformatter.minimum_ = 3;
        uformatter.maximum_ = 3;

        cs = get_value(uformatter, str, index, end, time.get_milliseconds());
        if (cs != deep::core::converter_status::success)
            return cs;
    }

    std::memcpy(buffer, str, index);
    buffer_size = index;

    return deep::core::converter_status::success;
}

deep::core::converter_status deep::core::value_converter<deep::core::time>::make_value(deep::core::time &time, const char *str, std::size_t size)
{
    /* 00:00:00.00000000 */
    static const deep::core::time invalid_time{0, 0, 0};

    if(size < 8 || size == 9 || str[2] != ':' || str[5] != ':' || (size > 8 && str[8] != '.')) {
        time = invalid_time;
        return deep::core::converter_status::unsupported_argument;
    }

    int h;
    deep::core::converter_status cs;
    cs = deep::core::from_chars(h, str, 2);
    if (cs != deep::core::converter_status::success) {
        time = invalid_time;
        return cs;
    }

    unsigned m;
    cs = deep::core::from_chars(m, &str[3], 2);
    if (cs != deep::core::converter_status::success) {
        time = invalid_time;
        return cs;
    }

    unsigned int s;
    cs = deep::core::from_chars(s, &str[6], 2);
    if (cs != deep::core::converter_status::success) {
        time = invalid_time;
        return cs;
    }

    unsigned int ms = 0;
    if(size > 8) {
        cs = deep::core::from_chars(ms, &str[9], size - 9);
        if (cs != deep::core::converter_status::success) {
            time = invalid_time;
            return cs;
        }
    }

    time = deep::core::time{h, m, s, ms};
    return deep::core::converter_status::success;
}
