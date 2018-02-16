#ifndef __DEEPFW_CORE_DATE_HPP_INCLUDED
#define __DEEPFW_CORE_DATE_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY date
{
    DEEPFW_DECLARE_PIMPL(date)

public:
    date();
    date(unsigned int d, unsigned int m, int y);
    date(const date &other);
    date(date &&other) noexcept;
    ~date();

    void set_day(unsigned int d);
    unsigned int get_day() const noexcept;

    void set_month(unsigned int m);
    unsigned int get_month() const noexcept;

    void set_year(int y);
    int get_year() const noexcept;

    std::string to_string() const;
    std::int64_t to_julian_day() const noexcept;

    static date from_string(const std::string &str);
    static date from_julian_day(std::int64_t julian_day);

    bool operator<(const deepfw::core::date &other);
    bool operator>(const deepfw::core::date &other);
    bool operator<=(const deepfw::core::date &other);
    bool operator>=(const deepfw::core::date &other);
    bool operator==(const deepfw::core::date &other);
    bool operator!=(const deepfw::core::date &other);

    date &operator=(const date &other);
    date &operator=(date &&other) noexcept;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DATE_HPP_INCLUDED */
