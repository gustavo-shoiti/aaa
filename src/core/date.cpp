#include "deepfw/core/date.hpp"
#include "deepfw/core/utility.hpp"
#include "deepfw/core/detail/datetime.hpp"

DEEPFW_DEFINE_PIMPL(deepfw::core::date, deepfw::core::detail::julian_day_number)

deepfw::core::date::date()
{
    deepfw::core::pimpl::construct_data(this);
}

deepfw::core::date::date(unsigned int d, unsigned int m, int y)
{
    deepfw::core::detail::julian_day_number jd;
    jd.set_dmy(d, m, y);
    deepfw::core::pimpl::construct_data(this, jd);
}

deepfw::core::date::date(const deepfw::core::date &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deepfw::core::date::date(deepfw::core::date &&other) noexcept /*(noexcept (deepfw::core::pimpl::move_construct_data(std::declval<deepfw::core::date*>(), &other)))*/
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::core::date::~date()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deepfw::core::date::set_day(unsigned int day)
{
    DEEPFW_D(this);
    d.set_day(day);
}

unsigned int deepfw::core::date::get_day() const noexcept
{
    DEEPFW_D(this);
    return d.get_day();
}

void deepfw::core::date::set_month(unsigned int month)
{
    DEEPFW_D(this);
    d.set_month(month);
}

unsigned int deepfw::core::date::get_month() const noexcept
{
    DEEPFW_D(this);
    return d.get_month();
}

void deepfw::core::date::set_year(int year)
{
    DEEPFW_D(this);
    d.set_year(year);
}

int deepfw::core::date::get_year() const noexcept
{
    DEEPFW_D(this);
    return d.get_year();
}

std::string deepfw::core::date::to_string() const
{
    std::string str;
    int year = this->get_year();

    if(year < 0)
        str = "-";

    str += deepfw::core::integral_to_string(deepfw::core::adjust_integral<unsigned int>(deepfw::core::absolute_number(this->get_year())), 4) + '-' +
            deepfw::core::integral_to_string(this->get_month(), 2) + '-' +
            deepfw::core::integral_to_string(this->get_day(), 2);

    return str;
}

std::int64_t deepfw::core::date::to_julian_day() const noexcept
{
    DEEPFW_D(this);
    return d.get_value_in_julian_day_number();
}

deepfw::core::date deepfw::core::date::from_string(const std::string &str)
{
    static const deepfw::core::date invalid_date{0, 0, 0};

    if(str.length() != 10 || str[4] != '-' || str[7] != '-') {
        /* FIXME: set error, invalid format */
        return invalid_date;
    }

    const auto y = deepfw::core::string_to_integral<unsigned int>(str.substr(0, 4));
    const auto m = deepfw::core::string_to_integral<unsigned int>(str.substr(5, 2));
    const auto d = deepfw::core::string_to_integral<unsigned int>(str.substr(8, 2));

    return deepfw::core::date{d, m, deepfw::core::adjust_integral<int>(y)};
}

deepfw::core::date deepfw::core::date::from_julian_day(std::int64_t julian_day)
{
    deepfw::core::date d;
    deepfw::core::pimpl::get_data(&d).set_value_in_julian_day_number(julian_day);
    return d;
}

bool deepfw::core::date::operator<(const deepfw::core::date &other)
{
    return this->to_julian_day() < other.to_julian_day();
}

bool deepfw::core::date::operator>(const deepfw::core::date &other)
{
    return this->to_julian_day() > other.to_julian_day();
}

bool deepfw::core::date::operator<=(const deepfw::core::date &other)
{
    return this->to_julian_day() <= other.to_julian_day();
}

bool deepfw::core::date::operator>=(const deepfw::core::date &other)
{
    return this->to_julian_day() >= other.to_julian_day();
}

bool deepfw::core::date::operator==(const deepfw::core::date &other)
{
    return this->to_julian_day() == other.to_julian_day();
}

bool deepfw::core::date::operator!=(const deepfw::core::date &other)
{
    return this->to_julian_day() != other.to_julian_day();
}

deepfw::core::date &deepfw::core::date::operator=(const deepfw::core::date &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deepfw::core::date &deepfw::core::date::operator=(deepfw::core::date &&other) noexcept (noexcept (deepfw::core::pimpl::move_assign_data(std::declval<deepfw::core::date*>(), &other)))
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}
