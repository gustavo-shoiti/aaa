#ifndef DEEP_JSON_DETAIL_BOOLEANIMPL_HPP_INCLUDED
#define DEEP_JSON_DETAIL_BOOLEANIMPL_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/detail/value_impl.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_JSON_VISIBILITY_HIDDEN boolean_impl final : public deep::json::detail::value_impl
{
public:
    constexpr boolean_impl() noexcept : b_{false} {}
    constexpr boolean_impl(boolean_impl &&) noexcept = default;
    constexpr boolean_impl(const boolean_impl &) noexcept = default;
    constexpr explicit boolean_impl(bool b) noexcept : b_{b} {}
    ~boolean_impl() noexcept override = default;

    bool get_bool() const noexcept {
        return this->b_;
    }

    void set_bool(bool b) noexcept {
        this->b_ = b;
    }

    deep::json::detail::value_type get_type() const noexcept override {
        return deep::json::detail::value_type::boolean;
    }

    deep::core::pimpl_ptr<value_impl> copy_to_pimpl_of_base() const override {
        return deep::core::pimpl_ptr<deep::json::detail::boolean_impl>(deep::core::in_place_t{}, *this);
    }

    boolean_impl &operator=(boolean_impl &&) noexcept = default;
    boolean_impl &operator=(const boolean_impl &) noexcept = default;

private:
    bool b_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_BOOLEANIMPL_HPP_INCLUDED */
