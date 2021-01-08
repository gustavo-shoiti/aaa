#ifndef DEEP_CORE_OPTIONAL_HPP_INCLUDED
#define DEEP_CORE_OPTIONAL_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <type_traits>
#include <utility>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

template <typename T, bool = std::is_trivially_destructible<T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_base
{
    union { char null_; T value_; };
    bool has_value_;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional_base() noexcept : null_(), has_value_(false)
    {
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit optional_base(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
        : value_(std::forward<Args>(a)...),
          has_value_(true)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void reset() noexcept {
        this->has_value_ = false;
    }
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_base<T, false>
{
    union { char null_; T value_; };
    bool has_value_;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional_base() noexcept : null_(), has_value_(false)
    {
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit optional_base(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value)
        : value_(std::forward<Args>(a)...),
          has_value_(true)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_base() noexcept(std::is_nothrow_destructible<T>::value) {
        this->reset();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void reset() noexcept(std::is_nothrow_destructible<T>::value) {
        if(this->has_value_) {
            this->value_.~T();
            this->has_value_ = false;
        }
    }
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_base_impl : deep::core::detail::optional_base<T>
{
    using deep::core::detail::optional_base<T>::optional_base;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value() const noexcept {
        return this->has_value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_value() & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_value() const & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&get_value() && noexcept {
        this->has_value_ = false;
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&get_value() const && noexcept {
        this->has_value_ = false;
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional_base_impl &as_base_impl() & noexcept {
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const optional_base_impl &as_base_impl() const & noexcept {
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional_base_impl &&as_base_impl() && noexcept {
        return std::move(*this);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const optional_base_impl &&as_base_impl() const && noexcept {
        return std::move(*this);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void emplace_construct(Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
        if(this->has_value_) {
            deep::core::show_message_and_exit("BUG FOUND! O método emplace_construct da classe optional não pode ser chamada caso já exista um valor", 1);
        }

        ::new (reinterpret_cast<void *>(std::addressof(this->value_))) T(std::forward<Args>(a)...);
        this->has_value_ = true;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void construct_from_other(U &&other) noexcept(std::is_nothrow_constructible<T, decltype(std::forward<U>(other).get_value())>::value) {
        if(other.has_value())
            this->emplace_construct(std::forward<U>(other).get_value());
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void assign_from_other(U &&other) noexcept(std::is_nothrow_assignable<T &, decltype(std::forward<U>(other).get_value())>::value && std::is_nothrow_constructible<T, decltype(std::forward<U>(other).get_value())>::value) {
        if(this->has_value_ && other.has_value()) {
            this->value_ = std::forward<U>(other).get_value();
        } else if(other.has_value()) {
            this->construct_from_other(std::forward<U>(other));
        } else if(this->has_value_) {
            this->reset();
        }
    }
};

template <typename T, bool = std::is_copy_constructible<T>::value, bool = std::is_trivially_copy_constructible<T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_constructible_base;

template <typename T, bool IsTrivial>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_constructible_base<T, false, IsTrivial> : deep::core::detail::optional_base_impl<T>
{
    using deep::core::detail::optional_base_impl<T>::optional_base_impl;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base(optional_copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base(const optional_copy_constructible_base &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base &operator=(optional_copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base &operator=(const optional_copy_constructible_base &) = default;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_constructible_base<T, true, true> : deep::core::detail::optional_base_impl<T>
{
    using deep::core::detail::optional_base_impl<T>::optional_base_impl;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_constructible_base<T, true, false> : deep::core::detail::optional_base_impl<T>
{
    using deep::core::detail::optional_base_impl<T>::optional_base_impl;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base(optional_copy_constructible_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base(const optional_copy_constructible_base &other) noexcept(noexcept(std::declval<optional_copy_constructible_base>().construct_from_other(other)))
        : deep::core::detail::optional_base_impl<T>()
    {
        this->construct_from_other(other.as_base_impl());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base &operator=(optional_copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_constructible_base &operator=(const optional_copy_constructible_base &) = default;
};

template <typename T, bool = std::is_copy_assignable<T>::value, bool = std::is_trivially_copy_assignable<T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_assignable_base;

template <typename T, bool IsTrivial>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_assignable_base<T, false, IsTrivial> : deep::core::detail::optional_copy_constructible_base<T>
{
    using deep::core::detail::optional_copy_constructible_base<T>::optional_copy_constructible_base;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base(optional_copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base(const optional_copy_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_copy_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base &operator=(optional_copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base &operator=(const optional_copy_assignable_base &) = delete;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_assignable_base<T, true, true> : deep::core::detail::optional_copy_constructible_base<T>
{
    using deep::core::detail::optional_copy_constructible_base<T>::optional_copy_constructible_base;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_copy_assignable_base<T, true, false> : deep::core::detail::optional_copy_constructible_base<T>
{
    using deep::core::detail::optional_copy_constructible_base<T>::optional_copy_constructible_base;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base(optional_copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base(const optional_copy_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_copy_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base &operator=(optional_copy_assignable_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_copy_assignable_base &operator=(const optional_copy_assignable_base &other) noexcept(noexcept(std::declval<optional_copy_assignable_base>().assign_from_other(other))) {
        this->assign_from_other(other.as_base_impl());
        return *this;
    }
};

template <typename T, bool = std::is_move_constructible<T>::value, bool = std::is_trivially_move_constructible<T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_constructible_base;

template <typename T, bool IsTrivial>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_constructible_base<T, false, IsTrivial> : deep::core::detail::optional_copy_assignable_base<T>
{
    using deep::core::detail::optional_copy_assignable_base<T>::optional_copy_assignable_base;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base(optional_move_constructible_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base(const optional_move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base &operator=(optional_move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base &operator=(const optional_move_constructible_base &) = default;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_constructible_base<T, true, true> : deep::core::detail::optional_copy_assignable_base<T>
{
    using deep::core::detail::optional_copy_assignable_base<T>::optional_copy_assignable_base;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_constructible_base<T, true, false> : deep::core::detail::optional_copy_assignable_base<T>
{
    using deep::core::detail::optional_copy_assignable_base<T>::optional_copy_assignable_base;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base(optional_move_constructible_base &&other) noexcept(noexcept(std::declval<optional_move_constructible_base>().construct_from_other(std::move(other))))
        : deep::core::detail::optional_copy_assignable_base<T>()
    {
        this->construct_from_other(std::move(other).as_base_impl());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base(const optional_move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base &operator=(optional_move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_constructible_base &operator=(const optional_move_constructible_base &) = default;
};

template <typename T, bool = std::is_move_assignable<T>::value, bool = std::is_trivially_move_assignable<T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_assignable_base;

template <typename T, bool IsTrivial>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_assignable_base<T, false, IsTrivial> : deep::core::detail::optional_move_constructible_base<T>
{
    using deep::core::detail::optional_move_constructible_base<T>::optional_move_constructible_base;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base(optional_move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base(const optional_move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base &operator=(optional_move_assignable_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base &operator=(const optional_move_assignable_base &) = default;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_assignable_base<T, true, true> : deep::core::detail::optional_move_constructible_base<T>
{
    using deep::core::detail::optional_move_constructible_base<T>::optional_move_constructible_base;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional_move_assignable_base<T, true, false> : deep::core::detail::optional_move_constructible_base<T>
{
    using deep::core::detail::optional_move_constructible_base<T>::optional_move_constructible_base;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base(optional_move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base(const optional_move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional_move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base &operator=(optional_move_assignable_base &&other) noexcept(noexcept(std::declval<optional_move_assignable_base>().assign_from_other(std::move(other)))) {
        this->assign_from_other(std::move(other).as_base_impl());
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional_move_assignable_base &operator=(const optional_move_assignable_base &) = default;
};

} /* detail */

struct DEEPBASE_CORE_VISIBILITY_HIDDEN nullopt_t {
    struct DEEPBASE_CORE_VISIBILITY_HIDDEN dummy_t { explicit dummy_t() = default; };
    constexpr explicit nullopt_t(dummy_t) noexcept {}
};

extern DEEPBASE_CORE_VISIBILITY_VARIABLE deep::core::nullopt_t nullopt;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE optional : private deep::core::detail::optional_move_assignable_base<T>
{
    using base_type = deep::core::detail::optional_move_assignable_base<T>;

    static_assert(!std::is_same<deep::core::in_place_t, T>::value, "deep::core::optional<T> (requirements): T = deep::core::in_place_t");
    static_assert(!std::is_reference<T>::value, "deep::core::optional<T> (requirements): T must be not a reference");
    static_assert(std::is_destructible<T>::value, "deep::core::optional<T> (requirements): T must be destructible");

    template <typename U, typename Q>
    struct converting_constructor_properties_impl {
        static constexpr bool is_enabled() noexcept {
            return !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
                   !std::is_same<deep::core::remove_cvref_t<U>, optional>::value &&
                   std::is_constructible<T, Q>::value &&
                   !std::is_constructible<T, deep::core::optional<U> &>::value &&
                   !std::is_constructible<T, const deep::core::optional<U> &>::value &&
                   !std::is_constructible<T, deep::core::optional<U> &&>::value &&
                   !std::is_constructible<T, const deep::core::optional<U> &&>::value &&
                   !std::is_convertible<deep::core::optional<U> &, T>::value &&
                   !std::is_convertible<const deep::core::optional<U> &, T>::value &&
                   !std::is_convertible<deep::core::optional<U> &&, T>::value &&
                   !std::is_convertible<const deep::core::optional<U> &&, T>::value;
        }

        static constexpr bool must_be_explicit() noexcept {
            return converting_constructor_properties_impl::is_enabled() && !std::is_convertible<Q, T>::value;
        }

        static constexpr bool must_be_implicit() noexcept {
            return converting_constructor_properties_impl::is_enabled() && std::is_convertible<Q, T>::value;
        }
    };

    template <typename U, typename Q>
    struct converting_assignment_properties_impl {
        static constexpr bool is_enabled() noexcept {
            return std::is_constructible<T, Q>::value &&
                   std::is_assignable<T &, Q>::value &&
                   !std::is_constructible<T, deep::core::optional<U> &>::value &&
                   !std::is_constructible<T, const deep::core::optional<U> &>::value &&
                   !std::is_constructible<T, deep::core::optional<U> &&>::value &&
                   !std::is_constructible<T, const deep::core::optional<U> &&>::value &&
                   !std::is_convertible<deep::core::optional<U> &, T>::value &&
                   !std::is_convertible<const deep::core::optional<U> &, T>::value &&
                   !std::is_convertible<deep::core::optional<U> &&, T>::value &&
                   !std::is_convertible<const deep::core::optional<U> &&, T>::value &&
                   !std::is_assignable<T &, deep::core::optional<U> &>::value &&
                   !std::is_assignable<T &, const deep::core::optional<U> &>::value &&
                   !std::is_assignable<T &, deep::core::optional<U> &&>::value &&
                   !std::is_assignable<T &, const deep::core::optional<U> &&>::value;
        }
    };

    template <typename U>
    struct converting_move_constructor_properties : converting_constructor_properties_impl<U, U &&> {};

    template <typename U>
    struct converting_copy_constructor_properties : converting_constructor_properties_impl<U, const U &> {};

    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled() noexcept {
            return !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
                   !std::is_same<deep::core::remove_cvref_t<U>, optional>::value &&
                   std::is_constructible<T, U &&>::value;
        }

        static constexpr bool must_be_explicit() noexcept {
            return value_constructor_properties::is_enabled() && !std::is_convertible<U &&, T>::value;
        }

        static constexpr bool must_be_implicit() noexcept {
            return value_constructor_properties::is_enabled() && std::is_convertible<U &&, T>::value;
        }
    };

    template <typename U>
    struct perfect_forwarded_assignment_properties {
        static constexpr bool is_enabled() noexcept {
            return !std::is_same<deep::core::remove_cvref_t<U>, optional>::value &&
                   std::is_constructible<T, U>::value &&
                   std::is_assignable<T &, U>::value &&
                   (!std::is_scalar<T>::value || !std::is_same<std::decay_t<U>, T>::value);
        }
    };

    template <typename U>
    struct converting_move_assignment_properties : converting_assignment_properties_impl<U, U &&> {};

    template <typename U>
    struct converting_copy_assignment_properties : converting_assignment_properties_impl<U, U> {};

public:
    using value_type = T;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional() noexcept = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional(deep::core::nullopt_t) noexcept
        : optional()
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional(optional &&) noexcept(std::is_nothrow_move_constructible<T>::value) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr optional(const optional &) = default;

    template <typename U, std::enable_if_t<converting_move_constructor_properties<U>::must_be_implicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE optional(optional<U> &&other) {
        this->construct_from_other(std::move(other).as_base_impl());
    }

    template <typename U, std::enable_if_t<converting_move_constructor_properties<U>::must_be_explicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit optional(optional<U> &&other) {
        this->construct_from_other(std::move(other).as_base_impl());
    }

    template <typename U, std::enable_if_t<converting_copy_constructor_properties<U>::must_be_implicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE optional(const optional<U> &other) {
        this->construct_from_other(other.as_base_impl());
    }

    template <typename U, std::enable_if_t<converting_copy_constructor_properties<U>::must_be_explicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit optional(const optional<U> &other) {
        this->construct_from_other(other.as_base_impl());
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args&&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit optional(deep::core::in_place_t, Args &&... a)
        : base_type(deep::core::in_place_t(), std::forward<Args>(a)...)
    {
    }

    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args&&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit optional(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a)
        : base_type(deep::core::in_place_t(), ilist, std::forward<Args>(a)...)
    {
    }

    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_implicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr optional(U &&value) : base_type(deep::core::in_place_t(), std::forward<U>(value))
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~optional() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void swap(optional &other) noexcept(std::is_nothrow_move_constructible<T>::value && deep::core::is_nothrow_swappable<T>::value) {
        if(this->has_value() && other.has_value()) {
            using std::swap;
            swap(*(*this), *other);
        } else if(other.has_value()) {
            this->emplace_construct(std::move(*other));
            other.reset();
        } else if(this->has_value()) {
            other.emplace_construct(std::move(*(*this)));
            this->reset();
        }
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args&&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE T &emplace(Args&&... a) {
        this->reset();
        this->emplace_construct(std::forward<Args>(a)...);

        return this->value();
    }

    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args&&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE T &emplace(std::initializer_list<U> ilist, Args&&... a) {
        this->reset();
        this->emplace_construct(ilist, std::forward<Args>(a)...);

        return this->value();
    }

    using base_type::reset;
    using base_type::has_value;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &value() const & {
        if(!this->has_value())
            deep::core::show_message_and_exit("BUG FOUND! Verifique se há valor no optional antes de chamar o método 'const T &value()'", 1);

        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &value() & {
        if(!this->has_value())
            deep::core::show_message_and_exit("BUG FOUND! Verifique se há valor no optional antes de chamar o método 'T &value()'", 1);

        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&value() const && {
        if(!this->has_value())
            deep::core::show_message_and_exit("BUG FOUND! Verifique se há valor no optional antes de chamar o método 'const T &&value()'", 1);

        return std::move(this->get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&value() && {
        if(!this->has_value())
            deep::core::show_message_and_exit("BUG FOUND! Verifique se há valor no optional antes de chamar o método 'T &&value()'", 1);

        return std::move(this->get_value());
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr T value_or(U &&v) const & {
        static_assert(std::is_copy_constructible<T>::value, "deep::core::optional<T>::value_or: T must be copy-constructible");
        static_assert(std::is_convertible<U &&, T>::value, "deep::core::optional<T>::value_or: U && must be convertible to T");

        if(this->has_value())
            return this->get_value();

        return static_cast<T>(std::forward<U>(v));
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr T value_or(U &&v) && {
        static_assert(std::is_copy_constructible<T>::value, "deep::core::optional<T>::value_or: T must be copy-constructible");
        static_assert(std::is_convertible<U &&, T>::value, "deep::core::optional<T>::value_or: U && must be convertible to T");

        if(this->has_value())
            return this->get_value();

        return static_cast<T>(std::forward<U>(v));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit operator bool() const noexcept {
        return this->has_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T *operator->() const {
        return std::addressof(this->get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T *operator->() {
        return std::addressof(this->get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &operator*() const & {
        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &operator*() & {
        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&operator*() const && {
        return std::move(this->get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&operator*() && {
        return std::move(this->get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional &operator=(deep::core::nullopt_t) noexcept {
        this->reset();
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional &operator=(optional &&) noexcept(std::is_nothrow_move_assignable<T>::value && std::is_nothrow_move_constructible<T>::value) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS optional &operator=(const optional &) = default;

    template <typename U = T, std::enable_if_t<perfect_forwarded_assignment_properties<U>::is_enabled(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE optional &operator=(U &&value) {
        if(this->has_value())
            this->get_value() = std::forward<U>(value);
        else
            this->emplace_construct(std::forward<U>(value));

        return *this;
    }

    template <typename U, std::enable_if_t<converting_move_assignment_properties<U>::is_enabled(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE optional &operator=(optional<U> &&other) {
        this->assign_from_other(std::move(other));
        return *this;
    }

    template <typename U, std::enable_if_t<converting_copy_assignment_properties<U>::is_enabled(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE optional &operator=(const optional<U> &other) {
        this->assign_from_other(other);
        return *this;
    }

    template <typename>
    friend class deep::core::optional;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_OPTIONAL_HPP_INCLUDED */
