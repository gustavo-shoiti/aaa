#include "deepfw/core/time.hpp"
#include "deepfw/core/utility.hpp"

#include "deepfw/core/detail/datetime.hpp"

DEEPFW_DEFINE_PIMPL(deepfw::core::time, deepfw::core::detail::time_in_msecs)

deepfw::core::time::time()
{
    deepfw::core::pimpl::construct_data(this);
}

deepfw::core::time::time(const deepfw::core::time &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deepfw::core::time::time(deepfw::core::time &&other) noexcept (noexcept (deepfw::core::pimpl::move_construct_data(std::declval<deepfw::core::time*>(), &other)))
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::core::time::time(int hour, unsigned int minute, unsigned int second, unsigned int milliseconds)
{
    deepfw::core::detail::time_in_msecs t;
    t.set_hms(hour, minute, second, milliseconds);

    deepfw::core::pimpl::construct_data(this, t);
}

void deepfw::core::time::set_hour(int hour)
{
    DEEPFW_D(this);
    d.set_hour(hour);
}

int deepfw::core::time::get_hour() const noexcept
{
    DEEPFW_D(this);
    return d.get_hour();
}

void deepfw::core::time::set_minute(unsigned int minute)
{
    DEEPFW_D(this);
    d.set_minute(minute);
}

unsigned int deepfw::core::time::get_minute() const noexcept
{
    DEEPFW_D(this);
    return d.get_minute();
}

void deepfw::core::time::set_second(unsigned int second)
{
    DEEPFW_D(this);
    d.set_second(second);
}

unsigned int deepfw::core::time::get_second() const noexcept
{
    DEEPFW_D(this);
    return d.get_second();
}

void deepfw::core::time::set_milliseconds(unsigned int milliseconds)
{
    DEEPFW_D(this);
    d.set_milliseconds(milliseconds);
}

unsigned int deepfw::core::time::get_milliseconds() const noexcept
{
    DEEPFW_D(this);
    return d.get_milliseconds();
}

std::string deepfw::core::time::to_string() const
{
    std::string str;

    auto hour = this->get_hour();
    if(hour < 0)
        str = "-";

    str += deepfw::core::integral_to_string(deepfw::core::adjust_integral<unsigned int>(deepfw::core::absolute_number(hour)), 2) + ":" +
            deepfw::core::integral_to_string(this->get_minute(), 2) + ':' +
            deepfw::core::integral_to_string(this->get_second(), 2);

    if(this->get_milliseconds() > 0) {
        str += '.';
        str += deepfw::core::integral_to_string(this->get_milliseconds(), 3);
    }

    return str;
}

std::int32_t deepfw::core::time::to_milliseconds() const
{
    DEEPFW_D(this);
    return d.get_value_in_milliseconds();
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

    int h = deepfw::core::adjust_integral<int>(deepfw::core::string_to_integral<unsigned int>(str.substr(0, 2)));
    const auto m = deepfw::core::string_to_integral<unsigned int>(str.substr(3, 2));
    const auto s = deepfw::core::string_to_integral<unsigned int>(str.substr(6, 2));
    unsigned int ms = 0;

    if(str.length() > 8)
        ms = deepfw::core::string_to_integral<unsigned int>(str.substr(9));

    return deepfw::core::time{h, m, s, ms};
}

deepfw::core::time deepfw::core::time::from_milliseconds(std::int32_t milliseconds)
{
    deepfw::core::time t;
    deepfw::core::pimpl::get_data(&t).set_value_in_milliseconds(milliseconds);
    return t;
}

bool deepfw::core::time::operator<(const deepfw::core::time &other)
{
    return this->to_milliseconds() < other.to_milliseconds();
}

bool deepfw::core::time::operator>(const deepfw::core::time &other)
{
    return this->to_milliseconds() > other.to_milliseconds();
}

bool deepfw::core::time::operator<=(const deepfw::core::time &other)
{
    return this->to_milliseconds() <= other.to_milliseconds();
}

bool deepfw::core::time::operator>=(const deepfw::core::time &other)
{
    return this->to_milliseconds() >= other.to_milliseconds();
}

bool deepfw::core::time::operator==(const deepfw::core::time &other)
{
    return this->to_milliseconds() == other.to_milliseconds();
}

bool deepfw::core::time::operator!=(const deepfw::core::time &other)
{
    return this->to_milliseconds() != other.to_milliseconds();
}

deepfw::core::time &deepfw::core::time::operator=(const deepfw::core::time &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deepfw::core::time &deepfw::core::time::operator=(deepfw::core::time &&other) noexcept (noexcept (deepfw::core::pimpl::move_assign_data(std::declval<deepfw::core::time*>(), &other)))
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}
