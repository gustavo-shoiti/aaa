#ifndef DEEP_JSON_DETAIL_NUMBERDATA_HPP_INCLUDED
#define DEEP_JSON_DETAIL_NUMBERDATA_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/number.hpp"
#include "deep/json/detail/value_data.hpp"

#include "deep/core/propagate_const.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_JSON_VISIBILITY_HIDDEN number_data : public deep::json::detail::value_data
{
    constexpr number_data() noexcept
        : value_data(deep::json::value_type::number),
          value_(0)
    {
    }

    constexpr number_data(number_data &&) noexcept = default;
    constexpr number_data(const number_data &) noexcept = default;
    ~number_data() noexcept = default;

    number_data &operator=(number_data &&) noexcept = default;
    constexpr number_data &operator=(const number_data &) noexcept = default;

    signed long long int value_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::number::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<deep::json::detail::number_data *>;

    constexpr static auto &get_storage(deep::json::number *n) noexcept {
        return n->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::number *n) noexcept {
        return n->impl_;
    }
};

#endif /* DEEP_JSON_DETAIL_NUMBERDATA_HPP_INCLUDED */
