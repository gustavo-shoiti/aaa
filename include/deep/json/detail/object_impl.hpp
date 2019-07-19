#ifndef DEEP_JSON_DETAIL_OBJECTIMPL_HPP_INCLUDED
#define DEEP_JSON_DETAIL_OBJECTIMPL_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/object.hpp"
#include "deep/json/detail/value_impl.hpp"

#include "deep/core/double_linked_list.hpp"

#include <map>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_JSON_VISIBILITY_HIDDEN object_impl final : public deep::json::detail::value_impl
{
public:
    object_impl() = default;
    object_impl(object_impl &&) = delete;

    object_impl(const object_impl &other) {
        for(auto &m : other.members_)
            this->append(m.get_name(), m.get_value());
    }

    ~object_impl() override = default;

    deep::json::detail::value_type get_type() const noexcept override {
        return deep::json::detail::value_type::object;
    }

    deep::core::pimpl_ptr<deep::json::detail::value_impl> copy_to_pimpl_of_base() const override {
        return deep::core::pimpl_ptr<deep::json::detail::object_impl>(deep::core::in_place_t{}, *this);
    }

    deep::core::double_linked_list<deep::json::object::member>::iterator begin() noexcept {
        return this->members_.begin();
    }

    deep::core::double_linked_list<deep::json::object::member>::const_iterator cbegin() const noexcept {
        return this->members_.cbegin();
    }

    deep::core::double_linked_list<deep::json::object::member>::iterator end() noexcept {
        return this->members_.end();
    }

    deep::core::double_linked_list<deep::json::object::member>::const_iterator cend() const noexcept {
        return this->members_.cend();
    }

    deep::core::double_linked_list<deep::json::object::member>::iterator find(deep::core::string_view name) {
        auto it = this->names_map_.find(name);

        if(it == this->names_map_.end())
            return this->members_.end();

        return it->second;
    }

    deep::core::double_linked_list<deep::json::object::member>::const_iterator find(deep::core::string_view name) const {
        auto it = this->names_map_.find(name);

        if(it == this->names_map_.end())
            return this->members_.end();

        return it->second;
    }

    std::size_t size() const noexcept {
        return this->members_.size();
    }

    void clear() {
        this->names_map_.clear();
        this->members_.clear();
    }

    template <typename Value>
    std::enable_if_t<
        std::is_same<deep::core::remove_cvref_t<Value>, deep::json::value>::value,
        deep::core::double_linked_list<deep::json::object::member>::iterator
    > append(deep::core::string_view name, Value &&v) {
        auto names_it = this->names_map_.find(name);

        if(names_it != this->names_map_.end()) {
            names_it->second->set_value(std::forward<Value>(v));

            return names_it->second;
        }

        auto members_it = this->members_.emplace(this->members_.end(), name, std::forward<Value>(v));

        this->names_map_[members_it->get_name()] = members_it;

        return members_it;
    }

    void erase(deep::core::string_view name) {
        auto names_it = this->names_map_.find(name);

        if(names_it != this->names_map_.end()) {
            auto mem_it = names_it->second;

            this->names_map_.erase(names_it);
            this->members_.erase(mem_it);
        }
    }

    object_impl &operator=(object_impl &&) = delete;
    object_impl &operator=(const object_impl &) = delete;

private:
    deep::core::double_linked_list<deep::json::object::member> members_;
    std::map<std::string, deep::core::double_linked_list<deep::json::object::member>::iterator> names_map_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_OBJECTIMPL_HPP_INCLUDED */
