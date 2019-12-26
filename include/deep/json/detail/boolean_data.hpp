#ifndef DEEP_JSON_DETAIL_BOOLEANDATA_HPP_INCLUDED
#define DEEP_JSON_DETAIL_BOOLEANDATA_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/boolean.hpp"
#include "deep/json/detail/value_data.hpp"

#include "deep/core/propagate_const.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_JSON_VISIBILITY_HIDDEN boolean_data : public deep::json::detail::value_data
{
    constexpr boolean_data() noexcept
        : value_data(deep::json::value_type::boolean),
          b_(false)
    {
    }

    constexpr boolean_data(boolean_data &&) noexcept = default;
    constexpr boolean_data(const boolean_data &) noexcept = default;
    ~boolean_data() noexcept = default;

    constexpr boolean_data &operator=(boolean_data &&) noexcept = default;
    constexpr boolean_data &operator=(const boolean_data &) noexcept = default;

    bool b_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::boolean::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<deep::json::detail::boolean_data *>;

    constexpr static auto &get_storage(deep::json::boolean *b) noexcept {
        return b->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::boolean *b) noexcept {
        return b->impl_;
    }
};

#endif /* DEEP_JSON_DETAIL_BOOLEANDATA_HPP_INCLUDED */
