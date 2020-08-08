#ifndef DEEP_CORE_EXPECTED_HPP_INCLUDED
#define DEEP_CORE_EXPECTED_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

struct unexpect_t {
    explicit unexpect_t() = default;
};

template <typename E> class unexpected;

namespace detail {
namespace expected_impl {

template <typename T>
using type_can_be_used_as_error = deep::core::negation<
                                      deep::core::disjunction<
                                          deep::core::negation<std::is_object<T>>,
                                          std::is_array<T>,
                                          deep::core::is_specialization_of<T, deep::core::unexpected>,
                                          std::is_const<T>,
                                          std::is_volatile<T>
                                      >
                                  >;

} /* expected_impl */
} /* detail */


template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE unexpected
{
    static_assert(deep::core::detail::expected_impl::type_can_be_used_as_error<E>::value, "The type E cannot be used as an error type");

    template <typename U, typename Q>
    struct converting_constructor_properties_impl {
        static constexpr bool is_enabled() noexcept {
            return std::is_constructible<E, Q>::value &&
                   !std::is_constructible<E, deep::core::unexpected<U> &>::value &&
                   !std::is_constructible<E, const deep::core::unexpected<U> &>::value &&
                   !std::is_constructible<E, deep::core::unexpected<U> &&>::value &&
                   !std::is_constructible<E, const deep::core::unexpected<U> &&>::value &&
                   !std::is_convertible<deep::core::unexpected<U> &, E>::value &&
                   !std::is_convertible<const deep::core::unexpected<U> &, E>::value &&
                   !std::is_convertible<deep::core::unexpected<U> &&, E>::value &&
                   !std::is_convertible<const deep::core::unexpected<U> &&, E>::value;
        }

        static constexpr bool must_be_explicit() noexcept {
            return converting_constructor_properties_impl::is_enabled() && !std::is_convertible<Q, E>::value;
        }

        static constexpr bool must_be_implicit() noexcept {
            return converting_constructor_properties_impl::is_enabled() && std::is_convertible<Q, E>::value;
        }
    };

    template <typename U>
    struct converting_move_constructor_properties : converting_constructor_properties_impl<U, U &&> {};

    template <typename U>
    struct converting_copy_constructor_properties : converting_constructor_properties_impl<U, const U &> {};

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected(unexpected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected(const unexpected &) = default;

    template <
        typename... Args,
        std::enable_if_t<std::is_constructible<E, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, Args &&...a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
        : value_(std::forward<Args>(a)...)
    {
    }

    template <
        typename U,
        typename... Args,
        std::enable_if_t<std::is_constructible<E, std::initializer_list<U> &, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&...a) noexcept(std::is_nothrow_constructible<E, std::initializer_list<U> &, Args...>::value)
        : value_(ilist, std::forward<Args>(a)...)
    {
    }

    template <
        typename G = E,
        std::enable_if_t<
            deep::core::conjunction<
                deep::core::negation<std::is_same<deep::core::remove_cvref_t<G>, deep::core::in_place_t>>,
                deep::core::negation<std::is_same<deep::core::remove_cvref_t<G>, unexpected>>,
                std::is_constructible<E, G>
            >::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(G &&e) noexcept(std::is_nothrow_constructible<E, G>::value)
        : value_(std::forward<G>(e))
    {
    }

    template <typename G, std::enable_if_t<unexpected::converting_move_constructor_properties<G>::must_be_implicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr unexpected(deep::core::unexpected<G> &&u) noexcept(std::is_nothrow_constructible<E, G &&>::value)
        : value_(std::move(u).value())
    {
    }

    template <typename G, std::enable_if_t<unexpected::converting_move_constructor_properties<G>::must_be_explicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::unexpected<G> &&u) noexcept(std::is_nothrow_constructible<E, G &&>::value)
        : value_(std::move(u).value())
    {
    }

    template <typename G, std::enable_if_t<unexpected::converting_copy_constructor_properties<G>::must_be_implicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr unexpected(const deep::core::unexpected<G> &u) noexcept(std::is_nothrow_constructible<E, const G &>::value)
        : value_(u.value())
    {
    }

    template <typename G, std::enable_if_t<unexpected::converting_copy_constructor_properties<G>::must_be_explicit(), int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(const deep::core::unexpected<G> &u) noexcept(std::is_nothrow_constructible<E, const G &>::value)
        : value_(u.value())
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void swap(unexpected &other) noexcept(deep::core::is_nothrow_swappable<E>::value)
    {
        using std::swap;
        swap(this->value_, other.value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &value() & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &value() const & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &&value() && noexcept {
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &&value() const && noexcept {
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected &operator=(unexpected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected &operator=(const unexpected &) = default;

    template <typename G = E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_assignable<E &, G &&>::value,
                                                          unexpected &
                                                      > operator=(deep::core::unexpected<G> &&u) noexcept(std::is_nothrow_assignable<E &, G &&>::value)
    {
        this->value_ = std::move(u).value();
        return *this;
    }

    template <typename G = E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_assignable<E &, const G &>::value,
                                                          unexpected &
                                                      > operator=(const deep::core::unexpected<G> &u) noexcept(std::is_nothrow_assignable<E &, const G &>::value)
    {
        this->value_ = u.value();
        return *this;
    }

private:
    E value_;
};

namespace detail {
namespace expected_impl {

template <typename T>
using type_can_be_used_as_value = deep::core::negation<
                                      deep::core::disjunction<
                                          std::is_reference<T>,
                                          std::is_function<deep::core::remove_cvref_t<T>>,
                                          std::is_same<deep::core::remove_cvref_t<T>, deep::core::in_place_t>,
                                          std::is_same<deep::core::remove_cvref_t<T>, deep::core::unexpect_t>,
                                          deep::core::is_specialization_of<deep::core::remove_cvref_t<T>, deep::core::unexpected>
                                      >
                                  >;

struct void_type {};
struct null_t {};

static_assert(std::is_trivially_default_constructible<deep::core::detail::expected_impl::void_type>::value &&
              std::is_trivially_copy_constructible<deep::core::detail::expected_impl::void_type>::value &&
              std::is_trivially_move_constructible<deep::core::detail::expected_impl::void_type>::value &&
              std::is_trivially_destructible<deep::core::detail::expected_impl::void_type>::value &&
              std::is_trivially_copy_assignable<deep::core::detail::expected_impl::void_type>::value &&
              std::is_trivially_move_assignable<deep::core::detail::expected_impl::void_type>::value, "The void_type is broken D:");

template <typename T>
using value_t = std::conditional_t<
                    std::is_void<T>::value,
                    deep::core::detail::expected_impl::void_type,
                    T
                >;

template <bool IsTriviallyDestructible, typename T, typename E>
class base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE base<true, T, E>
{
public:
    base() = delete;
    base(base &&) = delete;
    base(const base &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~base() = default;

    base &operator=(base &&) = delete;
    base &operator=(const base &) = delete;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit base(deep::core::detail::expected_impl::null_t) noexcept
        : null_(), index_(0)
    {
    }

    union {
        char null_;
        T value_;
        E error_;
    };
    unsigned char index_;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE base<false, T, E>
{
public:
    base() = delete;
    base(base &&) = delete;
    base(const base &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~base() noexcept {}

    base &operator=(base &&) = delete;
    base &operator=(const base &) = delete;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit base(deep::core::detail::expected_impl::null_t) noexcept
        : null_(), index_(0)
    {
    }

    union {
        char null_;
        T value_;
        E error_;
    };
    unsigned char index_;
};

template <typename T, typename E>
using base_t = deep::core::detail::expected_impl::base<std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value, T, E>;

template <bool IsTriviallyDestructible, typename T, typename E>
class destructor;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor<true, T, E> : public deep::core::detail::expected_impl::base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(const destructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(const destructor &) = default;

protected:
    constexpr void destruct() noexcept {
        this->index_ = 0;
    }
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor<false, T, E> : public deep::core::detail::expected_impl::base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(const destructor &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor() noexcept(std::is_nothrow_destructible<T>::value && std::is_nothrow_destructible<E>::value) {
        this->destruct();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(const destructor &) = default;

protected:
    constexpr void destruct() noexcept(std::is_nothrow_destructible<T>::value && std::is_nothrow_destructible<E>::value)
    {
        if(this->index_ == 1) {
            this->value_.~T();
        } else if(this->index_ == 2) {
            this->error_.~E();
        }

        this->index_ = 0;
    }
};

template <typename T, typename E>
using destructor_t = deep::core::detail::expected_impl::destructor<std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value, T, E>;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE constructor_t : public deep::core::detail::expected_impl::destructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::destructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t(constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t(const constructor_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~constructor_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t &operator=(constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t &operator=(const constructor_t &) = default;

protected:
    template <
        typename... Args,
        std::enable_if_t<std::is_constructible<T, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit constructor_t(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        this->construct_value(std::forward<Args>(a)...);
    }

    template <
        typename... Args,
        std::enable_if_t<std::is_constructible<E, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit constructor_t(deep::core::unexpect_t, Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        this->construct_error(std::forward<Args>(a)...);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_constructible<T, Args...>::value
                                                      > construct_value(Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
    {
        if(this->index_ != 0) {
            /* TODO: Show message when build in debug mode? */
        }

        new (&this->value_) T(std::forward<Args>(a)...);
        this->index_ = 1;
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_constructible<E, Args...>::value
                                                      > construct_error(Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
    {
        if(this->index_ != 0) {
            /* TODO: Show message when build in debug mode? */
        }

        new (&this->error_) E(std::forward<Args>(a)...);
        this->index_ = 2;
    }
};

template <bool ValueIsDefaultConstructible, typename T, typename E>
class default_constructor;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructor<true, T, E> : public deep::core::detail::expected_impl::constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr default_constructor() noexcept(std::is_nothrow_default_constructible<T>::value)
        : base_type(deep::core::in_place_t{})
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor(default_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor(const default_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~default_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor &operator=(default_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor &operator=(const default_constructor &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructor<false, T, E> : public deep::core::detail::expected_impl::constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor() = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor(default_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor(const default_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~default_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor &operator=(default_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructor &operator=(const default_constructor &) = default;
};

template <typename T, typename E>
using default_constructor_t = deep::core::detail::expected_impl::default_constructor<std::is_default_constructible<T>::value, T, E>;

template <bool IsMoveConstructible, typename T, typename E>
class move_constructor;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<true, T, E> : public deep::core::detail::expected_impl::default_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_constructor(move_constructor &&other) noexcept(std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_constructible<E>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.index_ == 1) {
            this->construct_value(std::move(other.value_));
        } else if(other.index_ == 2) {
            this->construct_error(std::move(other.error_));
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<false, T, E> : public deep::core::detail::expected_impl::default_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(move_constructor &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;
};

template <typename T, typename E>
using move_constructor_t = deep::core::detail::expected_impl::move_constructor<std::is_move_constructible<T>::value && std::is_move_constructible<E>::value, T, E>;

template <bool IsCopyConstructible, typename T, typename E>
class copy_constructor;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<true, T, E> : public deep::core::detail::expected_impl::move_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(copy_constructor &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_constructor(const copy_constructor &other) noexcept(std::is_nothrow_copy_constructible<T>::value && std::is_nothrow_copy_constructible<E>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.index_ == 1) {
            this->construct_value(other->value_);
        } else if(other.index_ == 2) {
            this->construct_error(other->error_);
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(const copy_constructor &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<false, T, E> : public deep::core::detail::expected_impl::move_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(const copy_constructor &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(const copy_constructor &) = default;
};

template <typename T, typename E>
using copy_constructor_t = deep::core::detail::expected_impl::copy_constructor<std::is_copy_constructible<T>::value && std::is_copy_constructible<E>::value, T, E>;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE assignment_t : public deep::core::detail::expected_impl::copy_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t(assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t(const assignment_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~assignment_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t &operator=(assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t &operator=(const assignment_t &) = default;

protected:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                            std::is_move_assignable<T>,
                                                            std::is_constructible<T, Args...>,
                                                            deep::core::disjunction<
                                                                std::is_nothrow_constructible<T, Args...>,
                                                                std::is_nothrow_move_constructible<T>,
                                                                std::is_nothrow_move_constructible<E>
                                                            >
                                                          >::value
                                                      > emplace_value(Args &&... a) noexcept(std::is_nothrow_move_assignable<T>::value && std::is_nothrow_constructible<T, Args...>::value)
    {
        if(this->index_ == 1) {
            this->value_ = T(std::forward<Args>(a)...);
        } else if(this->index_ == 2) {
            this->emplace_value_impl(std::forward<Args>(a)...);
        }
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              std::is_assignable<T &, U &&>,
                                                              std::is_constructible<T, U &&>,
                                                              deep::core::disjunction<
                                                                  std::is_nothrow_constructible<T, U &&>,
                                                                  std::is_nothrow_move_constructible<E>
                                                              >
                                                          >::value
                                                      > assign_value(U &&v) noexcept(deep::core::conjunction<
                                                                                         std::is_nothrow_assignable<T &, U &&>,
                                                                                         std::is_nothrow_constructible<T, U &&>,
                                                                                         std::is_nothrow_move_constructible<E>
                                                                                     >::value)
    {
        if(this->index_ == 1) {
            this->value_ = std::forward<U>(v);
        } else if(this->index_ == 2) {
            this->assign_value_impl(std::forward<U>(v));
        }
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              std::is_assignable<E &, U &&>,
                                                              std::is_constructible<E, U &&>,
                                                              deep::core::disjunction<
                                                                  std::is_nothrow_constructible<E, U &&>,
                                                                  std::is_nothrow_move_constructible<T>
                                                              >
                                                          >::value
                                                      > assign_error(U &&e) noexcept(deep::core::conjunction<
                                                                                         std::is_nothrow_assignable<E &, U &&>,
                                                                                         std::is_nothrow_constructible<E, U &&>,
                                                                                         std::is_nothrow_move_constructible<T>
                                                                                     >::value)
    {
        if(this->index_ == 1) {
            this->assign_error_impl(std::forward<U>(e));
        } else if(this->index_ == 2) {
            this->error_ = std::forward<U>(e);
        }
    }

private:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<std::is_nothrow_constructible<T, Args...>::value> emplace_value_impl(Args &&... a) noexcept
    {
        this->destruct();
        this->construct_value(std::forward<Args>(a)...);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          !std::is_nothrow_constructible<T, Args...>::value &&
                                                          std::is_nothrow_move_constructible<T>::value
                                                      > emplace_value_impl(Args &&... a)
    {
        T tmp(std::forward<Args>(a)...);

        this->destruct();
        this->construct_value(std::move(tmp));
    }

    /* TODO: constexpr when >= C++20 */
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                !std::is_nothrow_constructible<T, Args...>::value &&
                                                !std::is_nothrow_move_constructible<T>::value &&
                                                std::is_nothrow_move_constructible<E>::value
                                            > emplace_value_impl(Args &&... a)
    {
        E tmp(std::move(this->error_));

        this->destruct();

        try {
            this->construct_value(std::forward<Args>(a)...);
        } catch(...) {
            this->construct_error(std::move(tmp));
            throw;
        }
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<std::is_nothrow_constructible<T, U &&>::value> assign_value_impl(U &&v) noexcept
    {
        this->destruct();
        this->construct_value(std::forward<U>(v));
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          !std::is_nothrow_constructible<T, U &&>::value &&
                                                          std::is_nothrow_constructible<T, deep::core::remove_cvref_t<U> &&>::value
                                                      > assign_value_impl(U &&v)
    {
        deep::core::remove_cvref_t<U> tmp(std::forward<U>(v));

        this->destruct();
        this->construct_value(std::move(tmp));
    }

    /* TODO: constexpr when >= C++20 */
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                !std::is_nothrow_constructible<T, U &&>::value &&
                                                !std::is_nothrow_constructible<T, deep::core::remove_cvref_t<U> &&>::value &&
                                                std::is_nothrow_move_constructible<E>::value
                                            > assign_value_impl(U &&v)
    {
        E tmp(std::move(this->error_));

        this->destruct();

        try {
            this->construct_value(std::forward<U>(v));
        } catch(...) {
            this->construct_error(std::move(tmp));
            throw;
        }
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<std::is_nothrow_constructible<E, U &&>::value> assign_error_impl(U &&e) noexcept
    {
        this->destruct();
        this->construct_error(std::forward<U>(e));
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          !std::is_nothrow_constructible<E, U &&>::value &&
                                                          std::is_nothrow_constructible<E, deep::core::remove_cvref_t<U> &&>::value
                                                      > assign_error_impl(U &&e) noexcept
    {
        deep::core::remove_cvref_t<U> tmp(std::forward<U>(e));

        this->destruct();
        this->construct_error(std::move(tmp));
    }

    /* TODO: constexpr when >= C++20 */
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                !std::is_nothrow_constructible<E, U &&>::value &&
                                                !std::is_nothrow_constructible<E, deep::core::remove_cvref_t<U> &&>::value &&
                                                std::is_nothrow_move_constructible<T>::value
                                            > assign_error_impl(U &&e)
    {
        T tmp(std::move(this->value_));

        this->destruct();

        try {
            this->construct_error(std::forward<U>(e));
        } catch(...) {
            this->construct_value(std::move(tmp));
            throw;
        }
    }
};

template <bool EnableMoveAssignment, typename T, typename E>
class move_assign;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assign<true, T, E> : public deep::core::detail::expected_impl::assignment_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::assignment_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign(move_assign &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign(const move_assign &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assign() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_assign &operator=(move_assign &&other) noexcept(std::is_nothrow_move_constructible<T>::value &&
                                                                                                                 std::is_nothrow_move_constructible<E>::value &&
                                                                                                                 std::is_nothrow_move_assignable<T>::value &&
                                                                                                                 std::is_nothrow_move_assignable<E>::value)
    {
        if(other.index_ == 1) {
            this->assign_value(std::move(other.value_));
        } else if(other.index_ == 2) {
            this->assign_error(std::move(other.error_));
        }

        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign &operator=(const move_assign &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assign<false, T, E> : public deep::core::detail::expected_impl::assignment_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::assignment_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign(move_assign &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign(const move_assign &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assign() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign &operator=(move_assign &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign &operator=(const move_assign &) = default;
};

template <typename T, typename E>
using move_assign_t = deep::core::detail::expected_impl::move_assign<
                          deep::core::conjunction<
                              std::is_move_assignable<T>,
                              std::is_move_assignable<E>,
                              std::is_move_constructible<T>,
                              std::is_move_constructible<E>,
                              deep::core::disjunction<
                                  std::is_nothrow_move_constructible<T>,
                                  std::is_nothrow_move_constructible<E>
                              >
                          >::value,
                          T,
                          E
                      >;

template <bool EnableCopyAssignment, typename T, typename E>
class copy_assign;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assign<true, T, E> : public deep::core::detail::expected_impl::move_assign_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_assign_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign(copy_assign &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign(const copy_assign &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assign() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign &operator=(copy_assign &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_assign &operator=(const copy_assign &other) noexcept(std::is_nothrow_copy_assignable<T>::value &&
                                                                                                                      std::is_nothrow_copy_assignable<E>::value &&
                                                                                                                      std::is_nothrow_copy_constructible<T>::value &&
                                                                                                                      std::is_nothrow_copy_constructible<E>::value)
    {
        if(other.index_ == 1) {
            this->assign_value(other.value_);
        } else if(other.index_ == 2) {
            this->assign_error(other.error_);
        }

        return *this;
    }
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assign<false, T, E> : public deep::core::detail::expected_impl::move_assign_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_assign_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign(copy_assign &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign(const copy_assign &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assign() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign &operator=(copy_assign &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assign &operator=(const copy_assign &) = delete;
};

template <typename T, typename E>
using copy_assign_t = deep::core::detail::expected_impl::copy_assign<
                          deep::core::conjunction<
                              std::is_copy_assignable<T>,
                              std::is_copy_assignable<E>,
                              std::is_copy_constructible<T>,
                              std::is_copy_constructible<E>,
                              deep::core::disjunction<
                                  std::is_nothrow_move_constructible<T>,
                                  std::is_nothrow_move_constructible<E>
                              >
                          >::value,
                          T,
                          E
                      >;

template <bool EnableSwap, typename T, typename E>
class swap_impl; /* utilizando esse nome em vez de 'swap' somente para não confundir */

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE swap_impl<true, T, E> : public deep::core::detail::expected_impl::copy_assign_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_assign_t<T, E>;

    template <bool ValueIsNothrowMoveConstructible, bool ErrorIsNothrowMoveConstructible>
    struct complex_swap_tag {};

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl(swap_impl &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl(const swap_impl &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~swap_impl() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void swap(swap_impl &other) noexcept(deep::core::conjunction<
                                                                                                     deep::core::is_nothrow_swappable<T>,
                                                                                                     deep::core::is_nothrow_swappable<E>,
                                                                                                     std::is_nothrow_move_constructible<T>,
                                                                                                     std::is_nothrow_move_constructible<E>
                                                                                                 >::value)
    {
        using std::swap;

        if(this->index_ == 1 && other.index_ == 1) {
            swap(this->value_, other.value_);
        } else if(this->index_ == 1 && other.index_ == 2) {
            this->complex_swap(swap_impl::complex_swap_tag<
                                   std::is_nothrow_move_constructible<T>::value,
                                   std::is_nothrow_move_constructible<E>::value
                               >{}, other);
        } else if(this->index_ == 2 && other.index_ == 1) {
            other.swap(*this);
        } else if(this->index_ == 2 && other.index_ == 2) {
            swap(this->error_, other.error_);
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl &operator=(swap_impl &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl &operator=(const swap_impl &) = default;

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void complex_swap(swap_impl::complex_swap_tag<true, true>, swap_impl &other) noexcept
    {
        E tmp(std::move(other.error_));

        other.destruct();
        other.construct_value(std::move(this->value_));

        this->destruct();
        this->construct_error(std::move(tmp));
    }

    /* TODO: constexpr when >= C++20 */
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void complex_swap(swap_impl::complex_swap_tag<false, true>, swap_impl &other)
    {
        E tmp(std::move(other.error_));

        other.destruct();

        try {
            other.construct_value(std::move(this->value_));
        } catch(...) {
            other.construct_error(std::move(tmp));
            throw;
        }

        this->destruct();
        this->construct_error(std::move(tmp));
    }

    /* TODO: constexpr when >= C++20 */
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void complex_swap(swap_impl::complex_swap_tag<true, false>, swap_impl &other)
    {
        T tmp(std::move(this->value_));

        this->destruct();

        try {
            this->construct_error(std::move(other.error_));
        } catch(...) {
            this->construct_value(std::move(tmp));
            throw;
        }

        other.destruct();
        other.construct_value(std::move(tmp));
    }
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE swap_impl<false, T, E> : public deep::core::detail::expected_impl::copy_assign_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_assign_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl(swap_impl &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl(const swap_impl &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~swap_impl() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl &operator=(swap_impl &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl &operator=(const swap_impl &) = default;
};

template <typename T, typename E>
using swap_t = deep::core::detail::expected_impl::swap_impl<
                   deep::core::conjunction<
                       deep::core::is_swappable<T>,
                       deep::core::is_swappable<E>,
                       deep::core::disjunction<
                           std::is_move_constructible<T>,
                           std::is_move_constructible<E>
                       >
                   >::value,
                   T,
                   E
               >;

template <bool EnableValueObserverMembers, typename T, typename E>
class value_observer;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE value_observer<true, T, E> : public deep::core::detail::expected_impl::swap_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::swap_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer(value_observer &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer(const value_observer &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~value_observer() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value() const noexcept {
        return this->index_ == 1;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T *operator->() { return std::addressof(this->value_); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T *operator->() const { return std::addressof(this->value_); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &operator*() & { return this->value_; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &operator*() const & { return this->value_; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&operator*() && { return std::move(this->value_); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&operator*() const && { return std::move(this->value_); }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit operator bool() const noexcept {
        return this->has_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &value() &
    {
        //if(this->has_value())
        //    return this->value_;
        //
        ///* FIXME: throw? */
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &value() const &
    {
        //if(this->has_value())
        //    return this->value_;
        //
        ///* FIXME: throw? */
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&value() &&
    {
        //if(this->has_value())
        //    return std::move(this->value_);
        //
        ///* FIXME: throw? */
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&value() const &&
    {
        //if(this->has_value())
        //    return std::move(this->value_);
        //
        ///* FIXME: throw? */
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer &operator=(value_observer &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer &operator=(const value_observer &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE value_observer<false, T, E> : public deep::core::detail::expected_impl::swap_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::swap_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer(value_observer &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer(const value_observer &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~value_observer() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value() const noexcept {
        return this->index_ == 1;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit operator bool() const noexcept {
        return this->has_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer &operator=(value_observer &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer &operator=(const value_observer &) = default;
};

template <typename T, typename E>
using value_observer_t = deep::core::detail::expected_impl::value_observer<!std::is_same<T, deep::core::detail::expected_impl::void_type>::value, T, E>;

} /* expected_impl */
} /* detail */

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected : public deep::core::detail::expected_impl::value_observer_t<deep::core::detail::expected_impl::value_t<T>, E>
{
    static_assert(deep::core::detail::expected_impl::type_can_be_used_as_value<T>::value, "The type T cannot be used as a value type");
    static_assert(deep::core::detail::expected_impl::type_can_be_used_as_error<E>::value, "The type E cannot be used as an error type");

    using base_type = deep::core::detail::expected_impl::value_observer_t<deep::core::detail::expected_impl::value_t<T>, E>;

    template <typename U, typename G, typename UQ, typename GQ>
    struct converting_constructor_properties_impl {
        static constexpr bool is_enabled() noexcept {
            return deep::core::disjunction<
                       deep::core::conjunction<
                           std::is_void<T>,
                           std::is_void<U>
                       >,
                       deep::core::conjunction<
                           std::is_constructible<T, UQ>,
                           deep::core::negation<std::is_constructible<T, deep::core::expected<U, G> &>>,
                           deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G> &>>,
                           deep::core::negation<std::is_constructible<T, deep::core::expected<U, G> &&>>,
                           deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G> &&>>,
                           deep::core::negation<std::is_convertible<deep::core::expected<U, G> &, T>>,
                           deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &, T>>,
                           deep::core::negation<std::is_convertible<deep::core::expected<U, G> &&, T>>,
                           deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &&, T>>,
                           std::is_constructible<E, GQ>,
                           deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &>>,
                           deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &>>,
                           deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &&>>,
                           deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &&>>,
                           deep::core::negation<std::is_convertible<deep::core::expected<U, G> &, deep::core::unexpected<E>>>,
                           deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &, deep::core::unexpected<E>>>,
                           deep::core::negation<std::is_convertible<deep::core::expected<U, G> &&, deep::core::unexpected<E>>>,
                           deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &&, deep::core::unexpected<E>>>
                       >
                   >::value;
        }

        static constexpr bool must_be_explicit() noexcept {
            return converting_constructor_properties_impl::is_enabled() && deep::core::disjunction<
                                                                               deep::core::conjunction<
                                                                                   deep::core::negation<std::is_void<T>>,
                                                                                   deep::core::negation<std::is_void<U>>,
                                                                                   deep::core::negation<std::is_convertible<UQ, T>>
                                                                               >,
                                                                               deep::core::negation<std::is_convertible<GQ, E>>
                                                                           >::value;
        }

        static constexpr bool must_be_implicit() noexcept {
            return converting_constructor_properties_impl::is_enabled() && !converting_constructor_properties_impl::must_be_explicit();
        }
    };

    template <typename U, typename G>
    using converting_move_constructor_properties = expected::converting_constructor_properties_impl<U, G, std::add_rvalue_reference_t<U>, std::add_rvalue_reference_t<G>>;

    template <typename U, typename G>
    using converting_copy_constructor_properties = expected::converting_constructor_properties_impl<U, G, std::add_lvalue_reference_t<U>, std::add_lvalue_reference_t<G>>;

    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled() noexcept {
            return !std::is_void<T>::value &&
                   std::is_constructible<T, U &&>::value &&
                   !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
                   !std::is_same<deep::core::remove_cvref_t<U>, expected>::value &&
                   !std::is_same<deep::core::remove_cvref_t<U>, deep::core::unexpected<E>>::value;
        }

        static constexpr bool must_be_explicit() noexcept {
            return value_constructor_properties::is_enabled() && !std::is_convertible<U &&, T>::value;
        }

        static constexpr bool must_be_implicit() noexcept {
            return value_constructor_properties::is_enabled() && !value_constructor_properties::must_be_explicit();
        }
    };

public:
    using value_type = T;
    using error_type = E;
    using unexpected_type = deep::core::unexpected<E>;

    template <typename U>
    using rebind = deep::core::expected<U, E>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &other) = default;

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                deep::core::negation<std::is_void<T>>,
                deep::core::negation<std::is_void<U>>
            >::value && expected::converting_move_constructor_properties<U, G>::must_be_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::expected<U, G> &&other) noexcept(deep::core::conjunction<
                                                                                                                  std::is_nothrow_constructible<T, U &&>,
                                                                                                                  std::is_nothrow_constructible<E, G &&>
                                                                                                              >::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value(*std::move(other));
        else
            this->construct_error(std::move(other).error());
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                std::is_void<T>,
                std::is_void<U>
            >::value && expected::converting_move_constructor_properties<U, G>::must_be_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::expected<U, G> &&other) noexcept(std::is_nothrow_constructible<E, G &&>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value();
        else
            this->construct_error(std::move(other).error());
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                deep::core::negation<std::is_void<T>>,
                deep::core::negation<std::is_void<U>>
            >::value && expected::converting_move_constructor_properties<U, G>::must_be_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::expected<U, G> &&other) noexcept(deep::core::conjunction<
                                                                                                                           std::is_nothrow_constructible<T, U &&>,
                                                                                                                           std::is_nothrow_constructible<E, G &&>
                                                                                                                       >::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value(*std::move(other));
        else
            this->construct_error(std::move(other).error());
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                std::is_void<T>,
                std::is_void<U>
            >::value && expected::converting_move_constructor_properties<U, G>::must_be_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::expected<U, G> &&other) noexcept(std::is_nothrow_constructible<E, G &&>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value();
        else
            this->construct_error(std::move(other).error());
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                deep::core::negation<std::is_void<T>>,
                deep::core::negation<std::is_void<U>>
            >::value && expected::converting_copy_constructor_properties<U, G>::must_be_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::expected<U, G> &other) noexcept(deep::core::conjunction<
                                                                                                                       std::is_nothrow_constructible<T, const U &>,
                                                                                                                       std::is_nothrow_constructible<E, const G &>
                                                                                                                   >::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value(*other);
        else
            this->construct_error(other.error());
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                std::is_void<T>,
                std::is_void<U>
            >::value && expected::converting_copy_constructor_properties<U, G>::must_be_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::expected<U, G> &other) noexcept(std::is_nothrow_constructible<E, const G &>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value();
        else
            this->construct_error(other.error());
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                deep::core::negation<std::is_void<T>>,
                deep::core::negation<std::is_void<U>>
            >::value && expected::converting_copy_constructor_properties<U, G>::must_be_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(const deep::core::expected<U, G> &other) noexcept(deep::core::conjunction<
                                                                                                                                std::is_nothrow_constructible<T, const U &>,
                                                                                                                                std::is_nothrow_constructible<E, const G &>
                                                                                                                            >::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value(*other);
        else
            this->construct_error(other.error());
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            deep::core::conjunction<
                std::is_void<T>,
                std::is_void<U>
            >::value && expected::converting_copy_constructor_properties<U, G>::must_be_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(const deep::core::expected<U, G> &other) noexcept(std::is_nothrow_constructible<E, const G &>::value)
        : base_type(deep::core::detail::expected_impl::null_t{})
    {
        if(other.has_value())
            this->construct_value();
        else
            this->construct_error(other.error());
    }

    template <
        typename U = T,
        std::enable_if_t<
            expected::value_constructor_properties<U>::must_be_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(U &&v) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : expected(deep::core::in_place_t{}, std::forward<U>(v))
    {
    }

    template <
        typename U = T,
        std::enable_if_t<
            expected::value_constructor_properties<U>::must_be_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(U &&v) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : expected(deep::core::in_place_t{}, std::forward<U>(v))
    {
    }

    template <
        typename G = E,
        std::enable_if_t<
            std::is_constructible<E, G &&>::value && std::is_convertible<G &&, E>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::unexpected<G> &&u) noexcept(std::is_nothrow_constructible<E, G &&>::value)
        : expected(deep::core::unexpect_t{}, std::move(u).value())
    {
    }

    template <
        typename G = E,
        std::enable_if_t<
            std::is_constructible<E, G &&>::value && !std::is_convertible<G &&, E>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::unexpected<G> &&u) noexcept(std::is_nothrow_constructible<E, G &&>::value)
        : expected(deep::core::unexpect_t{}, std::move(u).value())
    {
    }

    template <
        typename G = E,
        std::enable_if_t<
            std::is_constructible<E, const G &>::value && std::is_convertible<const G &, E>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::unexpected<G> &u) noexcept(std::is_nothrow_constructible<E, const G &>::value)
        : expected(deep::core::unexpect_t{}, u.value())
    {
    }

    template <
        typename G = E,
        std::enable_if_t<
            std::is_constructible<E, const G &>::value && !std::is_convertible<const G &, E>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(const deep::core::unexpected<G> &u) noexcept(std::is_nothrow_constructible<E, const G &>::value)
        : expected(deep::core::unexpect_t{}, u.value())
    {
    }

    template <
        typename... Args,
        std::enable_if_t<
            std::is_constructible<T, Args...>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
        : base_type(deep::core::in_place_t{}, std::forward<Args>(a)...)
    {
    }

    template <
        typename U,
        typename... Args,
        std::enable_if_t<
            std::is_constructible<T, std::initializer_list<U> &, Args...>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a) noexcept(std::is_nothrow_constructible<
                                                                                                                                                             T,
                                                                                                                                                             std::initializer_list<U> &,
                                                                                                                                                             Args...
                                                                                                                                                         >::value)
        : base_type(deep::core::in_place_t{}, ilist, std::forward<Args>(a)...)
    {
    }

    template <
        typename... Args,
        std::enable_if_t<
            std::is_constructible<E, Args...>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::unexpect_t, Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
        : base_type(deep::core::unexpect_t{}, std::forward<Args>(a)...)
    {
    }

    template <
        typename U,
        typename... Args,
        std::enable_if_t<
            std::is_constructible<E, std::initializer_list<U> &, Args...>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::unexpect_t, std::initializer_list<U> ilist, Args &&... a) noexcept(std::is_nothrow_constructible<
                                                                                                                                                             E,
                                                                                                                                                             std::initializer_list<U> &,
                                                                                                                                                             Args...
                                                                                                                                                         >::value)
        : base_type(deep::core::unexpect_t{}, ilist, std::forward<Args>(a)...)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected() = default;

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_void<T>::value && (sizeof...(Args) == 0)
                                                      > emplace() noexcept
    {
        this->emplace_value();
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                            deep::core::negation<std::is_void<T>>,
                                                            std::is_move_assignable<T>,
                                                            std::is_constructible<T, Args...>
                                                          >::value,
                                                          std::add_lvalue_reference_t<T>
                                                      > emplace(Args &&... a) noexcept(deep::core::conjunction<
                                                                                           std::is_nothrow_move_assignable<T>,
                                                                                           std::is_nothrow_constructible<T, Args...>
                                                                                       >::value)
    {
        this->emplace_value(std::forward<Args>(a)...);
        return **this;
    }

    template <typename U, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              deep::core::negation<std::is_void<T>>,
                                                              std::is_move_assignable<T>,
                                                              std::is_constructible<T, std::initializer_list<U> &, Args...>
                                                          >::value,
                                                          std::add_lvalue_reference_t<T>
                                                      > emplace(std::initializer_list<U> ilist, Args &&... a) noexcept(deep::core::conjunction<
                                                                                                                           std::is_nothrow_move_assignable<T>,
                                                                                                                           std::is_nothrow_constructible<T, std::initializer_list<U> &, Args...>
                                                                                                                       >::value)
    {
        this->emplace_value(ilist, std::forward<Args>(a)...);
        return **this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &error() &
    {
        //if(!this->has_value())
        //    return this->error_;
        //
        ///* FIXME: throw? */
        return this->error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &error() const &
    {
        //if(!this->has_value())
        //    return this->error_;
        //
        ///* FIXME: throw? */
        return this->error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &&error() &&
    {
        //if(!this->has_value())
        //    return std::move(this->error_);
        //
        ///* FIXME: throw? */
        return std::move(this->error_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &&error() const &&
    {
        //if(!this->has_value())
        //    return std::move(this->error_);
        //
        ///* FIXME: throw? */
        return std::move(this->error_);
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_move_constructible<T>::value && std::is_convertible<U &&, T>::value,
                                                          T
                                                      > value_or(U &&v) && noexcept(std::is_nothrow_move_constructible<T>::value && deep::core::is_nothrow_convertible<U &&, T>::value)
    {
        if(this->has_value())
            return std::move(**this);

        return static_cast<T>(std::forward<U>(v));
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_copy_constructible<T>::value && std::is_convertible<U &&, T>::value,
                                                          T
                                                      > value_or(U &&v) const & noexcept(std::is_nothrow_copy_constructible<T>::value && deep::core::is_nothrow_convertible<U &&, T>::value)
    {
        if(this->has_value())
            return **this;

        return static_cast<T>(std::forward<U>(v));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;

    template <typename U = T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              deep::core::negation<std::is_void<T>>,
                                                              deep::core::negation<std::is_same<expected, deep::core::remove_cvref_t<U>>>,
                                                              deep::core::negation<std::is_same<deep::core::unexpected<E>, deep::core::remove_cvref_t<U>>>,
                                                              deep::core::negation<
                                                                  deep::core::conjunction<
                                                                      std::is_scalar<T>,
                                                                      std::is_same<T, std::decay_t<U>>
                                                                  >
                                                              >,
                                                              std::is_assignable<std::add_lvalue_reference_t<T>, U>,
                                                              std::is_constructible<T, U>,
                                                              deep::core::disjunction<
                                                                  std::is_nothrow_constructible<T, U>,
                                                                  std::is_nothrow_move_constructible<E>
                                                              >
                                                          >::value,
                                                          expected &
                                                      > operator=(U &&v) noexcept(deep::core::conjunction<
                                                                                      std::is_nothrow_assignable<std::add_lvalue_reference_t<T>, U>,
                                                                                      std::is_nothrow_constructible<T, U>,
                                                                                      std::is_nothrow_move_constructible<E>
                                                                                  >::value)
    {
        this->assign_value(std::forward<U>(v));
        return *this;
    }

    template <typename G = E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              std::is_assignable<E &, G &&>,
                                                              std::is_constructible<E, G &&>,
                                                              deep::core::disjunction<
                                                                  std::is_nothrow_constructible<E, G &&>,
                                                                  std::is_nothrow_move_constructible<T>
                                                              >
                                                          >::value,
                                                          expected &
                                                      > operator=(deep::core::unexpected<G> &&u) noexcept(deep::core::conjunction<
                                                                                                              std::is_nothrow_assignable<E &, G &&>,
                                                                                                              std::is_nothrow_constructible<E, G &&>,
                                                                                                              std::is_nothrow_move_constructible<T>
                                                                                                          >::value)
    {
        this->assign_error(std::move(u).value());
        return *this;
    }

    template <typename G = E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              std::is_assignable<E &, const G &>,
                                                              std::is_constructible<E, const G &>,
                                                              deep::core::disjunction<
                                                                  std::is_nothrow_constructible<E, const G &>,
                                                                  std::is_nothrow_move_constructible<T>
                                                              >
                                                          >::value,
                                                          expected &
                                                      > operator=(const deep::core::unexpected<G> &u) noexcept(deep::core::conjunction<
                                                                                                                   std::is_nothrow_assignable<E &, const G &>,
                                                                                                                   std::is_nothrow_constructible<E, const G &>,
                                                                                                                   std::is_nothrow_move_constructible<T>
                                                                                                               >::value)
    {
        this->assign_error(u.value());
        return *this;
    }
};

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto make_unexpected(T &&v) noexcept(std::is_nothrow_move_constructible<deep::core::remove_cvref_t<T>>::value)
{
    return deep::core::unexpected<deep::core::remove_cvref_t<T>>(std::forward<T>(v));
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_EXPECTED_HPP_INCLUDED */
