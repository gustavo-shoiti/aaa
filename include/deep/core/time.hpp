#ifndef DEEP_CORE_TIME_HPP_INCLUDED
#define DEEP_CORE_TIME_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/string_converter.hpp"

#include <cstdint>
#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS time
{
public:
    struct pimpl_allocator_type;

    time() noexcept;
    time(time &&other) noexcept;
    time(const time &other);
    time(int h, unsigned int m, unsigned int s, unsigned int ms = 0);
    ~time();

    void swap(time &other) noexcept;

    void set_hour(int hour);
    int get_hour() const noexcept;

    void set_minute(unsigned int minute);
    unsigned int get_minute() const noexcept;

    void set_second(unsigned int second);
    unsigned int get_second() const noexcept;

    void set_milliseconds(unsigned int milliseconds);
    unsigned int get_milliseconds() const noexcept;

    std::int32_t to_milliseconds() const;

    static time from_milliseconds(std::int32_t milliseconds);

    time &operator=(time &&other) noexcept;
    time &operator=(const time &other);
    bool operator<(const deep::core::time &other) const;
    bool operator>(const deep::core::time &other) const;
    bool operator<=(const deep::core::time &other) const;
    bool operator>=(const deep::core::time &other) const;
    bool operator==(const deep::core::time &other) const;
    bool operator!=(const deep::core::time &other) const;

private:
    deep::core::pimpl::storage<time> impl_;
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS chars_converter<deep::core::time>
{
    deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, deep::core::time time);
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS value_converter<deep::core::time>
{
    deep::core::converter_status make_value(deep::core::time &time, const char *str, std::size_t size);
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_TIME_HPP_INCLUDED */
