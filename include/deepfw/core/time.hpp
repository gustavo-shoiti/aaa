#ifndef __DEEPFW_CORE_TIME_HPP_INCLUDED
#define __DEEPFW_CORE_TIME_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPFW_CORELIBRARY_PUBLIC time
{
    typedef unsigned char hour_type;
    typedef unsigned char minute_type;
    typedef unsigned char second_type;
    typedef unsigned short int millisecond_type;

public:
    time();
    time(hour_type h, minute_type m, second_type s, millisecond_type ms = 0);

    void set_hour(hour_type h);
    hour_type get_hour() const; /* [C++11] noexcept */

    void set_minute(minute_type m);
    minute_type get_minute() const; /* [C++11] noexcept */

    void set_second(second_type s);
    second_type get_second() const; /* [C++11] noexcept */

    void set_milliseconds(millisecond_type ms);
    millisecond_type get_milliseconds() const; /* [C++11] noexcept */

    std::string to_string() const;

    static time from_string(const std::string &str);

private:
    hour_type hour_;
    minute_type minute_;
    second_type second_;
    millisecond_type millisecond_;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_TIME_HPP_INCLUDED */
