#include "deep/core/datetime.hpp"
#include "deep/core/utility.hpp"

#include "deep/core/detail/datetime.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/integral.hpp"

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#include <windows.h>
#else
#include <sys/time.h>
#endif

#include <regex>

namespace {

class error_datetime_category final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override {
        return "deep-core-error-datetime";
    }

    std::string get_message(deep::core::result_severity, int value) const override {
        switch(static_cast<deep::core::error_datetime>(value)) {
        case deep::core::error_datetime::invalid_format:
            return "O formato informado está fora do esperado";
        }

        return {};
    }
};

}

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct result_category_for_enum<deep::core::error_datetime>
{
    static deep::core::result_category& get(const deep::core::error_datetime &) noexcept {
        static error_datetime_category e;
        return e;
    }
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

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

std::string deep::core::datetime::to_string() const
{
    /* https://tools.ietf.org/html/rfc3339 */

    deep::core::time time = this->get_time();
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
        str += deep::core::integral_to_string(uoff / 60, 2);
        str += ':';
        str += deep::core::integral_to_string(uoff % 60, 2);
    }

    return str;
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

deep::core::datetime deep::core::datetime::from_string(const std::string &str, deep::core::result_status &rs)
{
    static const deep::core::datetime invalid_dt{{0,0,0},{0,0,0},0};

    std::regex dt_regex{"^ *(\\d{4}-\\d{2}-\\d{2})T(\\d{2}:\\d{2}:\\d{2}(?:\\.\\d+)?)(Z|(?:\\+|-)\\d{2}:\\d{2}) *$"};
    std::smatch dt_match;

    if(!std::regex_match(str, dt_match, dt_regex)) {
        rs = deep::core::error_datetime::invalid_format;
        rs.set_argument("expected_format", "YYYY-mm-ddTHH:MM:SS[.sssss](Z|(+|-)HH:MM)");
        rs.set_argument("received_value", str);
        return invalid_dt;
    }

    const deep::core::date d = deep::core::date::from_string(dt_match[1], rs);
    if(rs.has_failed())
        return {};

    const deep::core::time t = deep::core::time::from_string(dt_match[2], rs);
    if(rs.has_failed())
        return {};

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

    return deep::core::datetime{d, t, off_int};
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
