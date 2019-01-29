#include "deep/core/time.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/integral.hpp"
#include "deep/core/detail/datetime.hpp"

deep::core::error_time::~error_time()
{
}

const char * deep::core::error_time::get_name() const noexcept
{
    return "deep-core-error-time";
}

const deep::core::error_time &deep::core::error_time::instance() noexcept
{
    static deep::core::error_time p;
    return p;
}

const char * deep::core::error_time::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::core::error_time::invalid_format_t::get_value():
        return "O formato informado está fora do esperado";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::core::error_time::create(deep::core::result::stack::item &i, deep::core::error_time::invalid_format_t, const std::string &received_value) const
{
    i.set_argument("expected-format", "HH:MM:SS[.ssssssss]");
    i.set_argument("received-value", received_value);
}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::time::data
{
    deep::core::detail::time_in_msecs tm_;
};

deep::core::time::time() = default;
deep::core::time::time(const deep::core::time &) = default;
deep::core::time::time(deep::core::time &&) noexcept = default;

deep::core::time::time(int hour, unsigned int minute, unsigned int second, unsigned int milliseconds)
{
    this->impl_->tm_.set_hms(hour, minute, second, milliseconds);
}

deep::core::time::~time() = default;

void deep::core::time::set_hour(int hour)
{
    this->impl_->tm_.set_hour(hour);
}

int deep::core::time::get_hour() const noexcept
{
    return this->impl_->tm_.get_hour();
}

void deep::core::time::set_minute(unsigned int minute)
{
    this->impl_->tm_.set_minute(minute);
}

unsigned int deep::core::time::get_minute() const noexcept
{
    return this->impl_->tm_.get_minute();
}

void deep::core::time::set_second(unsigned int second)
{
    this->impl_->tm_.set_second(second);
}

unsigned int deep::core::time::get_second() const noexcept
{
    return this->impl_->tm_.get_second();
}

void deep::core::time::set_milliseconds(unsigned int milliseconds)
{
    this->impl_->tm_.set_milliseconds(milliseconds);
}

unsigned int deep::core::time::get_milliseconds() const noexcept
{
    return this->impl_->tm_.get_milliseconds();
}

std::string deep::core::time::to_string() const
{
    std::string str;

    auto hour = this->get_hour();
    if(hour < 0)
        str = "-";

    str += deep::core::integral_to_string(deep::core::adjust_integral<unsigned int>(deep::core::absolute_number(hour)), 2) + ":" +
            deep::core::integral_to_string(this->get_minute(), 2) + ':' +
            deep::core::integral_to_string(this->get_second(), 2);

    if(this->get_milliseconds() > 0) {
        str += '.';
        str += deep::core::integral_to_string(this->get_milliseconds(), 3);
    }

    return str;
}

std::int32_t deep::core::time::to_milliseconds() const
{
    return this->impl_->tm_.get_value_in_milliseconds();
}

deep::core::time deep::core::time::from_string(const std::string &str, deep::core::result::stack &rs)
{
    static const deep::core::time invalid_time{0, 0, 0};

    if(str.length() < 8 || str.length() == 9 || str[2] != ':' || str[5] != ':' || (str.length() > 8 && str[8] != '.')) {
        rs.assign(deep::core::error_time::invalid_format_t(), str);
        return invalid_time;
    }

    /* 01234567890123456 */
    /* 00:00:00.00000000 */

    unsigned int temp = deep::core::string_to_integral<unsigned int>(str.substr(0, 2), rs);
    if(rs.has_failed())
        return invalid_time;

    int h = deep::core::adjust_integral<int>(temp);
    const auto m = deep::core::string_to_integral<unsigned int>(str.substr(3, 2), rs);
    if(rs.has_failed())
        return invalid_time;

    const auto s = deep::core::string_to_integral<unsigned int>(str.substr(6, 2), rs);
    if(rs.has_failed())
        return invalid_time;

    unsigned int ms = 0;

    if(str.length() > 8) {
        ms = deep::core::string_to_integral<unsigned int>(str.substr(9), rs);
        if(rs.has_failed())
            return invalid_time;
    }

    return deep::core::time{h, m, s, ms};
}

deep::core::time deep::core::time::from_milliseconds(std::int32_t milliseconds)
{
    deep::core::time t;
    t.impl_->tm_.set_value_in_milliseconds(milliseconds);
    return t;
}

bool deep::core::time::operator<(const deep::core::time &other) const
{
    return this->to_milliseconds() < other.to_milliseconds();
}

bool deep::core::time::operator>(const deep::core::time &other) const
{
    return this->to_milliseconds() > other.to_milliseconds();
}

bool deep::core::time::operator<=(const deep::core::time &other) const
{
    return this->to_milliseconds() <= other.to_milliseconds();
}

bool deep::core::time::operator>=(const deep::core::time &other) const
{
    return this->to_milliseconds() >= other.to_milliseconds();
}

bool deep::core::time::operator==(const deep::core::time &other) const
{
    return this->to_milliseconds() == other.to_milliseconds();
}

bool deep::core::time::operator!=(const deep::core::time &other) const
{
    return this->to_milliseconds() != other.to_milliseconds();
}

deep::core::time &deep::core::time::operator=(const deep::core::time &) = default;
deep::core::time &deep::core::time::operator=(deep::core::time &&) noexcept = default;
