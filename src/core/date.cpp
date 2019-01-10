#include "deep/core/date.hpp"
#include "deep/core/integral.hpp"
#include "deep/core/detail/datetime.hpp"

namespace {

class error_date_category final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override {
        return "deep-core-error-date";
    }

    std::string get_message(deep::core::result_severity, int value) const override {
        switch(static_cast<deep::core::error_date>(value)) {
        case deep::core::error_date::invalid_format:
            return "O formato informado está fora do esperado";
        }

        return {};
    }
};

}

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct result_category_for_enum<deep::core::error_date>
{
    static deep::core::result_category& get(const deep::core::error_date &) noexcept {
        static error_date_category e;
        return e;
    }
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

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

deep::core::date deep::core::date::from_string(const std::string &str, deep::core::result_status &rs)
{
    static const deep::core::date invalid_date{0, 0, 0};

    if(str.length() != 10 || str[4] != '-' || str[7] != '-') {
        rs = deep::core::error_date::invalid_format;
        rs.set_argument("expected-format", "YYYY-mm-dd");
        rs.set_argument("received-value", str);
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
