#ifndef DEEP_CORE_DATE_HPP_INCLUDED
#define DEEP_CORE_DATE_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/string_converter.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS date
{
public:
    struct pimpl_allocator_type;

    date() noexcept;
    date(unsigned int d, unsigned int m, int y);
    date(const date &other);
#if !defined(DEEP_PROCESSOR_IA32)
    date(date &&other) noexcept;
#endif
    ~date();

    void swap(date &other) noexcept;

    void set_day(unsigned int d);
    unsigned int get_day() const noexcept;

    void set_month(unsigned int m);
    unsigned int get_month() const noexcept;

    void set_year(int y);
    int get_year() const noexcept;

    long long int to_julian_day() const noexcept;

    static date from_julian_day(long long int julian_day);

    bool operator<(const deep::core::date &other) const;
    bool operator>(const deep::core::date &other) const;
    bool operator<=(const deep::core::date &other) const;
    bool operator>=(const deep::core::date &other) const;
    bool operator==(const deep::core::date &other) const;
    bool operator!=(const deep::core::date &other) const;

    date &operator=(const date &other);
#if !defined(DEEP_PROCESSOR_IA32)
    date &operator=(date &&other) noexcept;
#endif

private:
    deep::core::pimpl::storage<date> impl_;
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS chars_converter<deep::core::date>
{
    deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, deep::core::date date);
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS value_converter<deep::core::date>
{
    deep::core::converter_status make_value(deep::core::date &date, const char *str, std::size_t size);
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DATE_HPP_INCLUDED */
