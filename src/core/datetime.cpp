#include "deepfw/core/datetime.hpp"
#include "deepfw/core/utility.hpp"

#include "deepfw/core/detail/datetime.hpp"
#include "deepfw/core/adjust_integral.hpp"

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#influde <windows.h>
#else
#include <sys/time.h>
#endif

#include <regex>

DEEPFW_DEFINE_PIMPL(deepfw::core::datetime, deepfw::core::detail::timestamp)

deepfw::core::datetime::datetime()
{
    deepfw::core::pimpl::construct_data(this);
}

deepfw::core::datetime::datetime(const deepfw::core::date &d, const deepfw::core::time &t, int offset)
{
    deepfw::core::detail::timestamp ts;
    ts.set_julian_day(d.to_julian_day());
    ts.set_time_in_msecs(t.to_milliseconds());
    ts.set_offset(offset);

    deepfw::core::pimpl::construct_data(this, ts);
}

deepfw::core::datetime::datetime(const deepfw::core::datetime &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deepfw::core::datetime::datetime(deepfw::core::datetime &&other) noexcept (noexcept (deepfw::core::pimpl::move_construct_data(std::declval<deepfw::core::datetime*>(), &other)))
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::core::datetime::~datetime()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deepfw::core::datetime::set_date(const deepfw::core::date &date)
{
    DEEPFW_D(this);
    d.set_julian_day(date.to_julian_day());
}

deepfw::core::date deepfw::core::datetime::get_date() const noexcept
{
    DEEPFW_D(this);
    return deepfw::core::date::from_julian_day(d.get_julian_day());
}

void deepfw::core::datetime::set_time(const deepfw::core::time &time)
{
    DEEPFW_D(this);
    d.set_time_in_msecs(time.to_milliseconds());
}

deepfw::core::time deepfw::core::datetime::get_time() const noexcept
{
    DEEPFW_D(this);
    return deepfw::core::time::from_milliseconds(d.get_time_in_msecs());
}

void deepfw::core::datetime::set_offset(int offset)
{
    DEEPFW_D(this);
    d.set_offset(offset);
}

int deepfw::core::datetime::get_offset() const noexcept
{
    DEEPFW_D(this);
    return d.get_offset();
}

std::string deepfw::core::datetime::to_string() const
{
    /* https://tools.ietf.org/html/rfc3339 */

    deepfw::core::time time = this->get_time();
    time.set_milliseconds(0);
    std::string str = this->get_date().to_string() + 'T' + time.to_string();

    if(this->get_offset() == 0) {
        str += 'Z';
    } else {
        unsigned int uoff;

        if(this->get_offset() < 0) {
            str += '-';
            uoff = static_cast<unsigned int>(-this->get_offset());
        } else {
            str += '+';
            uoff = static_cast<unsigned int>(this->get_offset());
        }

        uoff /= 60;
        str += deepfw::core::integral_to_string(uoff / 60, 2);
        str += ':';
        str += deepfw::core::integral_to_string(uoff % 60, 2);
    }

    return str;
}

long long int deepfw::core::datetime::to_msecs_since_epoch() const
{
    DEEPFW_D(this);
    return d.get_msec_since_epoch();
}

deepfw::core::datetime deepfw::core::datetime::to_offset(int secs_offset)
{
    DEEPFW_D(this);
    deepfw::core::datetime dt = deepfw::core::datetime::from_msecs_since_epoch(d.get_msec_since_epoch() + (secs_offset * 1000));
    dt.set_offset(secs_offset);
    return dt;
}

deepfw::core::datetime deepfw::core::datetime::from_string(const std::string &str)
{
    static const deepfw::core::datetime invalid_dt{{0,0,0},{0,0,0},0};

    std::regex dt_regex{"^ *(\\d{4}-\\d{2}-\\d{2})T(\\d{2}:\\d{2}:\\d{2}(?:\\.\\d+)?)(Z|(?:\\+|-)\\d{2}:\\d{2}) *$"};
    std::smatch dt_match;

    if(!std::regex_match(str, dt_match, dt_regex)) {
        /* FIXME: set error, invalid format */
        return invalid_dt;
    }

    const deepfw::core::date d = deepfw::core::date::from_string(dt_match[1]);
    const deepfw::core::time t = deepfw::core::time::from_string(dt_match[2]);
    const std::string off_str = dt_match[3];

    int off_int = 0;

    if(off_str != "Z") {
        /* 012345 */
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

    return deepfw::core::datetime{d, t, off_int};
}

deepfw::core::datetime deepfw::core::datetime::from_msecs_since_epoch(std::int64_t msecs_since_epoch)
{
    deepfw::core::detail::timestamp t;
    t.set_epoch_in_msecs(msecs_since_epoch);

    deepfw::core::datetime dt;
    deepfw::core::pimpl::get_data(&dt) = t;

    return dt;
}

deepfw::core::datetime deepfw::core::datetime::now()
{
    deepfw::core::detail::timestamp ts;
    std::int64_t msecs_since_epoch = 0;

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
    SYSTEMTIME st;
    std::memset(&st, 0, sizeof(SYSTEMTIME));

    deepfw::core::detail::julian_day_number jd;
    jd.set_dmy(st.wDay, st.wMonth, st.wYear);

    ts.set_julian_day(jd.get_value_in_julian_day_number());
    ts.set_time_in_msecs(((st.wHour * 60 * 60) + (st.wMinute * 60) + st.wSecond) * 1000 + st.wMilliseconds);
#else
    timeval tv;
    gettimeofday(&tv, 0);
    msecs_since_epoch = tv.tv_sec * 1000;
    ts.set_epoch_in_msecs(msecs_since_epoch);
#endif

    deepfw::core::date d = deepfw::core::date::from_julian_day(ts.get_julian_day());
    deepfw::core::time t = deepfw::core::time::from_milliseconds(ts.get_time_in_msecs());

    return deepfw::core::datetime{d, t, 0};
}

bool deepfw::core::datetime::operator>(const deepfw::core::datetime &other)
{
    return this->to_msecs_since_epoch() > other.to_msecs_since_epoch();
}

bool deepfw::core::datetime::operator<(const deepfw::core::datetime &other)
{
    return this->to_msecs_since_epoch() < other.to_msecs_since_epoch();
}

bool deepfw::core::datetime::operator>=(const deepfw::core::datetime &other)
{
    return this->to_msecs_since_epoch() >= other.to_msecs_since_epoch();
}

bool deepfw::core::datetime::operator<=(const deepfw::core::datetime &other)
{
    return this->to_msecs_since_epoch() <= other.to_msecs_since_epoch();
}

bool deepfw::core::datetime::operator==(const deepfw::core::datetime &other)
{
    return this->to_msecs_since_epoch() == other.to_msecs_since_epoch();
}

bool deepfw::core::datetime::operator!=(const deepfw::core::datetime &other)
{
    return this->to_msecs_since_epoch() != other.to_msecs_since_epoch();
}

deepfw::core::datetime &deepfw::core::datetime::operator=(const deepfw::core::datetime &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deepfw::core::datetime &deepfw::core::datetime::operator=(deepfw::core::datetime &&other) noexcept  (noexcept (deepfw::core::pimpl::move_assign_data(std::declval<deepfw::core::datetime*>(), &other)))
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}
