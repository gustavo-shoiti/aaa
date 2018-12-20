#ifndef DEEP_CORE_DATETIME_HPP_INCLUDED
#define DEEP_CORE_DATETIME_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/date.hpp"
#include "deep/core/time.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

/* TODO: alterar erros de formato para algo mais elaborado */
class DEEPBASE_CORE_VISIBILITY_CLASS error_datetime : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<error_datetime, 1> invalid_format{};

    ~error_datetime();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_invalid_format(const std::string &received_value) noexcept;

private:
    friend deep::core::result::status_item;
    static error_datetime &instance() noexcept;
};

class DEEPBASE_CORE_VISIBILITY_CLASS datetime
{
public:
    datetime();
    datetime(const deep::core::date &d, const deep::core::time &t, int offset);
    datetime(const datetime &other);
    datetime(datetime &&other) noexcept;
    ~datetime();

    void set_date(const deep::core::date &date);
    deep::core::date get_date() const noexcept;

    void set_time(const deep::core::time &time);
    deep::core::time get_time() const noexcept;

    void set_offset(int offset);
    int get_offset() const noexcept;

    std::string to_string() const;
    long long int to_msecs_since_epoch() const;
    datetime to_offset(int secs_offset);

    static datetime from_string(const std::string &str, deep::core::result::status &rs);
    static datetime from_msecs_since_epoch(long long int msecs_since_epoch);
    static datetime now();

    bool operator>(const datetime &other) const;
    bool operator<(const datetime &other) const;
    bool operator>=(const datetime &other) const;
    bool operator<=(const datetime &other) const;
    bool operator==(const datetime &other) const;
    bool operator!=(const datetime &other) const;

    datetime &operator=(const datetime &other);
    datetime &operator=(datetime &&other) noexcept;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DATETIME_HPP_INCLUDED */
