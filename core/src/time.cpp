#include "deepfw/core/time.hpp"
#include "deepfw/core/utility.hpp"

deepfw::core::time::time()
    : hour_{0},
      minute_{0},
      second_{0},
      millisecond_{0}
{
}

deepfw::core::time::time(deepfw::core::time::hour_type h, deepfw::core::time::minute_type m, deepfw::core::time::second_type s, deepfw::core::time::millisecond_type ms)
    : hour_(h),
      minute_(m),
      second_(s),
      millisecond_(ms)
{
}

void deepfw::core::time::set_hour(deepfw::core::time::hour_type h)
{
    this->hour_ = h;
}

deepfw::core::time::hour_type deepfw::core::time::get_hour() const
{
    return this->hour_;
}

void deepfw::core::time::set_minute(deepfw::core::time::minute_type m)
{
    this->minute_ = m;
}

deepfw::core::time::minute_type deepfw::core::time::get_minute() const
{
    return this->minute_;
}

void deepfw::core::time::set_second(deepfw::core::time::second_type s)
{
    this->second_ = s;
}

deepfw::core::time::second_type deepfw::core::time::get_second() const
{
    return this->second_;
}

void deepfw::core::time::set_milliseconds(deepfw::core::time::millisecond_type ms)
{
    this->millisecond_ = ms;
}

deepfw::core::time::millisecond_type deepfw::core::time::get_milliseconds() const
{
    return this->millisecond_;
}

std::string deepfw::core::time::to_string() const
{
    std::string str = deepfw::core::integral_to_string(this->hour_, 2) + ':' +
                      deepfw::core::integral_to_string(this->minute_, 2) + ':' +
                      deepfw::core::integral_to_string(this->second_, 2);

    if(this->millisecond_ > 0) {
        str += '.';
        str += deepfw::core::integral_to_string(this->millisecond_, 3);
    }

    return str;
}

deepfw::core::time deepfw::core::time::from_string(const std::string &str)
{
    static const deepfw::core::time invalid_time{0, 0, 0};

    if(str.length() < 8 || str.length() == 9 || str[2] != ':' || str[5] != ':' || (str.length() > 8 && str[8] != '.')) {
        /* FIXME: set error, invalid format */
        return invalid_time;
    }

    /* 01234567890123456 */
    /* 00:00:00.00000000 */
    const auto h = deepfw::core::string_to_integral<deepfw::core::time::hour_type>(str.substr(0, 2));
    const auto m = deepfw::core::string_to_integral<deepfw::core::time::minute_type>(str.substr(3, 2));
    const auto s = deepfw::core::string_to_integral<deepfw::core::time::second_type>(str.substr(6, 2));
    deepfw::core::time::millisecond_type ms = 0;

    if(str.length() > 8)
        ms = deepfw::core::string_to_integral<deepfw::core::time::millisecond_type>(str.substr(9));

    return deepfw::core::time{h, m, s, ms};
}
