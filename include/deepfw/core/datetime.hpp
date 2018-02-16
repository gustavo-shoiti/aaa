#ifndef __DEEPFW_CORE_DATETIME_HPP_INCLUDED
#define __DEEPFW_CORE_DATETIME_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/date.hpp"
#include "deepfw/core/time.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY datetime
{
    DEEPFW_DECLARE_PIMPL(datetime)

public:
    datetime();
    datetime(const deepfw::core::date &d, const deepfw::core::time &t, int offset);
    datetime(const datetime &other);
    datetime(datetime &&other) noexcept;
    ~datetime();

    void set_date(const deepfw::core::date &date);
    deepfw::core::date get_date() const noexcept;

    void set_time(const deepfw::core::time &time);
    deepfw::core::time get_time() const noexcept;

    void set_offset(int offset);
    int get_offset() const noexcept;

    std::string to_string() const;
    long long int to_msecs_since_epoch() const;
    datetime to_offset(int secs_offset);

    static datetime from_string(const std::string &str);
    static datetime from_msecs_since_epoch(std::int64_t msecs_since_epoch);
    static datetime now();

    bool operator>(const datetime &other);
    bool operator<(const datetime &other);
    bool operator>=(const datetime &other);
    bool operator<=(const datetime &other);
    bool operator==(const datetime &other);
    bool operator!=(const datetime &other);

    datetime &operator=(const datetime &other);
    datetime &operator=(datetime &&other) noexcept;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DATETIME_HPP_INCLUDED */
