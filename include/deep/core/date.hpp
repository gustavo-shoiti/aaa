#ifndef DEEP_CORE_DATE_HPP_INCLUDED
#define DEEP_CORE_DATE_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/pimpl.hpp"
#include "deep/core/result/status.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

/* TODO: alterar erros de formato para algo mais elaborado */
class DEEPBASE_CORE_VISIBILITY_CLASS error_date : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<error_date, 1> invalid_format{};

    ~error_date();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_invalid_format(const std::string &received_value) noexcept;

private:
    friend deep::core::result::status_item;
    static error_date &instance() noexcept;
};

class DEEPBASE_CORE_VISIBILITY_CLASS date
{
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
    long long int to_julian_day() const noexcept;

    static date from_string(const std::string &str, deep::core::result::status &rs);
    static date from_julian_day(long long int julian_day);

    bool operator<(const deep::core::date &other) const;
    bool operator>(const deep::core::date &other) const;
    bool operator<=(const deep::core::date &other) const;
    bool operator>=(const deep::core::date &other) const;
    bool operator==(const deep::core::date &other) const;
    bool operator!=(const deep::core::date &other) const;

    date &operator=(const date &other);
    date &operator=(date &&other) noexcept;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DATE_HPP_INCLUDED */
