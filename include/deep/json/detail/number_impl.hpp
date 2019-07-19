#ifndef DEEP_JSON_DETAIL_NUMBERIMPL_HPP_INCLUDED
#define DEEP_JSON_DETAIL_NUMBERIMPL_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/detail/value_impl.hpp"

#include "deep/core/variant.hpp"

#include <limits>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_JSON_VISIBILITY_HIDDEN number_impl final : public deep::json::detail::value_impl
{
    template <typename T> struct value_fits_in_impl
    {
        template <typename I>
        std::enable_if_t<
            (std::is_unsigned<I>::value == std::is_unsigned<T>::value) && (std::is_signed<I>::value == std::is_signed<T>::value),
            bool
        > operator()(I n) const {
            return n >= std::numeric_limits<T>::lowest() && n <= std::numeric_limits<T>::max();
        }

        template <typename I>
        std::enable_if_t<
            std::is_unsigned<T>::value && std::is_signed<I>::value,
            bool
        > operator()(I n) const
        {
            if (n < 0)
                return false;

            return static_cast<std::make_unsigned_t<I>>(n) <= std::numeric_limits<T>::max();
        }

        template <typename I>
        std::enable_if_t<
            std::is_signed<T>::value && std::is_unsigned<I>::value,
            bool
        > operator()(I n) const
        {
            return n <= static_cast<std::make_unsigned_t<T>>(std::numeric_limits<T>::max());
        }
    };

    using variant_type = deep::core::variant<
                             int,
                             unsigned int,
                             long int,
                             unsigned long int,
                             long long int,
                             unsigned long long int
                         >;

public:
    constexpr number_impl() noexcept : value_(0) {}
    constexpr number_impl(number_impl &&) noexcept = default;
    constexpr number_impl(const number_impl &) noexcept = default;
    ~number_impl() noexcept override = default;

    template <typename T, std::enable_if_t<std::is_constructible<number_impl::variant_type, T &&>::value, int> = 0>
    constexpr number_impl(T &&v) noexcept(std::is_nothrow_constructible<number_impl::variant_type, T &&>::value)
        : value_(std::forward<T>(v))
    {
    }

    deep::json::detail::value_type get_type() const noexcept override {
        return deep::json::detail::value_type::number;
    }

    deep::core::pimpl_ptr<deep::json::detail::value_impl> copy_to_pimpl_of_base() const override {
        return deep::core::pimpl_ptr<deep::json::detail::number_impl>(deep::core::in_place_t{}, *this);
    }

    template <typename T>
    std::enable_if_t<std::is_assignable<number_impl::variant_type &, T &&>::value> set_value(T &&v) noexcept(std::is_nothrow_assignable<number_impl::variant_type &, T &&>::value) {
        this->value_ = std::forward<T>(v);
    }

    template <typename T>
    T get_value() const {
        return deep::core::visit([](auto n) { return static_cast<T>(n); }, this->value_);
    }

    template <typename T>
    bool current_value_fits_in() const {
        return deep::core::visit(number_impl::value_fits_in_impl<T>{}, this->value_);
    }

    number_impl &operator=(number_impl &&) noexcept = default;
    number_impl &operator=(const number_impl &) noexcept = default;

private:
    number_impl::variant_type value_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_NUMBERIMPL_HPP_INCLUDED */
