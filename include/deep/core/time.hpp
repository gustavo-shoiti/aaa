#ifndef DEEP_CORE_TIME_HPP_INCLUDED
#define DEEP_CORE_TIME_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/pimpl.hpp"
#include "deep/core/result_status.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

/* TODO: alterar erros de formato para algo mais elaborado */
enum class error_time : int {
    invalid_format
};

template <> struct result_status_can_be_constructed<deep::core::error_time>
{
    static constexpr bool value = true;
};

class DEEPBASE_CORE_VISIBILITY_CLASS time
{
public:
    time();
    time(const time &other);
    time(time &&other) noexcept;
    time(int h, unsigned int m, unsigned int s, unsigned int ms = 0);
    ~time();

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

    static time from_string(const std::string &str, deep::core::result_status &rs);
    static time from_milliseconds(std::int32_t milliseconds);

    bool operator<(const deep::core::time &other) const;
    bool operator>(const deep::core::time &other) const;
    bool operator<=(const deep::core::time &other) const;
    bool operator>=(const deep::core::time &other) const;
    bool operator==(const deep::core::time &other) const;
    bool operator!=(const deep::core::time &other) const;

    time &operator=(const time &other);
    time &operator=(time &&other) noexcept;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_TIME_HPP_INCLUDED */
