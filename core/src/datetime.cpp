#include "deepfw/core/datetime.hpp"
#include "deepfw/core/utility.hpp"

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
