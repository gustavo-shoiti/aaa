#include "deep/core/datetime.hpp"
#include "deep/core/utility.hpp"

#include "deep/core/detail/datetime.hpp"
#include "deep/core/adjust_integral.hpp"

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#include <windows.h>
#else
#include <sys/time.h>
#endif

#include <regex>

deep::core::error_datetime::~error_datetime()
{
}

const deep::core::error_datetime &deep::core::error_datetime::instance() noexcept
{
    static deep::core::error_datetime p;
    return p;
}

const char * deep::core::error_datetime::get_name() const noexcept
{
    return "deep-core-error-date";
}

const char * deep::core::error_datetime::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::core::error_datetime::invalid_format_t::get_value():
        return "O formato informado está fora do esperado";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::core::error_datetime::create(deep::core::result::stack::item &i, deep::core::error_datetime::invalid_format_t, const std::string &received_value) const
{
    i.set_argument("expected-format", "YYYY-mm-ddTHH:MM:SS[.sssss](Z|(+|-)HH:MM)");
    i.set_argument("received-value", received_value);
}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::datetime::data
{
    deep::core::detail::timestamp ts_;
};

deep::core::datetime::datetime() = default;

deep::core::datetime::datetime(const deep::core::date &d, const deep::core::time &t, int offset)
{
    this->impl_->ts_.set_julian_day(d.to_julian_day());
    this->impl_->ts_.set_time_in_msecs(t.to_milliseconds());
    this->impl_->ts_.set_offset(offset);
}

deep::core::datetime::datetime(const deep::core::datetime &) = default;
deep::core::datetime::datetime(deep::core::datetime &&) noexcept (noexcept (std::is_nothrow_move_constructible<deep::core::detail::timestamp>::value)) = default;
deep::core::datetime::~datetime() = default;

void deep::core::datetime::set_date(const deep::core::date &date)
{
    this->impl_->ts_.set_julian_day(date.to_julian_day());
}

deep::core::date deep::core::datetime::get_date() const noexcept
{
    return deep::core::date::from_julian_day(this->impl_->ts_.get_julian_day());
}

void deep::core::datetime::set_time(const deep::core::time &time)
{
    this->impl_->ts_.set_time_in_msecs(time.to_milliseconds());
}

deep::core::time deep::core::datetime::get_time() const noexcept
{
    return deep::core::time::from_milliseconds(this->impl_->ts_.get_time_in_msecs());
}

void deep::core::datetime::set_offset(int offset)
{
    this->impl_->ts_.set_offset(offset);
}

int deep::core::datetime::get_offset() const noexcept
{
    return this->impl_->ts_.get_offset();
}

long long int deep::core::datetime::to_msecs_since_epoch() const
{
    return this->impl_->ts_.get_msec_since_epoch();
}

deep::core::datetime deep::core::datetime::to_offset(int secs_offset)
{
    deep::core::datetime dt = deep::core::datetime::from_msecs_since_epoch(this->impl_->ts_.get_msec_since_epoch() + (secs_offset * 1000));
    dt.set_offset(secs_offset);
    return dt;
}

deep::core::datetime deep::core::datetime::from_msecs_since_epoch(long long int msecs_since_epoch)
{
    deep::core::detail::timestamp t;
    t.set_epoch_in_msecs(msecs_since_epoch);

    deep::core::datetime dt;
    dt.impl_->ts_ = t;

    return dt;
}

deep::core::datetime deep::core::datetime::now()
{
    deep::core::detail::timestamp ts;

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
    SYSTEMTIME st;
    std::memset(&st, 0, sizeof(SYSTEMTIME));

    deep::core::detail::julian_day_number jd;
    this->impl_->ts_.set_dmy(st.wDay, st.wMonth, st.wYear);

    ts.set_julian_day(jthis->impl_->ts_.get_value_in_julian_day_number());
    ts.set_time_in_msecs(((st.wHour * 60 * 60) + (st.wMinute * 60) + st.wSecond) * 1000 + st.wMilliseconds);
#else
    timeval tv;
    gettimeofday(&tv, 0);
    ts.set_epoch_in_msecs(tv.tv_sec * 1000); /* passa o argumento em millisegundos */
#endif

    deep::core::date d = deep::core::date::from_julian_day(ts.get_julian_day());
    deep::core::time t = deep::core::time::from_milliseconds(ts.get_time_in_msecs());

    return deep::core::datetime{d, t, 0};
}

bool deep::core::datetime::operator>(const deep::core::datetime &other) const
{
    return this->to_msecs_since_epoch() > other.to_msecs_since_epoch();
}

bool deep::core::datetime::operator<(const deep::core::datetime &other) const
{
    return this->to_msecs_since_epoch() < other.to_msecs_since_epoch();
}

bool deep::core::datetime::operator>=(const deep::core::datetime &other) const
{
    return this->to_msecs_since_epoch() >= other.to_msecs_since_epoch();
}

bool deep::core::datetime::operator<=(const deep::core::datetime &other) const
{
    return this->to_msecs_since_epoch() <= other.to_msecs_since_epoch();
}

bool deep::core::datetime::operator==(const deep::core::datetime &other) const
{
    return this->to_msecs_since_epoch() == other.to_msecs_since_epoch();
}

bool deep::core::datetime::operator!=(const deep::core::datetime &other) const
{
    return this->to_msecs_since_epoch() != other.to_msecs_since_epoch();
}

deep::core::datetime &deep::core::datetime::operator=(const deep::core::datetime &) = default;
deep::core::datetime &deep::core::datetime::operator=(deep::core::datetime &&other) noexcept  (noexcept (std::is_nothrow_move_assignable<deep::core::detail::timestamp>::value)) = default;

namespace {

template <typename T>
deep::core::formatter_status get_value(deep::core::chars_formatter<T> fmt, char *ptr, std::size_t &begin, std::size_t &end, T value)
{
    deep::core::formatter_status fs;
    std::size_t size = end - begin;

    fs = deep::core::to_chars(fmt, &ptr[begin], size, value);
    if (fs != deep::core::formatter_status::success) {
        end = size + begin;
        return fs;
    }

    begin += size;
    return deep::core::formatter_status::success;
}

template <typename T>
deep::core::formatter_status get_value(char *ptr, std::size_t &begin, std::size_t &end, T value)
{
    return get_value(deep::core::chars_formatter<T>{}, ptr, begin, end, value);
}

}

deep::core::formatter_status deep::core::chars_formatter<deep::core::datetime>::make_chars(char *buffer, std::size_t &buffer_size, deep::core::datetime datetime)
{
    /* https://tools.ietf.org/html/rfc3339 */

    char str[128];
    std::size_t index = 0;
    std::size_t end = 128;

    deep::core::time time = datetime.get_time();
    time.set_milliseconds(0);

    deep::core::formatter_status fs;
    fs = get_value(str, index, end, datetime.get_date());
    if (fs != deep::core::formatter_status::success)
        return fs;

    str[index++] = 'T';
    fs = get_value(str, index, end, time);
    if (fs != deep::core::formatter_status::success)
        return fs;

    if(datetime.get_offset() == 0) {
        str[index++] = 'Z';

    } else {
        unsigned int uoff;

        if(datetime.get_offset() < 0) {
            str[index++] = '-';
            uoff = static_cast<unsigned int>(-datetime.get_offset());
        } else {
            str[index++] = '+';
            uoff = static_cast<unsigned int>(datetime.get_offset());
        }

        deep::core::chars_formatter<unsigned int> fmt;
        fmt.minimum_ = 2;
        fmt.maximum_ = 2;

        uoff /= 60;
        fs = get_value(fmt, str, index, end, uoff / 60);
        if (fs != deep::core::formatter_status::success)
            return fs;

        str[index++] = ':';
        fs = get_value(fmt, str, index, end, uoff % 60);
        if (fs != deep::core::formatter_status::success)
            return fs;
    }

    if (index > buffer_size) {
        buffer_size = index;
        return deep::core::formatter_status::insufficient_buffer;
    }

    std::memcpy(buffer, str, index);
    buffer_size = index;
    return deep::core::formatter_status::success;
}

deep::core::formatter_status deep::core::value_formatter<deep::core::datetime>::make_value(const char *str, std::size_t size, deep::core::datetime &datetime)
{
    static const deep::core::datetime invalid_dt{{0,0,0},{0,0,0},0};

    std::regex dt_regex{"^ *(\\d{4}-\\d{2}-\\d{2})T(\\d{2}:\\d{2}:\\d{2}(?:\\.\\d+)?)(Z|(?:\\+|-)\\d{2}:\\d{2}) *$"};
    std::cmatch dt_match;

    if(!std::regex_match(str, str + size, dt_match, dt_regex)) {
        datetime = invalid_dt;
        return deep::core::formatter_status::unsupported_argument;
    }

    deep::core::formatter_status fs;
    deep::core::date d;
    fs = deep::core::from_chars(dt_match[1].str().data(), dt_match[1].str().size(), d);
    if (fs != deep::core::formatter_status::success)
        return fs;

    deep::core::time t;
    fs = deep::core::from_chars(dt_match[2].str().data(), dt_match[2].str().size(), t);
    if (fs != deep::core::formatter_status::success)
        return fs;

    const std::string off_str = dt_match[3];

    int off_int = 0;

    if(off_str != "Z") {
        /* +00:00 */
        off_int += (off_str[1] - '0') * 10;
        off_int += off_str[2] - '0';
        off_int *= 60;
        off_int += (off_str[4] - '0') * 10;
        off_int += off_str[5] - '0';
        off_int *= 60;

        if(off_str[0] == '-')
            off_int *= -1;
    }

    datetime = deep::core::datetime{d, t, off_int};
    return deep::core::formatter_status::success;
}
