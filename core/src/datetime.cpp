#include "deepfw/core/datetime.hpp"
#include "deepfw/core/utility.hpp"

#include <regex>

deepfw::core::datetime::datetime()
    : offset_{0}
{
}

deepfw::core::datetime::datetime(const deepfw::core::date &d, const deepfw::core::time &t, int offset)
    : offset_(offset),
      date_(d),
      time_(t)
{
}

void deepfw::core::datetime::set_date(const deepfw::core::date &d)
{
    this->date_ = d;
}

deepfw::core::date deepfw::core::datetime::get_date() const
{
    return this->date_;
}

void deepfw::core::datetime::set_time(const deepfw::core::time &t)
{
    this->time_ = t;
}

deepfw::core::time deepfw::core::datetime::get_time() const
{
    return this->time_;
}

void deepfw::core::datetime::set_offset(int o)
{
    this->offset_ = o;
}

int deepfw::core::datetime::get_offset() const
{
    return this->offset_;
}

std::string deepfw::core::datetime::to_string() const
{
    /* https://tools.ietf.org/html/rfc3339 */

    std::string str = this->date_.to_string() + 'T' + this->time_.to_string();

    if(this->offset_ == 0) {
        str += 'Z';
    } else {
        unsigned int uoff;

        if(this->offset_ < 0) {
            str += '-';
            uoff = static_cast<unsigned int>(-this->offset_);
        } else {
            str += '+';
            uoff = static_cast<unsigned int>(this->offset_);
        }

        uoff /= 60;
        str += deepfw::core::integral_to_string(uoff / 60, 2);
        str += ':';
        str += deepfw::core::integral_to_string(uoff % 60, 2);
    }

    return str;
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
