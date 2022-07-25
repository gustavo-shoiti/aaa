#ifndef DEEP_CORE_EXPECTED_HPP_INCLUDED
#define DEEP_CORE_EXPECTED_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/functional.hpp"
#include "deep/core/scope_guard.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"

#include <exception>
#include <initializer_list>
#include <new>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

struct unexpect_t {
    explicit unexpect_t() = default;
};

template <typename E> class unexpected;
template <typename T, typename E> class expected;
template <typename E> class bad_expected_access;

namespace detail {
namespace expected_impl {

template <typename T, typename> struct delay_evaluation : T {};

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

template <typename T, typename... Args>
static constexpr inline std::enable_if_t<
                            std::is_void<
                                deep::core::void_t<decltype(::new (std::declval<void *>()) T(std::declval<Args>()...))>
                            >::value,
                            T *
                        > construct_at(T *p, Args &&... a)
{
    return ::new (const_cast<void *>(static_cast<const volatile void *>(p))) T(std::forward<Args>(a)...);
}

template <typename T>
static constexpr inline std::enable_if_t<!std::is_array<T>::value> destroy_at(T *p) noexcept
{
    p->~T();
}

template <typename T>
static constexpr inline std::enable_if_t<std::is_array<T>::value> destroy_at(T *p) noexcept
{
    for(auto &e : *p)
        deep::core::detail::expected_impl::destroy_at(std::addressof(e));
}

} /* expected_impl */
} /* detail */

template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE unexpected
{
    static_assert(deep::core::detail::expected_impl::type_can_be_used_as_error<E>::value, "The type E cannot be used as an error type");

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
        typename Err = E,
        std::enable_if_t<
            deep::core::conjunction<
                deep::core::negation<std::is_same<deep::core::remove_cvref_t<Err>, deep::core::in_place_t>>,
                deep::core::negation<std::is_same<deep::core::remove_cvref_t<Err>, unexpected>>,
                std::is_constructible<E, Err>
            >::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(Err &&e) noexcept(std::is_nothrow_constructible<E, Err>::value)
        : value_(std::forward<Err>(e))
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

    /* FIXME: é possível suportar o friend void swap() sem 'requires'??? */

    template <typename E2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr bool operator==(const unexpected &x, const unexpected<E2> &y) {
        return x.value_ == y.value();
    }

private:
    E value_;
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASS bad_expected_access<void> : public std::exception
{
public:
    const char *what() const noexcept override;

protected:
    bad_expected_access() noexcept;
    bad_expected_access(bad_expected_access &&);
    bad_expected_access(const bad_expected_access &);
    ~bad_expected_access() override;

    bad_expected_access &operator=(bad_expected_access &&);
    bad_expected_access &operator=(const bad_expected_access &);
};

template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE bad_expected_access : public deep::core::bad_expected_access<void>
{
public:
    explicit bad_expected_access(E e) noexcept(std::is_nothrow_move_constructible<E>::value)
        : e_(std::move(e))
    {
    }

    E &error() & noexcept { return this->e_; }
    const E &error() const & noexcept { return this->e_; }
    E &&error() && noexcept { return std::move(this->e_); }
    const E &&error() const && noexcept { return std::move(this->e_); }

private:
    E e_;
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
struct copy_construct_t {};
struct move_construct_t {};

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

template <typename T, typename U, typename... Args>
static inline std::enable_if_t<
                  std::is_nothrow_constructible<T, Args...>::value
              > reinit_expected(T &new_value, U &old_value, Args &&... a) noexcept(std::is_nothrow_destructible<U>::value)
{
    deep::core::detail::expected_impl::destroy_at(std::addressof(old_value));
    deep::core::detail::expected_impl::construct_at(std::addressof(new_value), std::forward<Args>(a)...);
}

template <typename T, typename U, typename... Args>
static inline std::enable_if_t<
                  !std::is_nothrow_constructible<T, Args...>::value && std::is_nothrow_move_constructible<T>::value
              > reinit_expected(T &new_value, U &old_value, Args &&... a)
{
    T tmp(std::forward<Args>(a)...);

    deep::core::detail::expected_impl::destroy_at(std::addressof(old_value));
    deep::core::detail::expected_impl::construct_at(std::addressof(new_value), std::move(tmp));
}

template <typename T, typename U, typename... Args>
static inline std::enable_if_t<
                  !std::is_nothrow_constructible<T, Args...>::value && !std::is_nothrow_move_constructible<T>::value
              > reinit_expected(T &new_value, U &old_value, Args &&... a)
{
    U tmp(std::move(old_value));

    deep::core::detail::expected_impl::destroy_at(std::addressof(old_value));

    bool succeeded = false;
    auto guard = deep::core::make_scope_guard([&]() {
        if(!succeeded)
            deep::core::detail::expected_impl::construct_at(std::addressof(old_value), std::move(tmp));
    });

    deep::core::detail::expected_impl::construct_at(std::addressof(new_value), std::forward<Args>(a)...);
    succeeded = true;
}

/*
* Este tipo serve somente para manter compatibilidade binária com a remoção do index 0
* enquanto permite considerar que o atributo é um bool
*/
class DEEPBASE_CORE_VISIBILITY_HIDDEN index_type
{
public:
    explicit constexpr index_type(bool has_value) noexcept
        : v_(has_value ? 1 : 2)
    {
    }

    constexpr index_type(index_type &&) noexcept = default;
    constexpr index_type(const index_type &) noexcept = default;
    ~index_type() noexcept = default;

    explicit constexpr operator bool() const noexcept {
        return this->v_ == 1;
    }

    constexpr index_type &operator=(bool has_value) noexcept {
        this->v_ = has_value ? 1 : 2;
        return *this;
    }

    constexpr index_type &operator=(index_type &&) noexcept = default;
    constexpr index_type &operator=(const index_type &) noexcept = default;

private:
    constexpr friend bool operator==(const index_type &a, const index_type &b) noexcept {
        return a.v_ == b.v_;
    }

    constexpr friend bool operator!=(const index_type &a, const index_type &b) noexcept {
        return a.v_ != b.v_;
    }

    unsigned char v_;
};

template <bool IsTriviallyDestructible, typename T, typename E>
class base;

#define DEEPBASE_CORE_EXPECTED_DEFINE_BASE(_m_IsTrivial, _m_DestructorBody) \
    template <typename T, typename E> \
    class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE base<_m_IsTrivial, T, E> \
    { \
    public: \
        base() = delete; \
        DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS base(base &&) = default; \
        DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS base(const base &) = default; \
        DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~base() _m_DestructorBody \
     \
        base &operator=(base &&) = delete; \
        base &operator=(const base &) = delete; \
     \
    protected: \
        template <bool B, typename U, typename G> \
        friend class deep::core::detail::expected_impl::base; \
     \
        template <bool B, typename U, typename G> \
        DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit base(deep::core::detail::expected_impl::move_construct_t, \
                                                                        deep::core::detail::expected_impl::base<B, U, G> &&other) noexcept(deep::core::conjunction< \
                                                                                                                                               std::is_nothrow_constructible<T, U &&>, \
                                                                                                                                               std::is_nothrow_constructible<E, G &&> \
                                                                                                                                           >::value) \
            : has_value_(other.has_value_) \
        { \
            if(other.has_value_) \
                deep::core::detail::expected_impl::construct_at(std::addressof(this->value_), std::move(other.value_)); \
            else \
                deep::core::detail::expected_impl::construct_at(std::addressof(this->error_), std::move(other.error_)); \
        } \
     \
        template <bool B, typename U, typename G> \
        DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit base(deep::core::detail::expected_impl::copy_construct_t, \
                                                                        const deep::core::detail::expected_impl::base<B, U, G> &other) noexcept(deep::core::conjunction< \
                                                                                                                                                    std::is_nothrow_constructible<T, const U &>, \
                                                                                                                                                    std::is_nothrow_constructible<E, const G &> \
                                                                                                                                                >::value) \
            : has_value_(other.has_value_) \
        { \
            if(other.has_value_) \
                deep::core::detail::expected_impl::construct_at(std::addressof(this->value_), other.value_); \
            else \
                deep::core::detail::expected_impl::construct_at(std::addressof(this->error_), other.error_); \
        } \
     \
        template < \
            typename... Args, \
            std::enable_if_t<std::is_constructible<T, Args...>::value, int> = 0 \
        > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit base(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value) \
            : value_(std::forward<Args>(a)...), \
              has_value_(true) \
        { \
        } \
     \
        template < \
            typename... Args, \
            std::enable_if_t<std::is_constructible<E, Args...>::value, int> = 0 \
        > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit base(deep::core::unexpect_t, Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value) \
            : error_(std::forward<Args>(a)...), \
              has_value_(false) \
        { \
        } \
     \
        DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void destruct_impl() noexcept(deep::core::conjunction< \
                                                                                        std::is_nothrow_destructible<T>, \
                                                                                        std::is_nothrow_destructible<E> \
                                                                                    >::value) \
        { \
            if(this->has_value_) \
                deep::core::detail::expected_impl::destroy_at(std::addressof(this->value_)); \
            else \
                deep::core::detail::expected_impl::destroy_at(std::addressof(this->error_)); \
        } \
     \
        union { \
            T value_; \
            E error_; \
        }; \
        deep::core::detail::expected_impl::index_type has_value_; \
    }

DEEPBASE_CORE_EXPECTED_DEFINE_BASE(true, = default;);
DEEPBASE_CORE_EXPECTED_DEFINE_BASE(false, {});

#undef DEEPBASE_CORE_EXPECTED_DEFINE_BASE

template <typename T, typename E>
using base_t = deep::core::detail::expected_impl::base<
                   std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value,
                   T,
                   E
               >;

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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor() noexcept(deep::core::conjunction<
                                                                             std::is_nothrow_destructible<T>,
                                                                             std::is_nothrow_destructible<E>
                                                                         >::value)
    {
        this->destruct_impl();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(const destructor &) = default;
};

template <typename T, typename E>
using destructor_t = deep::core::detail::expected_impl::destructor<std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value, T, E>;

template <bool ValueIsDefaultConstructible, typename T, typename E>
class default_constructor;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructor<true, T, E> : public deep::core::detail::expected_impl::destructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::destructor_t<T, E>;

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
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructor<false, T, E> : public deep::core::detail::expected_impl::destructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::destructor_t<T, E>;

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

template <bool IsMoveConstructible, bool IsTriviallyMoveConstructible, typename T, typename E>
class move_constructor;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<true, false, T, E> : public deep::core::detail::expected_impl::default_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_constructor(move_constructor &&other) noexcept(deep::core::conjunction<
                                                                                                                    std::is_nothrow_move_constructible<T>,
                                                                                                                    std::is_nothrow_move_constructible<E>
                                                                                                                >::value)
        : base_type(deep::core::detail::expected_impl::move_construct_t{}, std::move(other))
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<true, true, T, E> : public deep::core::detail::expected_impl::default_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<false, false, T, E> : public deep::core::detail::expected_impl::default_constructor_t<T, E>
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
using move_constructor_t = deep::core::detail::expected_impl::move_constructor<
                               std::is_move_constructible<T>::value && std::is_move_constructible<E>::value,
                               std::is_trivially_move_constructible<T>::value && std::is_trivially_move_constructible<E>::value,
                               T,
                               E
                           >;

template <bool IsCopyConstructible, bool IsTriviallyCopyConstructible, typename T, typename E>
class copy_constructor;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<true, false, T, E> : public deep::core::detail::expected_impl::move_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(copy_constructor &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_constructor(const copy_constructor &other) noexcept(deep::core::conjunction<
                                                                                                                         std::is_nothrow_copy_constructible<T>,
                                                                                                                         std::is_nothrow_copy_constructible<E>
                                                                                                                     >::value)
        : base_type(deep::core::detail::expected_impl::copy_construct_t{}, other)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(const copy_constructor &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<true, true, T, E> : public deep::core::detail::expected_impl::move_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(const copy_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(const copy_constructor &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<false, false, T, E> : public deep::core::detail::expected_impl::move_constructor_t<T, E>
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
using copy_constructor_t = deep::core::detail::expected_impl::copy_constructor<
                               std::is_copy_constructible<T>::value && std::is_copy_constructible<E>::value,
                               std::is_trivially_copy_constructible<T>::value && std::is_trivially_copy_constructible<E>::value,
                               T,
                               E
                           >;

template <bool EnableMoveAssignment, typename T, typename E>
class move_assign;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assign<true, T, E> : public deep::core::detail::expected_impl::copy_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_constructor_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign(move_assign &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign(const move_assign &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assign() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_assign &operator=(move_assign &&other) noexcept(deep::core::conjunction<
                                                                                                                     std::is_nothrow_move_constructible<T>,
                                                                                                                     std::is_nothrow_move_constructible<E>,
                                                                                                                     std::is_nothrow_move_assignable<T>,
                                                                                                                     std::is_nothrow_move_assignable<E>
                                                                                                                 >::value)
    {
        if(this->has_value_ && other.has_value_) {
            this->value_ = std::move(other.value_);
        } else if(this->has_value_) {
            deep::core::detail::expected_impl::reinit_expected(this->error_, this->value_, std::move(other.error_));
        } else if(other.has_value_) {
            deep::core::detail::expected_impl::reinit_expected(this->value_, this->error_, std::move(other.value_));
        } else {
            this->error_ = std::move(other.error_);
        }

        this->has_value_ = other.has_value_;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assign &operator=(const move_assign &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assign<false, T, E> : public deep::core::detail::expected_impl::copy_constructor_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_constructor_t<T, E>;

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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_assign &operator=(const copy_assign &other)
    {
        if(this->has_value_ && other.has_value_) {
            this->value_ = other.value_;
        } else if(this->has_value_) {
            deep::core::detail::expected_impl::reinit_expected(this->error_, this->value_, other.error_);
        } else if(other.has_value_) {
            deep::core::detail::expected_impl::reinit_expected(this->value_, this->error_, other.value_);
        } else {
            this->error_ = other.error_;
        }

        this->has_value_ = other.has_value_;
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

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl(swap_impl &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl(const swap_impl &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~swap_impl() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void swap(swap_impl &other) noexcept(deep::core::conjunction<
                                                                                                     std::is_nothrow_move_constructible<T>,
                                                                                                     std::is_nothrow_move_constructible<E>,
                                                                                                     deep::core::is_nothrow_swappable<T>,
                                                                                                     deep::core::is_nothrow_swappable<E>
                                                                                                 >::value)
    {
        if(this->has_value_ && other.has_value_) {
            using std::swap;
            swap(this->value_, other.value_);
        } else if(this->has_value_) {
            this->complex_swap<T, E>(other);
            this->has_value_ = false;
            other.has_value_ = true;
        } else if(other.has_value_) {
            other.swap(*this);
        } else {
            using std::swap;
            swap(this->error_, other.error_);
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl &operator=(swap_impl &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_impl &operator=(const swap_impl &) = default;

private:
    template <typename U, typename G>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_nothrow_move_constructible<G>::value
                                                      > complex_swap(swap_impl &other)
    {
        E tmp(std::move(other.error_));

        deep::core::detail::expected_impl::destroy_at(std::addressof(other.error_));

        bool succeeded = false;
        auto guard = deep::core::make_scope_guard([&]() {
            if(!succeeded)
                deep::core::detail::expected_impl::construct_at(std::addressof(other.error_), std::move(tmp));
        });

        deep::core::detail::expected_impl::construct_at(std::addressof(other.value_), std::move(this->value_));
        deep::core::detail::expected_impl::destroy_at(std::addressof(this->value_));
        deep::core::detail::expected_impl::construct_at(std::addressof(this->error_), std::move(tmp));

        succeeded = true;
    }

    template <typename U, typename G>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          !std::is_nothrow_move_constructible<G>::value
                                                      > complex_swap(swap_impl &other)
    {
        T tmp(std::move(this->value_));

        deep::core::detail::expected_impl::destroy_at(std::addressof(this->value_));

        bool succeeded = false;
        auto guard = deep::core::make_scope_guard([&]() {
            if(!succeeded)
                deep::core::detail::expected_impl::construct_at(std::addressof(this->value_), std::move(tmp));
        });

        deep::core::detail::expected_impl::construct_at(std::addressof(this->error_), std::move(other.error_));
        deep::core::detail::expected_impl::destroy_at(std::addressof(other.error_));
        deep::core::detail::expected_impl::construct_at(std::addressof(other.value_), std::move(tmp));

        succeeded = true;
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
                       deep::core::conjunction<
                           std::is_move_constructible<T>,
                           std::is_move_constructible<E>
                       >,
                       deep::core::disjunction<
                           std::is_nothrow_move_constructible<T>,
                           std::is_nothrow_move_constructible<E>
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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &value() & {
        if(this->has_value_)
            return this->value_;

        throw deep::core::bad_expected_access<E>(this->error_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &value() const & {
        if(this->has_value_)
            return this->value_;

        throw deep::core::bad_expected_access<E>(this->error_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&value() && {
        if(this->has_value_)
            return std::move(this->value_);

        throw deep::core::bad_expected_access<E>(std::move(this->error_));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&value() const && {
        if(this->has_value_)
            return std::move(this->value_);

        throw deep::core::bad_expected_access<E>(std::move(this->error_));
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr T value_or(U &&v) && {
        return this->has_value_ ? std::move(this->value_) : static_cast<T>(std::forward<U>(v));
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr T value_or(U &&v) const & {
        return this->has_value_ ? this->value_ : static_cast<T>(std::forward<U>(v));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T *operator->() noexcept { return std::addressof(this->value_); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T *operator->() const noexcept { return std::addressof(this->value_); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &operator*() & noexcept { return this->value_; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &operator*() const & noexcept { return this->value_; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&operator*() && noexcept { return std::move(this->value_); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&operator*() const && noexcept { return std::move(this->value_); }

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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void value() && {
        if(!this->has_value_)
            throw deep::core::bad_expected_access<E>(std::move(this->error_));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void value() const & {
        if(!this->has_value_)
            throw deep::core::bad_expected_access<E>(this->error_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void operator*() const noexcept {}

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer &operator=(value_observer &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS value_observer &operator=(const value_observer &) = default;
};

template <typename T, typename E>
using value_observer_t = deep::core::detail::expected_impl::value_observer<!std::is_same<T, deep::core::detail::expected_impl::void_type>::value, T, E>;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_observer_t : public deep::core::detail::expected_impl::value_observer_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::value_observer_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_observer_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_observer_t(error_observer_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_observer_t(const error_observer_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~error_observer_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &error() & noexcept {
        return this->error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &error() const & noexcept {
        return this->error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &&error() && noexcept {
        return this->error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &&error() const && noexcept {
        return this->error_;
    }

    template <typename G = E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr E error_or(G &&e) &&
    {
        static_assert(std::is_move_constructible<E>::value && std::is_convertible<G ,E>::value, "");

        if(this->has_value_)
            return std::forward<G>(e);

        return std::move(this->error_);
    }

    template <typename G = E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr E error_or(G &&e) const &
    {
        static_assert(std::is_copy_constructible<E>::value && std::is_convertible<G ,E>::value, "");

        if(this->has_value_)
            return std::forward<G>(e);

        return this->error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_observer_t &operator=(error_observer_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_observer_t &operator=(const error_observer_t &) = default;
};

/* based on http://wg21.link/p2505r4 */
template <bool TypeIsVoid, typename T, typename E>
class monadic_operations;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE monadic_operations<false, T, E> : public deep::core::detail::expected_impl::error_observer_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::error_observer_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations(monadic_operations &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations(const monadic_operations &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~monadic_operations() = default;

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->value())>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f), this->value());

        return U(deep::core::unexpect_t{}, this->error());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) const &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->value())>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f), this->value());

        return U(deep::core::unexpect_t{}, this->error());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->value()))>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f), std::move(this->value()));

        return U(deep::core::unexpect_t{}, std::move(this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) const &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->value()))>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f), std::move(this->value()));

        return U(deep::core::unexpect_t{}, std::move(this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G(deep::core::in_place_t{}, this->value());

        return deep::core::invoke(std::forward<F>(f), this->error());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) const &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G(deep::core::in_place_t{}, this->value());

        return deep::core::invoke(std::forward<F>(f), this->error());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G(deep::core::in_place_t{}, std::move(this->value()));

        return deep::core::invoke(std::forward<F>(f), std::move(this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) const &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G(deep::core::in_place_t{}, std::move(this->value()));

        return deep::core::invoke(std::forward<F>(f), std::move(this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->value())>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::expected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F, decltype(this->value())>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, this->error());

        return monadic_operations::transform_impl<U>(std::forward<F>(f), this->value());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) const &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->value())>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::expected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F, decltype(this->value())>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, this->error());

        return monadic_operations::transform_impl<U>(std::forward<F>(f), this->value());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->value()))>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::expected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F, decltype(std::move(this->value()))>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, std::move(this->error()));

        return monadic_operations::transform_impl<U>(std::forward<F>(f), std::move(this->value()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) const &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->value()))>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::expected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F, decltype(std::move(this->value()))>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, std::move(this->error()));

        return monadic_operations::transform_impl<U>(std::forward<F>(f), std::move(this->value()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(std::is_object<G>::value && !std::is_array<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(this->error())>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>(deep::core::in_place_t{}, this->value());

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) const &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(std::is_object<G>::value && !std::is_array<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(this->error())>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>(deep::core::in_place_t{}, this->value());

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(std::is_object<G>::value && !std::is_array<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>(deep::core::in_place_t{}, std::move(this->value()));

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), std::move(this->error())));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<T>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) const &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(std::is_object<G>::value && !std::is_array<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>(deep::core::in_place_t{}, std::move(this->value()));

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), std::move(this->error())));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations &operator=(monadic_operations &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations &operator=(const monadic_operations &) = default;

private:
    template <typename U, typename F, typename V>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static std::enable_if_t<
                                                         std::is_void<U>::value,
                                                         deep::core::expected<U, E>
                                                     > transform_impl(F &&f, V &&v)
    {
        deep::core::invoke(std::forward<F>(f), std::forward<V>(v));
        return {};
    }

    template <typename U, typename F, typename V>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static std::enable_if_t<
                                                         !std::is_void<U>::value,
                                                         deep::core::expected<U, E>
                                                     > transform_impl(F &&f, V &&v)
    {
        return deep::core::expected<U, E>(deep::core::in_place_t{}, deep::core::invoke(std::forward<F>(f), std::forward<V>(v)));
    }
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE monadic_operations<true, T, E> : public deep::core::detail::expected_impl::error_observer_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::error_observer_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations(monadic_operations &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations(const monadic_operations &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~monadic_operations() = default;

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f));

        return U(deep::core::unexpect_t{}, this->error());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) const &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f));

        return U(deep::core::unexpect_t{}, this->error());
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f));

        return U(deep::core::unexpect_t{}, std::move(this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto and_then(F &&f) const &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::is_specialization_of<U, deep::core::expected>::value, "");
        static_assert(std::is_same<typename U::error_type, E>::value, "");

        if(this->has_value_)
            return deep::core::invoke(std::forward<F>(f));

        return U(deep::core::unexpect_t{}, std::move(this->error()));
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G();

        return deep::core::invoke(std::forward<F>(f), this->error());
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) const &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G();

        return deep::core::invoke(std::forward<F>(f), this->error());
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G();

        return deep::core::invoke(std::forward<F>(f), std::move(this->error()));
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto or_else(F &&f) const &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(deep::core::is_specialization_of<G, deep::core::expected>::value, "");
        static_assert(std::is_same<deep::core::detail::expected_impl::value_t<typename G::value_type>, T>::value, "");

        if(this->has_value_)
            return G();

        return deep::core::invoke(std::forward<F>(f), std::move(this->error()));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::unexpected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, this->error());

        return monadic_operations::transform_impl<U>(std::forward<F>(f));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_copy_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) const &
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::unexpected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, this->error());

        return monadic_operations::transform_impl<U>(std::forward<F>(f));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::unexpected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, std::move(this->error()));

        return monadic_operations::transform_impl<U>(std::forward<F>(f));
    }

    template <
        typename F,
        typename deep::core::detail::expected_impl::delay_evaluation<
                     std::enable_if<std::is_move_constructible<E>::value, int>,
                     F
                 >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform(F &&f) const &&
    {
        using U = deep::core::remove_cvref_t<deep::core::invoke_result_t<F>>;

        static_assert(deep::core::disjunction<
                          std::is_void<U>,
                          deep::core::conjunction<
                              std::is_object<U>,
                              deep::core::negation<std::is_array<U>>,
                              deep::core::negation<std::is_same<U, deep::core::in_place_t>>,
                              deep::core::negation<std::is_same<U, deep::core::unexpect_t>>,
                              deep::core::negation<deep::core::is_specialization_of<U, deep::core::unexpected>>,
                              std::is_constructible<U, deep::core::invoke_result_t<F>>
                          >
                      >::value, "");

        if(!this->has_value_)
            return deep::core::expected<U, E>(deep::core::unexpect_t{}, std::move(this->error()));

        return monadic_operations::transform_impl<U>(std::forward<F>(f));
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(!std::is_array<G>::value && std::is_object<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(this->error())>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>();

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), this->error()));
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) const &
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(this->error())>>;

        static_assert(!std::is_array<G>::value && std::is_object<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(this->error())>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>();

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), this->error()));
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(!std::is_array<G>::value && std::is_object<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>();

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), std::move(this->error())));
    }

    template <typename F>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto transform_error(F &&f) const &&
    {
        using G = deep::core::remove_cvref_t<deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>;

        static_assert(!std::is_array<G>::value && std::is_object<G>::value, "");
        static_assert(!std::is_same<G, deep::core::in_place_t>::value, "");
        static_assert(!std::is_same<G, deep::core::unexpect_t>::value, "");
        static_assert(!deep::core::is_specialization_of<G, deep::core::unexpected>::value, "");
        static_assert(std::is_constructible<G, deep::core::invoke_result_t<F, decltype(std::move(this->error()))>>::value, "");

        if(this->has_value_)
            return deep::core::expected<T, G>();

        return deep::core::expected<T, G>(deep::core::unexpect_t{}, deep::core::invoke(std::forward<F>(f), std::move(this->error())));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations &operator=(monadic_operations &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS monadic_operations &operator=(const monadic_operations &) = default;

private:
    template <typename U, typename F>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static std::enable_if_t<
                                                         !std::is_void<U>::value,
                                                         deep::core::expected<U, E>
                                                     > transform_impl(F &&f)
    {
        return deep::core::expected<U, E>(deep::core::in_place_t{}, deep::core::invoke(std::forward<F>(f)));
    }

    template <typename U, typename F>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static std::enable_if_t<
                                                         std::is_void<U>::value,
                                                         deep::core::expected<U, E>
                                                     > transform_impl(F &&f)
    {
        deep::core::invoke(std::forward<F>(f));
        return {};
    }
};

template <typename T, typename E>
using monadic_operations_t = deep::core::detail::expected_impl::monadic_operations<
                                 std::is_same<T, deep::core::detail::expected_impl::void_type>::value,
                                 T,
                                 E
                             >;

template <typename T, typename E, typename U, typename G, typename UF, typename GF, bool TIsVoid = std::is_void<T>::value>
struct non_void_converting_constructor_properties;

template <typename T, typename E, typename U, typename G, typename UF, typename GF>
struct non_void_converting_constructor_properties<T, E, U, G, UF, GF, true> {
    static constexpr bool is_enabled() noexcept { return false; }
    static constexpr bool is_explicit() noexcept { return false; }
    static constexpr bool is_implicit() noexcept { return false; }
    static constexpr bool is_noexcept() noexcept { return false; }
};

template <typename T, typename E, typename U, typename G, typename UF, typename GF>
struct non_void_converting_constructor_properties<T, E, U, G, UF, GF, false> {
    static constexpr bool is_enabled() noexcept {
        return deep::core::conjunction<
                   std::is_constructible<T, UF>,
                   std::is_constructible<E, GF>,
                   deep::core::negation<std::is_constructible<T, deep::core::expected<U, G> &>>,
                   deep::core::negation<std::is_constructible<T, deep::core::expected<U, G>>>,
                   deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G> &>>,
                   deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G>>>,
                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &, T>>,
                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &&, T>>,
                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &, T>>,
                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &&, T>>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &>>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G>>>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &>>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G>>>
               >::value;
    }

    static constexpr bool is_explicit() noexcept {
        return non_void_converting_constructor_properties::is_enabled() && (!std::is_convertible<UF, T>::value || !std::is_convertible<GF, E>::value);
    }

    static constexpr bool is_implicit() noexcept {
        return non_void_converting_constructor_properties::is_enabled() && !non_void_converting_constructor_properties::is_explicit();
    }

    static constexpr UF &&forward_value(std::remove_reference_t<UF> &v) noexcept {
        return static_cast<UF &&>(v);
    }

    static constexpr GF &&forward_error(std::remove_reference_t<GF> &v) noexcept {
        return static_cast<GF &&>(v);
    }

    static constexpr bool is_noexcept() noexcept {
        return std::is_nothrow_constructible<T, UF &&>::value && std::is_nothrow_constructible<E, GF &&>::value;
    }
};

template <typename T, typename E, typename U, typename G, typename GF, bool TIsVoid = std::is_void<T>::value>
struct void_converting_constructor_properties;

template <typename T, typename E, typename U, typename G, typename GF>
struct void_converting_constructor_properties<T, E, U, G, GF, false> {
    static constexpr bool is_enabled() noexcept { return false; }
    static constexpr bool is_explicit() noexcept { return false; }
    static constexpr bool is_implicit() noexcept { return false; }
    static constexpr bool is_noexcept() noexcept { return false; }
};

template <typename T, typename E, typename U, typename G, typename GF>
struct void_converting_constructor_properties<T, E, U, G, GF, true> {
    static constexpr bool is_enabled() noexcept {
        return deep::core::conjunction<
                   std::is_void<U>,
                   std::is_convertible<E, GF>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &>>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G>>>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &>>,
                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G>>>
               >::value;
    }

    static constexpr bool is_explicit() noexcept {
        return void_converting_constructor_properties::is_enabled() && !std::is_convertible<GF, E>::value;
    }

    static constexpr bool is_implicit() noexcept {
        return void_converting_constructor_properties::is_enabled() && !void_converting_constructor_properties::is_explicit();
    }

    static constexpr GF &&forward_error(std::remove_reference_t<GF> &v) noexcept {
        return static_cast<GF &&>(v);
    }

    static constexpr bool is_noexcept() noexcept {
        return std::is_nothrow_constructible<E, GF &&>::value;
    }
};

template <typename T, typename E, typename U, bool TIsVoid = std::is_void<T>::value>
struct value_constructor_properties_impl;

template <typename T, typename E, typename U>
struct value_constructor_properties_impl<T, E, U, true> {
    static constexpr bool is_enabled() noexcept { return false; }
    static constexpr bool is_explicit() noexcept { return false; }
    static constexpr bool is_implicit() noexcept { return false; }
};

template <typename T, typename E, typename U>
struct value_constructor_properties_impl<T, E, U, false> {
    static constexpr bool is_enabled() noexcept {
        using UF = deep::core::remove_cvref_t<U>;
        return deep::core::conjunction<
                   deep::core::negation<std::is_same<UF, deep::core::in_place_t>>,
                   deep::core::negation<std::is_same<deep::core::expected<T, E>, UF>>,
                   deep::core::negation<deep::core::is_specialization_of<UF, deep::core::unexpected>>,
                   std::is_constructible<T, U>
               >::value;
    }

    static constexpr bool is_explicit() noexcept {
        return value_constructor_properties_impl::is_enabled() && !std::is_convertible<U, T>::value;
    }

    static constexpr bool is_implicit() noexcept {
        return value_constructor_properties_impl::is_enabled() && !value_constructor_properties_impl::is_explicit();
    }
};

template <typename E, typename G, typename GF>
struct unexpected_converting_constructor_properties_impl {
    static constexpr bool is_enabled() noexcept {
        return std::is_constructible<E, GF>::value;
    }

    static constexpr bool is_explicit() noexcept {
        return unexpected_converting_constructor_properties_impl::is_enabled() && !std::is_convertible<GF, E>::value;
    }

    static constexpr bool is_implicit() noexcept {
        return unexpected_converting_constructor_properties_impl::is_enabled() && !unexpected_converting_constructor_properties_impl::is_explicit();
    }

    static constexpr GF &&forward(std::remove_reference_t<GF> &v) noexcept {
        return static_cast<GF &&>(v);
    }

    static constexpr bool is_noexcept() noexcept {
        return std::is_nothrow_constructible<E, GF &&>::value;
    }
};

} /* expected_impl */
} /* detail */

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected : public deep::core::detail::expected_impl::monadic_operations_t<deep::core::detail::expected_impl::value_t<T>, E>
{
    static_assert(deep::core::detail::expected_impl::type_can_be_used_as_value<T>::value, "The type T cannot be used as a value type");
    static_assert(deep::core::detail::expected_impl::type_can_be_used_as_error<E>::value, "The type E cannot be used as an error type");

    using base_type = deep::core::detail::expected_impl::monadic_operations_t<deep::core::detail::expected_impl::value_t<T>, E>;

    template <typename U, typename G>
    using non_void_converting_move_constructor_properties = deep::core::detail::expected_impl::non_void_converting_constructor_properties<
                                                                T, E, U, G, U, G
                                                            >;

    template <typename U, typename G>
    using non_void_converting_copy_constructor_properties = deep::core::detail::expected_impl::non_void_converting_constructor_properties<
                                                                T, E, U, G, const U &, const G &
                                                            >;

    template <typename U, typename G>
    using void_converting_move_constructor_properties = deep::core::detail::expected_impl::void_converting_constructor_properties<
                                                            T, E, U, G, G
                                                        >;

    template <typename U, typename G>
    using void_converting_copy_constructor_properties = deep::core::detail::expected_impl::void_converting_constructor_properties<
                                                            T, E, U, G, const G &
                                                        >;

    template <typename U>
    using value_constructor_properties = deep::core::detail::expected_impl::value_constructor_properties_impl<T, E, U>;

    template <typename G>
    using unexpected_converting_move_constructor_properties = deep::core::detail::expected_impl::unexpected_converting_constructor_properties_impl<
                                                                  E, G, G
                                                              >;

    template <typename G>
    using unexpected_converting_copy_constructor_properties = deep::core::detail::expected_impl::unexpected_converting_constructor_properties_impl<
                                                                  E, G, const G &
                                                              >;

public:
    using value_type = T;
    using error_type = E;
    using unexpected_type = deep::core::unexpected<E>;

    template <typename U>
    using rebind = deep::core::expected<U, expected::error_type>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &other) = default;

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::non_void_converting_move_constructor_properties<U, G>::is_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::expected<U, G> &&other) noexcept(expected::non_void_converting_move_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::move_construct_t{}, std::move(other))
    {
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::non_void_converting_move_constructor_properties<U, G>::is_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::expected<U, G> &&other) noexcept(expected::non_void_converting_move_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::move_construct_t{}, std::move(other))
    {
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::non_void_converting_copy_constructor_properties<U, G>::is_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::expected<U, G> &other) noexcept(expected::non_void_converting_copy_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::copy_construct_t{}, other)
    {
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::non_void_converting_copy_constructor_properties<U, G>::is_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(const deep::core::expected<U, G> &other) noexcept(expected::non_void_converting_copy_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::copy_construct_t{}, other)
    {
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::void_converting_move_constructor_properties<U, G>::is_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::expected<U, G> &&other) noexcept(expected::void_converting_move_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::move_construct_t{}, std::move(other))
    {
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::void_converting_move_constructor_properties<U, G>::is_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::expected<U, G> &&other) noexcept(expected::void_converting_move_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::move_construct_t{}, std::move(other))
    {
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::void_converting_copy_constructor_properties<U, G>::is_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::expected<U, G> &other) noexcept(expected::void_converting_copy_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::copy_construct_t{}, other)
    {
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<
            expected::void_converting_copy_constructor_properties<U, G>::is_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(const deep::core::expected<U, G> &other) noexcept(expected::void_converting_copy_constructor_properties<U, G>::is_noexcept())
        : base_type(deep::core::detail::expected_impl::copy_construct_t{}, other)
    {
    }

    template <
        typename U = T,
        std::enable_if_t<
            expected::value_constructor_properties<U>::is_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(U &&v) noexcept(std::is_nothrow_constructible<T, U>::value)
        : base_type(deep::core::in_place_t{}, std::forward<U>(v))
    {
    }

    template <
        typename U = T,
        std::enable_if_t<
            expected::value_constructor_properties<U>::is_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(U &&v) noexcept(std::is_nothrow_constructible<T, U>::value)
        : base_type(deep::core::in_place_t{}, std::forward<U>(v))
    {
    }

    template <
        typename G,
        std::enable_if_t<
            expected::unexpected_converting_move_constructor_properties<G>::is_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::unexpected<G> &&e) noexcept(expected::unexpected_converting_move_constructor_properties<G>::is_noexcept())
        : base_type(deep::core::unexpect_t{}, expected::unexpected_converting_move_constructor_properties<G>::forward(e.value()))
    {
    }

    template <
        typename G,
        std::enable_if_t<
            expected::unexpected_converting_move_constructor_properties<G>::is_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(deep::core::unexpected<G> &&e) noexcept(expected::unexpected_converting_move_constructor_properties<G>::is_noexcept())
        : base_type(deep::core::unexpect_t{}, expected::unexpected_converting_move_constructor_properties<G>::forward(e.value()))
    {
    }

    template <
        typename G,
        std::enable_if_t<
            expected::unexpected_converting_copy_constructor_properties<G>::is_implicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::unexpected<G> &e) noexcept(expected::unexpected_converting_copy_constructor_properties<G>::is_noexcept())
        : base_type(deep::core::unexpect_t{}, expected::unexpected_converting_copy_constructor_properties<G>::forward(e.value()))
    {
    }

    template <
        typename G,
        std::enable_if_t<
            expected::unexpected_converting_copy_constructor_properties<G>::is_explicit(),
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit expected(const deep::core::unexpected<G> &e) noexcept(expected::unexpected_converting_copy_constructor_properties<G>::is_noexcept())
        : base_type(deep::core::unexpect_t{}, expected::unexpected_converting_copy_constructor_properties<G>::forward(e.value()))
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
                                                          std::is_nothrow_constructible<T, Args...>::value || (std::is_void<T>::value && (sizeof...(Args) == 0)),
                                                          std::add_lvalue_reference<T>
                                                      > emplace(Args &&... a) noexcept
    {
        if(this->has_value_) {
            deep::core::detail::expected_impl::destroy_at(std::addressof(this->value_));
        } else {
            deep::core::detail::expected_impl::destroy_at(std::addressof(this->error_));
            this->has_value_ = true;
        }

        return *deep::core::detail::expected_impl::construct_at(std::addressof(this->value_), std::forward<Args>(a)...);
    }

    template <typename U, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_nothrow_constructible<T, std::initializer_list<U> &, Args...>::value,
                                                          std::add_lvalue_reference<T>
                                                      > emplace(std::initializer_list<U> il, Args &&... a) noexcept
    {
        if(this->has_value_) {
            deep::core::detail::expected_impl::destroy_at(std::addressof(this->value_));
        } else {
            deep::core::detail::expected_impl::destroy_at(std::addressof(this->error_));
            this->has_value_ = true;
        }

        return *deep::core::detail::expected_impl::construct_at(std::addressof(this->value_), il, std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value() const noexcept {
        return static_cast<bool>(this->has_value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;

    template <typename U = T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              deep::core::negation<std::is_same<expected, deep::core::remove_cvref_t<U>>>,
                                                              deep::core::negation<deep::core::is_specialization_of<deep::core::remove_cvref_t<U>, deep::core::unexpected>>,
                                                              std::is_constructible<T, U>,
                                                              std::is_assignable<std::add_lvalue_reference<T>, U>,
                                                              deep::core::disjunction<
                                                                  std::is_nothrow_constructible<T, U>,
                                                                  std::is_nothrow_move_constructible<T>,
                                                                  std::is_nothrow_move_constructible<E>
                                                              >
                                                          >::value,
                                                          expected &
                                                      > operator=(U &&v)
    {
        if(this->has_value_) {
            this->value_ = std::forward<U>(v);
        } else {
            deep::core::detail::expected_impl::reinit_expected(this->value_, this->error_, std::forward<U>(v));
            this->has_value_ = true;
        }

        return *this;
    }

    template <typename G>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              std::is_constructible<E, G>,
                                                              std::is_assignable<E &, G>,
                                                              deep::core::disjunction<
                                                                  std::is_void<T>,
                                                                  std::is_nothrow_constructible<E, G>,
                                                                  std::is_nothrow_move_constructible<T>,
                                                                  std::is_nothrow_move_constructible<E>
                                                              >
                                                          >::value,
                                                          expected &
                                                      > operator=(deep::core::unexpected<G> &&e)
    {
        if(this->has_value_) {
            deep::core::detail::expected_impl::reinit_expected(this->error_, this->value_, std::move(e.value()));
            this->has_value_ = false;
        } else {
            this->error_ = std::move(e.value());
        }

        return *this;
    }

    template <typename G>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::conjunction<
                                                              std::is_constructible<E, const G &>,
                                                              std::is_assignable<E &, const G &>,
                                                              deep::core::disjunction<
                                                                  std::is_nothrow_constructible<E, const G &>,
                                                                  std::is_nothrow_move_constructible<T>,
                                                                  std::is_nothrow_move_constructible<E>
                                                              >
                                                          >::value,
                                                          expected &
                                                      > operator=(const deep::core::unexpected<G> &e)
    {
        if(this->has_value_) {
            deep::core::detail::expected_impl::reinit_expected(this->error_, this->value_, e.value());
            this->has_value_ = false;
        } else {
            this->error_ = e.value();
        }

        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit operator bool() const noexcept {
        return this->has_value();
    }

private:
    DEEPBASE_CORE_VISIBILITY_HIDDEN friend inline void swap(expected &a, expected &b) noexcept(noexcept(a.swap(b))) {
        a.swap(b);
    }

    template <typename T2, typename E2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr inline std::enable_if_t<
                                                                          !std::is_void<T>::value && !std::is_void<T2>::value,
                                                                          bool
                                                                      > operator==(const expected &x, const deep::core::expected<T2, E2> &y)
    {
        if(x.has_value() != y.has_value())
            return false;

        if(x.has_value())
            return *x == *y;

        return x.error() == y.error();
    }

    template <typename T2, typename E2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr inline std::enable_if_t<
                                                                          std::is_void<T>::value && std::is_void<T2>::value,
                                                                          bool
                                                                      > operator==(const expected &x, const deep::core::expected<T2, E2> &y)
    {
        if(x.has_value() != y.has_value())
            return false;

        return x.has_value() || static_cast<bool>(x.error() == y.error());
    }

    template <typename T2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr inline std::enable_if_t<
                                                                          !std::is_void<T>::value && !std::is_void<T2>::value,
                                                                          bool
                                                                      > operator==(const expected &x, const T2 &v)
    {
        return x.has_value() && static_cast<bool>(*x == v);
    }

    template <typename E2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr inline bool operator==(const expected &x, const deep::core::unexpected<E2> &e) {
        return !x.has_value() && static_cast<bool>(x.error() == e.value());
    }

    template <typename T2, typename E2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr inline std::enable_if_t<
                                                                          std::is_void<
                                                                              deep::core::void_t<
                                                                                  decltype(std::declval<const expected &>() == std::declval<const deep::core::expected<T2, E2> &>())
                                                                              >
                                                                          >::value,
                                                                          bool
                                                                      > operator!=(const expected &x, const deep::core::expected<T2, E2> &y)
    {
        return !(x == y);
    }

    template <typename T2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr inline std::enable_if_t<
                                                                          std::is_void<
                                                                              deep::core::void_t<
                                                                                  decltype(std::declval<const expected &>() == std::declval<const T2 &>())
                                                                              >
                                                                          >::value,
                                                                          bool
                                                                      > operator!=(const expected &x, const T2 &v)
    {
        return !(x == v);
    }

    template <typename E2>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE friend constexpr inline std::enable_if_t<
                                                                          std::is_void<
                                                                              deep::core::void_t<
                                                                                  decltype(std::declval<const expected &>() == std::declval<const deep::core::unexpected<E2> &>())
                                                                              >
                                                                          >::value,
                                                                          bool
                                                                      > operator!=(const expected &x, const deep::core::unexpected<E2> &e)
    {
        return !(x == e);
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
