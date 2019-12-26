#ifndef DEEP_JSON_DETAIL_OBJECTDATA_HPP_INCLUDED
#define DEEP_JSON_DETAIL_OBJECTDATA_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/object.hpp"
#include "deep/json/detail/value_data.hpp"

#include "deep/core/propagate_const.hpp"

#include <map>
#include <vector>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_JSON_VISIBILITY_HIDDEN object_data : public deep::json::detail::value_data
{
    object_data() noexcept : value_data(deep::json::value_type::object)
    {
    }

    object_data(object_data &&) noexcept = default;
    object_data(const object_data &) = default;
    ~object_data() noexcept = default;

    deep::json::object_member *find_member(const deep::json::string &name)
    {
        auto it = this->index_map_.find(name);

        if(it == this->index_map_.end())
            return nullptr;

        return std::addressof(this->members_[it->second]);
    }

    const deep::json::object_member *find_member(const deep::json::string &name) const
    {
        auto it = this->index_map_.find(name);

        if(it == this->index_map_.end())
            return nullptr;

        return std::addressof(this->members_[it->second]);
    }

    object_data &operator=(object_data &&) noexcept = default;
    object_data &operator=(const object_data &) = default;

    std::vector<deep::json::object_member> members_;
    std::map<deep::json::string, std::size_t> index_map_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::object::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<deep::json::detail::object_data *>;

    constexpr static auto &get_storage(deep::json::object *o) noexcept {
        return o->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::object *o) noexcept {
        return o->impl_;
    }
};

#endif /* DEEP_JSON_DETAIL_OBJECTDATA_HPP_INCLUDED */
