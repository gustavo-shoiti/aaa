#ifndef DEEP_CORE_PROPAGATECONST_HPP_INCLUDED
#define DEEP_CORE_PROPAGATECONST_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename T> class propagate_const;

namespace detail {

template <typename T>
struct is_propagate_const_impl : std::false_type {};

template <typename T>
struct is_propagate_const_impl<deep::core::propagate_const<T>> : std::true_type {};

template <typename T>
struct is_propagate_const : deep::core::detail::is_propagate_const_impl<std::remove_cv_t<T>> {};

} /* detail */

template <typename T> constexpr T &get_underlying(deep::core::propagate_const<T> &p) noexcept;
template <typename T> constexpr const T &get_underlying(const deep::core::propagate_const<T> &p) noexcept;

/* [library fundamentals v3]: std::experimental::propagate_const (http://wg21.link/n4840) */
template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE propagate_const
{
    static_assert(!std::is_array<T>::value, "T shall not be an array type");
    static_assert(!std::is_reference<T>::value, "T shall not be a reference type");
    static_assert(!std::is_pointer<T>::value || !std::is_function<std::remove_pointer_t<T>>::value, "T shall not be a pointer to function type");
    static_assert(!std::is_pointer<T>::value || !std::is_void<std::remove_pointer_t<T>>::value, "T shall not be a pointer to (possibly cv-qualified) void");

    using element_type_ref = decltype(*std::declval<T &>());

    static_assert(std::is_lvalue_reference<propagate_const::element_type_ref>::value, "The T's operator* shall return an lvalue reference");

public:
    using element_type = std::remove_reference_t<propagate_const::element_type_ref>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr propagate_const() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr propagate_const(propagate_const &&) = default;
    propagate_const(const propagate_const &) = delete;

    template <
        typename U,
        std::enable_if_t<
            std::is_constructible<T, U &&>::value && !std::is_convertible<U &&, T>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr propagate_const(deep::core::propagate_const<U> &&other) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : ptr_(std::move(deep::core::get_underlying(other)))
    {
    }

    template <
        typename U,
        std::enable_if_t<
            std::is_constructible<T, U &&>::value && std::is_convertible<U &&, T>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr propagate_const(deep::core::propagate_const<U> &&other) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : ptr_(std::move(deep::core::get_underlying(other)))
    {
    }

    template <
        typename U,
        std::enable_if_t<
            std::is_constructible<T, U &&>::value && !deep::core::detail::is_propagate_const<std::decay_t<U>>::value && !std::is_convertible<U &&, T>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr propagate_const(U &&u) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : ptr_(std::forward<U>(u))
    {
    }

    template <
        typename U,
        std::enable_if_t<
            std::is_constructible<T, U &&>::value && !deep::core::detail::is_propagate_const<std::decay_t<U>>::value && std::is_convertible<U &&, T>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr propagate_const(U &&u) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : ptr_(std::forward<U>(u))
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void swap(propagate_const &other) noexcept(deep::core::is_nothrow_swappable<T>::value) {
        using std::swap;

        swap(this->ptr_, other.ptr_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr propagate_const &operator=(propagate_const &&) = default;
    propagate_const &operator=(const propagate_const &) = delete;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS explicit constexpr operator bool() const noexcept(noexcept(static_cast<bool>(std::declval<const T &>()))) {
        return static_cast<bool>(this->ptr_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr propagate_const::element_type *operator->() noexcept(noexcept(std::declval<propagate_const &>().get())) {
        return this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const propagate_const::element_type *operator->() const noexcept(noexcept(std::declval<const propagate_const &>().get())) {
        return this->get();
    }

    template <
        typename U = T,
        std::enable_if_t<
            std::is_pointer<U>::value || std::is_convertible<U, propagate_const::element_type *>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr operator propagate_const::element_type *() noexcept(noexcept(std::declval<propagate_const &>().get())) {
        return this->get();
    }

    template <
        typename U = T,
        std::enable_if_t<
            std::is_pointer<U>::value || std::is_convertible<U, const propagate_const::element_type *>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr operator const propagate_const::element_type *() const noexcept(noexcept(std::declval<const propagate_const &>().get())) {
        return this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr propagate_const::element_type &operator*() noexcept(noexcept(*std::declval<propagate_const &>().get())) {
        return *this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const propagate_const::element_type &operator*() const noexcept(noexcept(*std::declval<const propagate_const &>().get())) {
        return *this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr propagate_const::element_type *get() noexcept(noexcept(propagate_const::get_pointer(std::declval<T &>()))) {
        return propagate_const::get_pointer(this->ptr_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const propagate_const::element_type *get() const noexcept(noexcept(propagate_const::get_pointer(std::declval<const T &>()))) {
        return propagate_const::get_pointer(this->ptr_);
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          std::is_convertible<U &&, T>::value,
                                                          propagate_const &
                                                      > operator=(deep::core::propagate_const<U> &&other) noexcept(std::is_nothrow_assignable<T &, U &&>::value)
    {
        this->ptr_ = std::move(deep::core::get_underlying(other));
        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          !deep::core::detail::is_propagate_const<std::decay_t<U>>::value && std::is_convertible<U &&, T>::value,
                                                          propagate_const &
                                                      > operator=(U &&u) noexcept(std::is_nothrow_assignable<T &, U &&>::value)
    {
        this->ptr_ = std::forward<U>(u);
        return *this;
    }

private:
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static constexpr propagate_const::element_type *get_pointer(U *p) noexcept {
        return p;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static constexpr const propagate_const::element_type *get_pointer(const U *p) noexcept {
        return p;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static constexpr propagate_const::element_type *get_pointer(U &p) noexcept(noexcept(static_cast<propagate_const::element_type *>(p.get()))) {
        return p.get();
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static constexpr const propagate_const::element_type *get_pointer(const U &p) noexcept(noexcept(static_cast<const propagate_const::element_type *>(p.get()))) {
        return p.get();
    }

    template <typename U>
    friend constexpr U &get_underlying(deep::core::propagate_const<U> &p) noexcept;

    template <typename U>
    friend constexpr const U &get_underlying(const deep::core::propagate_const<U> &p) noexcept;

    T ptr_;
};

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr T &get_underlying(deep::core::propagate_const<T> &p) noexcept
{
    return p.ptr_;
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr const T &get_underlying(const deep::core::propagate_const<T> &p) noexcept
{
    return p.ptr_;
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr void swap(deep::core::propagate_const<T> &a, deep::core::propagate_const<T> &b) noexcept(noexcept(a.swap(b)))
{
    a.swap(b);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator==(const deep::core::propagate_const<T> &p, std::nullptr_t) noexcept(noexcept(deep::core::get_underlying(p) == nullptr))
{
    return deep::core::get_underlying(p) == nullptr;
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator==(std::nullptr_t, const deep::core::propagate_const<T> &p) noexcept(noexcept(nullptr == deep::core::get_underlying(p)))
{
    return nullptr == deep::core::get_underlying(p);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator!=(const deep::core::propagate_const<T> &p, std::nullptr_t) noexcept(noexcept(deep::core::get_underlying(p) != nullptr))
{
    return deep::core::get_underlying(p) != nullptr;
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator!=(std::nullptr_t, const deep::core::propagate_const<T> &p) noexcept(noexcept(nullptr != deep::core::get_underlying(p)))
{
    return nullptr != deep::core::get_underlying(p);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator==(const deep::core::propagate_const<T> &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) == deep::core::get_underlying(rhs)))
{
    return deep::core::get_underlying(lhs) == deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator!=(const deep::core::propagate_const<T> &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) != deep::core::get_underlying(rhs)))
{
    return deep::core::get_underlying(lhs) != deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<(const deep::core::propagate_const<T> &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) < deep::core::get_underlying(rhs)))
{
    return deep::core::get_underlying(lhs) < deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>(const deep::core::propagate_const<T> &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) > deep::core::get_underlying(rhs)))
{
    return deep::core::get_underlying(lhs) > deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<=(const deep::core::propagate_const<T> &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) <= deep::core::get_underlying(rhs)))
{
    return deep::core::get_underlying(lhs) <= deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>=(const deep::core::propagate_const<T> &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) >= deep::core::get_underlying(rhs)))
{
    return deep::core::get_underlying(lhs) >= deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator==(const deep::core::propagate_const<T> &lhs, const U &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) == rhs))
{
    return deep::core::get_underlying(lhs) == rhs;
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator!=(const deep::core::propagate_const<T> &lhs, const U &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) != rhs))
{
    return deep::core::get_underlying(lhs) != rhs;
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<(const deep::core::propagate_const<T> &lhs, const U &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) < rhs))
{
    return deep::core::get_underlying(lhs) < rhs;
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>(const deep::core::propagate_const<T> &lhs, const U &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) > rhs))
{
    return deep::core::get_underlying(lhs) > rhs;
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<=(const deep::core::propagate_const<T> &lhs, const U &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) <= rhs))
{
    return deep::core::get_underlying(lhs) <= rhs;
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>=(const deep::core::propagate_const<T> &lhs, const U &rhs) noexcept(noexcept(deep::core::get_underlying(lhs) >= rhs))
{
    return deep::core::get_underlying(lhs) >= rhs;
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator==(const T &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(lhs == deep::core::get_underlying(rhs)))
{
    return lhs == deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator!=(const T &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(lhs != deep::core::get_underlying(rhs)))
{
    return lhs != deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<(const T &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(lhs < deep::core::get_underlying(rhs)))
{
    return lhs < deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>(const T &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(lhs > deep::core::get_underlying(rhs)))
{
    return lhs > deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<=(const T &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(lhs <= deep::core::get_underlying(rhs)))
{
    return lhs <= deep::core::get_underlying(rhs);
}

template <typename T, typename U>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>=(const T &lhs, const deep::core::propagate_const<U> &rhs) noexcept(noexcept(lhs >= deep::core::get_underlying(rhs)))
{
    return lhs >= deep::core::get_underlying(rhs);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_PROPAGATECONST_HPP_INCLUDED */
