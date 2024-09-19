#include "deep/core/datetime.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/detail/datetime.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/utility.hpp"

#include <regex>

#if defined(DEEP_OS_WINDOWS)
#include <mutex>
#include <windows.h>
#else
#include <time.h>
#endif

#if defined(DEEP_OS_WINDOWS)
namespace {

std::int32_t get_offset_from_st(const SYSTEMTIME &st_utc, const SYSTEMTIME &st_local)
{
    FILETIME filetime, filetime_local;
    SystemTimeToFileTime(&st_utc, &filetime);
    SystemTimeToFileTime(&st_local, &filetime_local);

    ULARGE_INTEGER utc, local;
    utc.HighPart = filetime.dwHighDateTime;
    utc.LowPart = filetime.dwLowDateTime;

    local.HighPart = filetime_local.dwHighDateTime;
    local.LowPart = filetime_local.dwLowDateTime;

    long long offset = local.QuadPart - utc.QuadPart;
    offset /= 10000000LL;

    return offset;
}

}
#endif

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::datetime::pimpl_allocator_type
    : deep::core::detail::datetime_pimpl_allocator_impl<pimpl_allocator_type, deep::core::datetime, deep::core::detail::timestamp>
{
    static auto &get_storage_impl(deep::core::datetime *d) noexcept {
        return d->impl_;
    }

    static const auto &get_storage_impl(const deep::core::datetime *d) noexcept {
        return d->impl_;
    }
};

deep::core::datetime::datetime() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::core::datetime *>())))
{
    deep::core::pimpl::construct_on(this);
}

deep::core::datetime::datetime(const deep::core::date &d, const deep::core::time &t, int offset)
    : datetime()
{
    auto &ts = deep::core::pimpl::get(this);

    ts.set_julian_day(d.to_julian_day());
    ts.set_time_in_msecs(t.to_milliseconds());
    ts.set_offset(offset);
}

deep::core::datetime::datetime(deep::core::datetime &&other) noexcept
    : datetime()
{
    this->swap(other);
}

deep::core::datetime::datetime(const deep::core::datetime &other)
    : datetime()
{
    deep::core::pimpl::get(this) = deep::core::pimpl::get(&other);
}

deep::core::datetime::~datetime()
{
    deep::core::pimpl::destruct_on(this);
}

void deep::core::datetime::swap(deep::core::datetime &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::core::datetime::set_date(const deep::core::date &date)
{
    deep::core::pimpl::get(this).set_julian_day(date.to_julian_day());
}

deep::core::date deep::core::datetime::get_date() const noexcept
{
    return deep::core::date::from_julian_day(deep::core::pimpl::get(this).get_julian_day());
}

void deep::core::datetime::set_time(const deep::core::time &time)
{
    deep::core::pimpl::get(this).set_time_in_msecs(time.to_milliseconds());
}

deep::core::time deep::core::datetime::get_time() const noexcept
{
    return deep::core::time::from_milliseconds(deep::core::pimpl::get(this).get_time_in_msecs());
}

void deep::core::datetime::set_offset(int offset)
{
    deep::core::pimpl::get(this).set_offset(offset);
}

int deep::core::datetime::get_offset() const noexcept
{
    return deep::core::pimpl::get(this).get_offset();
}

long long int deep::core::datetime::to_msecs_since_epoch() const
{
    return deep::core::pimpl::get(this).get_msec_since_epoch();
}

deep::core::datetime deep::core::datetime::to_offset(int secs_offset)
{
    deep::core::datetime dt;
    deep::core::pimpl::get(&dt).set_timestamp_in_msecs(deep::core::pimpl::get(this).get_msec_since_epoch() + (secs_offset * 1000));
    dt.set_offset(secs_offset);

    return dt;
}

deep::core::datetime deep::core::datetime::from_msecs_since_epoch(long long int msecs_since_epoch)
{
    deep::core::datetime dt;
    deep::core::pimpl::get(&dt).set_timestamp_in_msecs(msecs_since_epoch);

    return dt;
}

deep::core::datetime deep::core::datetime::now()
{
    deep::core::detail::timestamp ts;

#if defined(DEEP_OS_WINDOWS)
    SYSTEMTIME st;
    std::memset(&st, 0, sizeof(SYSTEMTIME));
    GetSystemTime(&st);

    SYSTEMTIME st_local;

    if (!SystemTimeToTzSpecificLocalTimeEx(nullptr, &st, &st_local))
        st_local = st;

    deep::core::detail::julian_day_number jd;
    jd.set_dmy(st_local.wDay, st_local.wMonth, st_local.wYear);

    ts.set_julian_day(jd.get_value_in_julian_day_number());
    ts.set_time_in_msecs(((st_local.wHour * 60 * 60) + (st_local.wMinute * 60) + st_local.wSecond) * 1000 + st_local.wMilliseconds);
    ts.set_offset(get_offset_from_st(st, st_local));
#else
    struct timespec now;
    clock_gettime(CLOCK_REALTIME, &now);

    struct tm local_now;
    localtime_r(&now.tv_sec, &local_now);

    auto local_now_in_sec = timegm(&local_now);
    auto local_now_in_msec = (local_now_in_sec * 1000L) + (now.tv_nsec / 1000000L);

    ts.set_timestamp_in_msecs(local_now_in_msec);
    ts.set_offset(deep::core::adjust_integral<std::int32_t>(local_now_in_sec - now.tv_sec));
#endif

    deep::core::date d = deep::core::date::from_julian_day(ts.get_julian_day());
    deep::core::time t = deep::core::time::from_milliseconds(ts.get_time_in_msecs());

    return deep::core::datetime{d, t, ts.get_offset()};
}

deep::core::datetime deep::core::datetime::now(int offset)
{
    auto dt = deep::core::datetime::utc_now();
    deep::core::pimpl::get(&dt).set_timestamp_in_msecs(deep::core::pimpl::get(&dt).get_msec_since_epoch() + (offset * 1000));
    dt.set_offset(offset);

    return dt;
}

deep::core::datetime deep::core::datetime::utc_now()
{
    deep::core::detail::timestamp ts;

#if defined(DEEP_OS_WINDOWS)
    SYSTEMTIME st;
    std::memset(&st, 0, sizeof(SYSTEMTIME));
    GetSystemTime(&st);

    deep::core::detail::julian_day_number jd;

    jd.set_dmy(st.wDay, st.wMonth, st.wYear);

    ts.set_julian_day(jd.get_value_in_julian_day_number());
    ts.set_time_in_msecs(((st.wHour * 60 * 60) + (st.wMinute * 60) + st.wSecond) * 1000 + st.wMilliseconds);
#else
    struct timespec now;
    clock_gettime(CLOCK_REALTIME, &now);
    ts.set_timestamp_in_msecs((now.tv_sec * 1000L) + (now.tv_nsec / 1000000L));
#endif

    deep::core::date d = deep::core::date::from_julian_day(ts.get_julian_day());
    deep::core::time t = deep::core::time::from_milliseconds(ts.get_time_in_msecs());

    return deep::core::datetime{d, t, 0};
}

deep::core::datetime &deep::core::datetime::operator=(deep::core::datetime &&other) noexcept
{
    deep::core::datetime(std::move(other)).swap(*this);
    return *this;
}

deep::core::datetime &deep::core::datetime::operator=(const deep::core::datetime &other)
{
    deep::core::datetime(other).swap(*this);
    return *this;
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

deep::core::error_datetime::~error_datetime()
{
}

const deep::core::error_datetime &deep::core::error_datetime::instance() noexcept
{
    static deep::core::error_datetime p;
    return p;
}

const char *deep::core::error_datetime::get_name() const noexcept
{
    return "deep-core-error-date";
}

const char *deep::core::error_datetime::get_message(int value) const noexcept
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

namespace {

std::string read_escaped_format_string(deep::core::string_view format, int *idx)
{
    int &i = *idx;
    // Q_ASSERT(format.at(i) == QLatin1Char('\''));
    ++i;
    if (static_cast<long unsigned int>(i) == format.size())
        return {};
    if (format[i] == '\'') { // "''" outside of a quoted string
        ++i;
        return "'";
    }

    std::string result;
    while (static_cast<long unsigned int>(i) < format.size()) {
        if (format[i] == '\'') {
            if (format[i + 1] == '\'') {
                // "''" inside a quoted string
                result.append(1, '\'');
                i += 2;
            } else {
                break;
            }
        } else {
            result.append(1, format[i++]);
        }
    }

    if (static_cast<long unsigned int>(i) < format.size())
        ++i;

    return result;
}

int repeat_count(deep::core::string_view s)
{
    if (s.empty())
        return 0;

    const auto c = s.front();
    std::size_t j = 1;
    while (j < s.size() && s[j] == c)
        ++j;

    return int(j);
}

bool time_format_contains_ap(deep::core::string_view format)
{
    int i = 0;
    while (static_cast<long unsigned int>(i) < format.size()) {
        if (format[i] == '\'') {
            read_escaped_format_string(format, &i);
            continue;
        }
        if (format[i] == 'a' || format[i] == 'A')
            return true;
        ++i;
    }
    return false;
}

template <typename T>
typename std::enable_if<std::is_integral<T>::value, deep::core::converter_status>::type
convert_integer(char *str, std::size_t &size, T value, unsigned int minimum = 0, unsigned int maximum = 0)
{
    auto converter = deep::core::chars_converter<T>();
    converter.minimum_ = minimum;
    converter.maximum_ = maximum;
    return deep::core::to_chars<int>(converter, str, size, value);
}

template <typename T>
deep::core::converter_status get_value(deep::core::chars_converter<T> fmt, char *ptr, std::size_t &begin, std::size_t &end, T value)
{
    deep::core::converter_status cs;
    std::size_t size = end - begin;

    cs = deep::core::to_chars(fmt, &ptr[begin], size, value);
    if (cs != deep::core::converter_status::success) {
        end = size + begin;
        return cs;
    }

    begin += size;
    return deep::core::converter_status::success;
}

template <typename T>
deep::core::converter_status get_value(char *ptr, std::size_t &begin, std::size_t &end, T value)
{
    return get_value(deep::core::chars_converter<T>{}, ptr, begin, end, value);
}

deep::core::converter_status default_make_chars(char *buffer, std::size_t &buffer_size, const deep::core::datetime &datetime)
{
    /* https://tools.ietf.org/html/rfc3339 */

    char str[128];
    std::size_t index = 0;
    std::size_t end = 128;

    deep::core::time time = datetime.get_time();
    time.set_milliseconds(0);

    deep::core::converter_status cs;
    cs = get_value(str, index, end, datetime.get_date());
    if (cs != deep::core::converter_status::success)
        return cs;

    str[index++] = 'T';
    cs = get_value(str, index, end, time);
    if (cs != deep::core::converter_status::success)
        return cs;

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

        deep::core::chars_converter<unsigned int> fmt;
        fmt.minimum_ = 2;
        fmt.maximum_ = 2;

        uoff /= 60;
        cs = get_value(fmt, str, index, end, uoff / 60);
        if (cs != deep::core::converter_status::success)
            return cs;

        str[index++] = ':';
        cs = get_value(fmt, str, index, end, uoff % 60);
        if (cs != deep::core::converter_status::success)
            return cs;
    }

    if (index > buffer_size) {
        buffer_size = index;
        return deep::core::converter_status::insufficient_buffer;
    }

    std::memcpy(buffer, str, index);
    buffer_size = index;
    return deep::core::converter_status::success;
}

// Baseado na implementação do Qt disponível em https://codebrowser.dev/qt5/qtbase/src/corelib/text/qlocale.cpp.html#_ZNK16QCalendarBackend16dateTimeToStringE11QStringViewRK9QDateTimeRK5QDateRK5QTimeRK7QLocale
deep::core::converter_status format_make_chars(char *buffer,
                                               std::size_t &buffer_size,
                                               const deep::core::datetime &datetime,
                                               deep::core::string_view format)
{
    std::string result;
    int i = 0;

    while (static_cast<long unsigned int>(i) < format.size()) {
        if (format[i] == '\'') {
            result.append(read_escaped_format_string(format, &i));
            continue;
        }

        const auto c = format[i];
        int repeat = repeat_count(format.substr(i));
        bool used = false;

        char str[32] = {};
        std::size_t size = 32;

        switch(c) {
        case 'y': {
            used = true;
            if (repeat >= 4)
                repeat = 4;
            else if (repeat >= 2)
                repeat = 2;

            auto year = datetime.get_date().get_year();
            deep::core::converter_status cs;

            switch (repeat) {
            case 4:
                cs = convert_integer(str, size, year, year < 0 ? 5 : 4);
                if (cs != deep::core::converter_status::success)
                    return cs;

                result.append(str);
                break;
            case 2:
                cs = convert_integer(str, size, year % 100, 2);
                if (cs != deep::core::converter_status::success)
                    return cs;

                result.append(str);
                break;
            default:
                repeat = 1;
                result.append(1, c);
                break;
            }
            break;
        }
        case 'M': {
            used = true;
            repeat = std::min(repeat, 2);
            auto month = datetime.get_date().get_month();
            deep::core::converter_status cs;

            switch (repeat) {
            case 1:
                cs = convert_integer(str, size, month);
                if (cs != deep::core::converter_status::success)
                    return cs;

                result.append(str);
                break;
            case 2:
                cs = convert_integer(str, size, month, 2);
                if (cs != deep::core::converter_status::success)
                    return cs;

                result.append(str);
                break;
            // TODO: Implementar casos 3 e 4 p/ nomes dos meses por extenso. 3 -> abreviado, 4 -> completo
            }
            break;
        }
        case 'd': {
            used = true;
            repeat = std::min(repeat, 4);
            auto day = datetime.get_date().get_day();
            deep::core::converter_status cs;

            switch (repeat) {
            case 1:
                cs = convert_integer(str, size, day);
                if (cs != deep::core::converter_status::success)
                    return cs;

                result.append(str);
                break;
            case 2:
                cs = convert_integer(str, size, day, 2);
                if (cs != deep::core::converter_status::success)
                    return cs;

                result.append(str);
                break;
            // TODO: Implementar casos 3 e 4 p/ nomes dos dias da semana. 3 -> abreviado, 4 -> completo
            }
            break;
        }
        default: {
            break;
        }
        }

        if (!used) {
            switch (c) {
            case 'h': {
                used = true;
                repeat = std::min(repeat, 2);
                auto hour = datetime.get_time().get_hour();
                if (time_format_contains_ap(format)) {
                    if (hour > 12)
                        hour -= 12;
                    else if (hour == 0)
                        hour = 12;
                }

                deep::core::converter_status cs;

                switch (repeat) {
                case 1:
                    cs = convert_integer(str, size, hour);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                case 2:
                    cs = convert_integer(str, size, hour, 2);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                }
                break;
            }
            case 'H': {
                used = true;
                repeat = std::min(repeat, 2);
                auto hour = datetime.get_time().get_hour();
                deep::core::converter_status cs;

                switch (repeat) {
                case 1:
                    cs = convert_integer(str, size, hour);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                case 2:
                    cs = convert_integer(str, size, hour, 2);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                }
                break;
            }
            case 'm': {
                used = true;
                repeat = std::min(repeat, 2);
                auto minute = datetime.get_time().get_minute();
                deep::core::converter_status cs;

                switch (repeat) {
                case 1:
                    cs = convert_integer(str, size, minute);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                case 2:
                    cs = convert_integer(str, size, minute, 2);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                }
                break;
            }
            case 's': {
                used = true;
                repeat = std::min(repeat, 2);
                auto second = datetime.get_time().get_second();
                deep::core::converter_status cs;

                switch (repeat) {
                case 1:
                    cs = convert_integer(str, size, second);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                case 2:
                    cs = convert_integer(str, size, second, 2);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                    break;
                }
                break;
            }
            case 'a': {
                used = true;
                repeat = format[i + 1] == 'p' ? 2 : 1;

                result.append(datetime.get_time().get_hour() < 12 ? "am" : "pm");
                break;
            }
            case 'A': {
                used = true;
                repeat = format[i + 1] == 'P' ? 2 : 1;

                result.append(datetime.get_time().get_hour() < 12 ? "AM" : "PM");
                break;
            }
            case 'z': {
                used = true;
                repeat = (repeat >= 3) ? 3 : 1;
                // note: the millisecond component is treated like the decimal part of the seconds
                // so ms == 2 is always printed as "002", but ms == 200 can be either "2" or "200"
                auto cs = convert_integer(str, size, datetime.get_time().get_milliseconds(), 3);
                if (cs != deep::core::converter_status::success)
                    return cs;

                result.append(str);

                if (repeat == 1) {
                    if (result.back() == '0')
                        result.pop_back();
                    if (result.back() == '0')
                        result.pop_back();
                }
                break;
            }
            case 't': {
                used = true;
                repeat = 1;
                auto offset = datetime.get_offset();
                if(offset != 0) {
                    unsigned int uoffset;

                    if (datetime.get_offset() < 0) {
                        str[0] = '-';
                        uoffset = static_cast<unsigned int>(-offset);
                    } else {
                        str[0] = '+';
                        uoffset = static_cast<unsigned int>(offset);
                    }

                    deep::core::chars_converter<unsigned int> converter;
                    converter.minimum_ = 2;
                    converter.maximum_ = 2;

                    auto size_aux = size - 1;
                    uoffset /= 60;
                    auto cs = convert_integer(str + 1, --size_aux, uoffset / 60, 2, 2);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    str[3] = ':';
                    size_aux = size - size_aux - 2;
                    cs = convert_integer(str + 4, --size_aux, uoffset % 60, 2, 2);
                    if (cs != deep::core::converter_status::success)
                        return cs;

                    result.append(str);
                }
                break;
            }
            default: {
                break;
            }
            }
        }

        if (!used)
            result.append(repeat, c);
        i += repeat;
    }

    std::memcpy(buffer, result.data(), result.size());
    buffer_size = result.size();
    return deep::core::converter_status::success;
}

}

deep::core::converter_status deep::core::chars_converter<deep::core::datetime>::make_chars(char *buffer, std::size_t &buffer_size, const deep::core::datetime &datetime)
{
    if (this->format_.empty())
        return default_make_chars(buffer, buffer_size, datetime);
    else
        return format_make_chars(buffer, buffer_size, datetime, this->format_);
}

deep::core::converter_status deep::core::value_converter<deep::core::datetime>::make_value(deep::core::datetime &datetime, const char *str, std::size_t size)
{
    static const deep::core::datetime invalid_dt{{0,0,0},{0,0,0},0};

    std::regex dt_regex{"^ *(\\d{4}-\\d{2}-\\d{2})T(\\d{2}:\\d{2}:\\d{2}(?:\\.\\d+)?)(Z|(?:\\+|-)\\d{2}:\\d{2}) *$"};
    std::cmatch dt_match;

    if(!std::regex_match(str, str + size, dt_match, dt_regex)) {
        datetime = invalid_dt;
        return deep::core::converter_status::unsupported_argument;
    }

    deep::core::converter_status cs;
    deep::core::date d;
    cs = deep::core::from_chars(d, dt_match[1].str().data(), dt_match[1].str().size());
    if (cs != deep::core::converter_status::success)
        return cs;

    deep::core::time t;
    cs = deep::core::from_chars(t, dt_match[2].str().data(), dt_match[2].str().size());
    if (cs != deep::core::converter_status::success)
        return cs;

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
    return deep::core::converter_status::success;
}
