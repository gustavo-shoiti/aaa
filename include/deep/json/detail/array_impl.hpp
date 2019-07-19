#ifndef DEEP_JSON_DETAIL_ARRAYIMPL_HPP_INCLUDED
#define DEEP_JSON_DETAIL_ARRAYIMPL_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/value.hpp"
#include "deep/json/detail/value_impl.hpp"

#include <vector>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_JSON_VISIBILITY_HIDDEN array_impl final : public deep::json::detail::value_impl
{
public:
    array_impl() noexcept = default;
    array_impl(array_impl &&) noexcept = default;
    array_impl(const array_impl &) = default;
    ~array_impl() noexcept override = default;

    deep::json::detail::value_type get_type() const noexcept override {
        return deep::json::detail::value_type::array;
    }

    deep::core::pimpl_ptr<value_impl> copy_to_pimpl_of_base() const override {
        return deep::core::pimpl_ptr<deep::json::detail::array_impl>(deep::core::in_place_t{}, *this);
    }

    std::vector<deep::json::value> &get_vector_ref() noexcept {
        return this->values_;
    }

    const std::vector<deep::json::value> &get_vector_ref() const noexcept {
        return this->values_;
    }

    array_impl &operator=(array_impl &&) noexcept = default;
    array_impl &operator=(const array_impl &) = default;

private:
    std::vector<deep::json::value> values_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_ARRAYIMPL_HPP_INCLUDED */
