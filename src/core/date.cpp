#include "deep/core/date.hpp"
#include "deep/core/integral.hpp"
#include "deep/core/detail/datetime.hpp"

deep::core::error_date::~error_date()
{
}

deep::core::error_date &deep::core::error_date::instance() noexcept
{
    static deep::core::error_date p;
    return p;
}

const char * deep::core::error_date::get_name() const noexcept
{
    return "deep-core-error-date";
}

const char * deep::core::error_date::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::core::error_date::invalid_format.get_value():
        return "O formato informado está fora do esperado";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::core::error_date::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::core::error_date::create_invalid_format(const std::string &received_value) noexcept
{
    deep::core::result::status_item item(invalid_format);
    item.set_argument("expected-format", "YYYY-mm-dd");
    item.set_argument("received-value", received_value);
    return item;
}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::date::data
{
    deep::core::detail::julian_day_number jd_;
};

deep::core::date::date() = default;

deep::core::date::date(unsigned int d, unsigned int m, int y)
{
    this->impl_->jd_.set_dmy(d, m, y);
}

deep::core::date::date(const deep::core::date &) = default;

deep::core::date::date(deep::core::date &&) noexcept = default;
deep::core::date::~date() = default;

void deep::core::date::set_day(unsigned int day)
{
    this->impl_->jd_.set_day(day);
}

unsigned int deep::core::date::get_day() const noexcept
{
    return this->impl_->jd_.get_day();
}

void deep::core::date::set_month(unsigned int month)
{
    this->impl_->jd_.set_month(month);
}

unsigned int deep::core::date::get_month() const noexcept
{
    return this->impl_->jd_.get_month();
}

void deep::core::date::set_year(int year)
{
    this->impl_->jd_.set_year(year);
}

int deep::core::date::get_year() const noexcept
{
    return this->impl_->jd_.get_year();
}

std::string deep::core::date::to_string() const
{
    std::string str;
    int year = this->get_year();

    if(year < 0)
        str = "-";

    str += deep::core::integral_to_string(deep::core::adjust_integral<unsigned int>(deep::core::absolute_number(this->get_year())), 4) + '-' +
            deep::core::integral_to_string(this->get_month(), 2) + '-' +
            deep::core::integral_to_string(this->get_day(), 2);

    return str;
}

long long int deep::core::date::to_julian_day() const noexcept
{
    return this->impl_->jd_.get_value_in_julian_day_number();
}

deep::core::date deep::core::date::from_string(const std::string &str, deep::core::result::status &rs)
{
    static const deep::core::date invalid_date{0, 0, 0};

    if(str.length() != 10 || str[4] != '-' || str[7] != '-') {
        rs = deep::core::error_date::create_invalid_format(str);
        return invalid_date;
    }

    const auto y = deep::core::string_to_integral<unsigned int>(str.substr(0, 4), rs);
    if(rs.has_failed())
            return invalid_date;

    const auto m = deep::core::string_to_integral<unsigned int>(str.substr(5, 2), rs);
    if(rs.has_failed())
            return invalid_date;

    const auto d = deep::core::string_to_integral<unsigned int>(str.substr(8, 2), rs);
    if(rs.has_failed())
            return invalid_date;

    return deep::core::date{d, m, deep::core::adjust_integral<int>(y)};
}

deep::core::date deep::core::date::from_julian_day(long long int julian_day)
{
    deep::core::date d;
    d.impl_->jd_.set_value_in_julian_day_number(julian_day);
    return d;
}

bool deep::core::date::operator<(const deep::core::date &other) const
{
    return this->to_julian_day() < other.to_julian_day();
}

bool deep::core::date::operator>(const deep::core::date &other) const
{
    return this->to_julian_day() > other.to_julian_day();
}

bool deep::core::date::operator<=(const deep::core::date &other) const
{
    return this->to_julian_day() <= other.to_julian_day();
}

bool deep::core::date::operator>=(const deep::core::date &other) const
{
    return this->to_julian_day() >= other.to_julian_day();
}

bool deep::core::date::operator==(const deep::core::date &other) const
{
    return this->to_julian_day() == other.to_julian_day();
}

bool deep::core::date::operator!=(const deep::core::date &other) const
{
    return this->to_julian_day() != other.to_julian_day();
}

deep::core::date &deep::core::date::operator=(const deep::core::date &) = default;
deep::core::date &deep::core::date::operator=(deep::core::date &&) noexcept = default;
