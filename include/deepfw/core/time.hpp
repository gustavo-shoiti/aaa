#ifndef __DEEPFW_CORE_TIME_HPP_INCLUDED
#define __DEEPFW_CORE_TIME_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY time
{
    DEEPFW_DECLARE_PIMPL(time)

public:
    time();
    time(const time &other);
    time(time &&other) noexcept;
    time(int h, unsigned int m, unsigned int s, unsigned int ms = 0);

    void set_hour(int hour);
    int get_hour() const noexcept;

    void set_minute(unsigned int minute);
    unsigned int get_minute() const noexcept;

    void set_second(unsigned int second);
    unsigned int get_second() const noexcept;

    void set_milliseconds(unsigned int milliseconds);
    unsigned int get_milliseconds() const noexcept;

    std::string to_string() const;
    std::int32_t to_milliseconds() const;

    static time from_string(const std::string &str);
    static time from_milliseconds(std::int32_t milliseconds);

    bool operator<(const deepfw::core::time &other);
    bool operator>(const deepfw::core::time &other);
    bool operator<=(const deepfw::core::time &other);
    bool operator>=(const deepfw::core::time &other);
    bool operator==(const deepfw::core::time &other);
    bool operator!=(const deepfw::core::time &other);

    time &operator=(const time &other);
    time &operator=(time &&other) noexcept;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_TIME_HPP_INCLUDED */
