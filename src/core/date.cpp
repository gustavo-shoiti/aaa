#include "deepfw/core/date.hpp"
#include "deepfw/core/utility.hpp"

deepfw::core::date::date()
    : day_{0},
      year_{0},
      month_{0}
{
}

deepfw::core::date::date(deepfw::core::date::day_type d, deepfw::core::date::month_type m, deepfw::core::date::year_type y)
    : day_(d),
      year_(y),
      month_(m)
{
}

void deepfw::core::date::set_day(deepfw::core::date::day_type d)
{
    this->day_ = d;
}

deepfw::core::date::day_type deepfw::core::date::get_day() const
{
    return this->day_;
}

void deepfw::core::date::set_month(deepfw::core::date::month_type m)
{
    this->month_ = m;
}

deepfw::core::date::month_type deepfw::core::date::get_month() const
{
    return this->month_;
}

void deepfw::core::date::set_year(deepfw::core::date::year_type y)
{
    this->year_ = y;
}

deepfw::core::date::year_type deepfw::core::date::get_year() const
{
    return this->year_;
}

std::string deepfw::core::date::to_string() const
{
    return deepfw::core::integral_to_string(this->year_, 4) + '-' +
           deepfw::core::integral_to_string(this->month_, 2) + '-' +
           deepfw::core::integral_to_string(this->day_, 2);
}

deepfw::core::date deepfw::core::date::from_string(const std::string &str)
{
    static const deepfw::core::date invalid_date{0, 0, 0};

    if(str.length() != 10 || str[4] != '-' || str[7] != '-') {
        /* FIXME: set error, invalid format */
        return invalid_date;
    }

    const auto y = deepfw::core::string_to_integral<deepfw::core::date::year_type>(str.substr(0, 4));
    const auto m = deepfw::core::string_to_integral<deepfw::core::date::month_type>(str.substr(5, 2));
    const auto d = deepfw::core::string_to_integral<deepfw::core::date::day_type>(str.substr(8, 2));

    return deepfw::core::date{d, m, y};
}
