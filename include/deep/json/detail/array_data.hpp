#ifndef DEEP_JSON_DETAIL_ARRAYDATA_HPP_INCLUDED
#define DEEP_JSON_DETAIL_ARRAYDATA_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/array.hpp"
#include "deep/json/detail/value_data.hpp"

#include "deep/core/propagate_const.hpp"

#include <vector>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_JSON_VISIBILITY_HIDDEN array_data : public deep::json::detail::value_data
{
    array_data() noexcept : value_data(deep::json::value_type::array)
    {
    }

    array_data(array_data &&) noexcept = default;
    array_data(const array_data &) = default;
    ~array_data() noexcept = default;

    array_data(std::initializer_list<deep::json::value> ilist)
        : array_data()
    {
        this->values_ = ilist;
    }

    array_data &operator=(array_data &&) noexcept = default;
    array_data &operator=(const array_data &) = default;

    std::vector<deep::json::value> values_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<deep::json::detail::array_data *>;

    constexpr static auto &get_storage(deep::json::array *a) noexcept {
        return a->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::array *a) noexcept {
        return a->impl_;
    }
};

#endif /* DEEP_JSON_DETAIL_ARRAYDATA_HPP_INCLUDED */
