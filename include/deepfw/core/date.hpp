#ifndef __DEEPFW_CORE_DATE_HPP_INCLUDED
#define __DEEPFW_CORE_DATE_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPFW_CORELIBRARY_PUBLIC date
{
    typedef unsigned char day_type;
    typedef unsigned char month_type;
    typedef unsigned short int year_type;

public:
    date();
    date(day_type d, month_type m, year_type y);

    void set_day(day_type d);
    day_type get_day() const; /* [C++11]: noexcept */

    void set_month(month_type m);
    month_type get_month() const; /* [C++11]: noexcept */

    void set_year(year_type y);
    year_type get_year() const; /* [C++11]: noexcept */

    std::string to_string() const;

    static date from_string(const std::string &str);

private:
    day_type day_;
    year_type year_;
    month_type month_;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DATE_HPP_INCLUDED */
