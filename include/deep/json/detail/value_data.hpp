#ifndef DEEP_JSON_DETAIL_VALUEDATA_HPP_INCLUDED
#define DEEP_JSON_DETAIL_VALUEDATA_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/value.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_JSON_VISIBILITY_HIDDEN value_data
{
public:
    constexpr deep::json::value_type get_type() const noexcept {
        return this->type_;
    }

protected:
//    constexpr value_data() noexcept = default;
    constexpr value_data(value_data &&) noexcept = default;
    constexpr value_data(const value_data &) noexcept = default;
    ~value_data() noexcept = default;

    constexpr explicit value_data(deep::json::value_type t) noexcept
        : type_(t)
    {
    }

    constexpr value_data &operator=(value_data &&) noexcept = default;
    constexpr value_data &operator=(const value_data &) noexcept = default;

private:
    deep::json::value_type type_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_VALUEDATA_HPP_INCLUDED */
