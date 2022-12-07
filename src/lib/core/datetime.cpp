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

std::once_flag flag;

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
    typedef WINBOOL (*FPTR_SYSTEMTIMETOTZSPECIFICLOCALTIMEEX)(CONST DYNAMIC_TIME_ZONE_INFORMATION *lpTimeZoneInformation, CONST SYSTEMTIME *lpUniversalTime, LPSYSTEMTIME lpLocalTime);

    FPTR_SYSTEMTIMETOTZSPECIFICLOCALTIMEEX fptr_system_time_to_tz;

    std::call_once(flag, [&] {
        auto handle = GetModuleHandleA("kernel32.dll");

        fptr_system_time_to_tz = (FPTR_SYSTEMTIMETOTZSPECIFICLOCALTIMEEX)GetProcAddress(handle, "SystemTimeToTzSpecificLocalTimeEx");
    });

    SYSTEMTIME st;
    std::memset(&st, 0, sizeof(SYSTEMTIME));
    GetSystemTime(&st);

    SYSTEMTIME st_local;
    if (fptr_system_time_to_tz != nullptr) {
        if (!fptr_system_time_to_tz(nullptr, &st, &st_local))
            st_local = st;
    } else {
        if (!SystemTimeToTzSpecificLocalTime(nullptr, &st, &st_local))
            st_local = st;
    }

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

}

deep::core::converter_status deep::core::chars_converter<deep::core::datetime>::make_chars(char *buffer, std::size_t &buffer_size, deep::core::datetime datetime)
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
