#ifndef DEEP_CORE_DATETIME_HPP_INCLUDED
#define DEEP_CORE_DATETIME_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/date.hpp"
#include "deep/core/time.hpp"
#include "deep/core/string_converter.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS datetime
{
public:
    struct pimpl_allocator_type;

    datetime() noexcept;
    datetime(const deep::core::date &d, const deep::core::time &t, int offset);
    datetime(datetime &&other) noexcept;
    datetime(const datetime &other);
    ~datetime();

    void swap(datetime &other) noexcept;

    void set_date(const deep::core::date &date);
    deep::core::date get_date() const noexcept;

    void set_time(const deep::core::time &time);
    deep::core::time get_time() const noexcept;

    void set_offset(int offset);
    int get_offset() const noexcept;

    long long int to_msecs_since_epoch() const;
    datetime to_offset(int secs_offset);

    static datetime from_msecs_since_epoch(long long int msecs_since_epoch);
    static datetime now();
    static datetime now(int offset);
    static datetime utc_now();

    datetime &operator=(datetime &&other) noexcept;
    datetime &operator=(const datetime &other);
    bool operator>(const datetime &other) const;
    bool operator<(const datetime &other) const;
    bool operator>=(const datetime &other) const;
    bool operator<=(const datetime &other) const;
    bool operator==(const datetime &other) const;
    bool operator!=(const datetime &other) const;

private:
    deep::core::pimpl::storage<datetime> impl_;
};

/* TODO: alterar erros de formato para algo mais elaborado */
class DEEPBASE_CORE_VISIBILITY_CLASS error_datetime : public deep::core::result::category
{
public:
    using invalid_format_t = deep::core::result::code<error_datetime, 1>;

    ~error_datetime();

    const char *get_name() const noexcept override;
    const char *get_message(int value) const noexcept override;

    void create(deep::core::result::stack::item &i, error_datetime::invalid_format_t, const std::string &received_value) const;

    static const error_datetime &instance() noexcept;
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS chars_converter<deep::core::datetime>
{
    std::string format_;

    deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, const deep::core::datetime &datetime);
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS value_converter<deep::core::datetime>
{
    deep::core::converter_status make_value(deep::core::datetime &datetime, const char *str, std::size_t size);
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DATETIME_HPP_INCLUDED */
