#ifndef DEEP_JSON_DETAIL_STRINGIMPL_HPP_INCLUDED
#define DEEP_JSON_DETAIL_STRINGIMPL_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/detail/value_impl.hpp"

#include "deep/core/string_view.hpp"

#include <string>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_JSON_VISIBILITY_HIDDEN string_impl final : public deep::json::detail::value_impl
{
public:
    string_impl() = default;
    string_impl(string_impl &&) noexcept = default;
    string_impl(const string_impl &) = default;
    ~string_impl() override = default;

    explicit string_impl(deep::core::string_view s)
        : str_(s)
    {
    }

    explicit string_impl(std::string &&s) noexcept(std::is_nothrow_move_constructible<std::string>::value)
        : str_(std::move(s))
    {
    }

    deep::json::detail::value_type get_type() const noexcept override {
        return deep::json::detail::value_type::string;
    }

    deep::core::pimpl_ptr<deep::json::detail::value_impl> copy_to_pimpl_of_base() const override {
        return deep::core::pimpl_ptr<deep::json::detail::string_impl>(deep::core::in_place_t{}, *this);
    }

    std::string &get_string_ref() noexcept {
        return this->str_;
    }

    const std::string &get_string_ref() const noexcept {
        return this->str_;
    }

    string_impl &operator=(string_impl &&) noexcept = default;
    string_impl &operator=(const string_impl &) = default;

private:
    std::string str_;
    //union {
    //    char *ptr_;
    //    char buffer_[32];
    //} storage_;
    //std::size_t length_;
    //std::size_t allocated_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_STRINGIMPL_HPP_INCLUDED */
