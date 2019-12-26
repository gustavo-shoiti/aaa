#ifndef DEEP_JSON_DETAIL_STRINGDATA_HPP_INCLUDED
#define DEEP_JSON_DETAIL_STRINGDATA_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/string.hpp"
#include "deep/json/detail/value_data.hpp"

#include "deep/core/propagate_const.hpp"

#include <string>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_JSON_VISIBILITY_HIDDEN string_data : public deep::json::detail::value_data
{
    string_data() noexcept
        : value_data(deep::json::value_type::string)
    {
    }

    string_data(string_data &&) noexcept = default;
    string_data(const string_data &) = default;
    ~string_data() noexcept = default;

    string_data &operator=(string_data &&) noexcept = default;
    string_data &operator=(const string_data &) = default;

    std::string str_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::string::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<deep::json::detail::string_data *>;

    constexpr static auto &get_storage(deep::json::string *str) noexcept {
        return str->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::string *str) noexcept {
        return str->impl_;
    }
};

#endif /* DEEP_JSON_DETAIL_STRINGDATA_HPP_INCLUDED */
