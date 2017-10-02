#ifndef __DEEPFW_CORE_DATETIME_HPP_INCLUDED
#define __DEEPFW_CORE_DATETIME_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/date.hpp"
#include "deepfw/core/time.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPFW_CORELIBRARY_PUBLIC datetime
{
public:
    datetime();
    datetime(const deepfw::core::date &d, const deepfw::core::time &t, int offset);

    void set_date(const deepfw::core::date &d);
    deepfw::core::date get_date() const; /* [C++11]: noexcept */

    void set_time(const deepfw::core::time &t);
    deepfw::core::time get_time() const; /* [C++11]: noexcept */

    void set_offset(int o);
    int get_offset() const; /* [C++11]: noexcept */

    std::string to_string() const;

    static datetime from_string(const std::string &str);

private:
    int offset_;
    deepfw::core::date date_;
    deepfw::core::time time_;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DATETIME_HPP_INCLUDED */
