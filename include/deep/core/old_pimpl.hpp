#ifndef DEEP_CORE_OLDPIMPL_HPP_INCLUDED
#define DEEP_CORE_OLDPIMPL_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"

#include <new>
#include <utility>
#include <type_traits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace pimpl {
namespace detail {

template <std::size_t Alignment, std::size_t Size>
union container_data_with_ptr {
    void *ptr_;
    alignas(Alignment) unsigned char storage_[Size];
};

template <std::size_t Alignment, std::size_t Size>
union container_data_without_ptr {
    alignas(Alignment) unsigned char storage_[Size];
};

template <std::size_t Size, std::size_t Alignment>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE container_impl
{
private:
    template <typename T>
    struct must_allocate_dynamically : std::integral_constant<bool, (sizeof(T) > Size || alignof(T) > Alignment)> {};

public:
    template <typename T, typename Data, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<!must_allocate_dynamically<T>::value> construct(Data &data, Args &&... a) noexcept (std::is_nothrow_constructible<T, Args&&...>::value)
    {
        new (static_cast<void *>(data.storage_)) T(std::forward<Args>(a)...);
    }

    template <typename T, typename Data, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<must_allocate_dynamically<T>::value> construct(Data &data, Args &&... a)
    {
        data.ptr_ = new T(std::forward<Args>(a)...);
    }

    template <typename T, typename Data>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<!must_allocate_dynamically<T>::value> destruct(Data &data) noexcept(std::is_nothrow_destructible<T>::value)
    {
        /*
        * Em todas as versões anteriores à 7.1 do GCC testadas ocorre o erro abaixo caso este código
        * esteja em uma linha só:
        *
        * ...../deep/core/pimpl.hpp:53:9: error: dereferencing type-punned pointer will break strict-aliasing rules [-Werror=strict-aliasing]
        *          reinterpret_cast<T *>(&data.storage_)->~T();
        *          ^
        */
        T *p = reinterpret_cast<T *>(data.storage_);
        p->~T();
    }

    template <typename T, typename Data>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<must_allocate_dynamically<T>::value> destruct(Data &data) noexcept(std::is_nothrow_destructible<T>::value)
    {
        delete reinterpret_cast<T *>(data.ptr_);
        data.ptr_ = nullptr;
    }

    template <typename T, typename Data>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<!must_allocate_dynamically<T>::value, T *> get_pointer(Data &data) noexcept {
        return reinterpret_cast<T *>(data.storage_);
    }

    template <typename T, typename Data>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<!must_allocate_dynamically<T>::value, const T *> get_pointer(const Data &data) noexcept {
        return reinterpret_cast<const T *>(data.storage_);
    }

    template <typename T, typename Data>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<must_allocate_dynamically<T>::value, T *> get_pointer(Data &data) noexcept {
        return reinterpret_cast<T *>(data.ptr_);
    }

    template <typename T, typename Data>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<must_allocate_dynamically<T>::value, const T *> get_pointer(const Data &data) noexcept {
        return reinterpret_cast<const T *>(data.ptr_);
    }
};

} /* detail */

template <typename T, std::size_t Size = sizeof(void *), std::size_t Alignment = alignof(void *), bool AllowDynamicAllocation = true>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE container
{
    using impl_type = deep::core::pimpl::detail::container_impl<Size, Alignment>;
    using data_type = std::conditional_t<
                          AllowDynamicAllocation,
                          deep::core::pimpl::detail::container_data_with_ptr<Alignment, Size>,
                          deep::core::pimpl::detail::container_data_without_ptr<Alignment, Size>
                      >;

    static_assert(!AllowDynamicAllocation || sizeof(void *) <= Size, "The specified size must be at least the same size of void *");
    static_assert(!AllowDynamicAllocation || alignof(void *) <= Alignment, "The specified alignment must be at least the same alignment of void *");

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS container() noexcept(noexcept(impl_type::template construct<T>(std::declval<container::data_type &>()))) {
        impl_type::template construct<T>(this->data_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS container(container &&other) noexcept(noexcept(impl_type::template construct<T>(std::declval<container::data_type &>(), std::move(*other)))) {
        impl_type::template construct<T>(this->data_, std::move(*other));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS container(const container &other) noexcept(noexcept(impl_type::template construct<T>(std::declval<container::data_type &>(), *other))) {
        impl_type::template construct<T>(this->data_, *other);
    }

    template <typename U,
              typename = std::enable_if_t<
                  std::is_same<
                      std::decay_t<U>,
                      T
                  >::value &&
                  std::is_constructible<T, U &&>::value
              >
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE container(U &&u) noexcept(noexcept(impl_type::template construct<T>(std::declval<container::data_type &>(), std::forward<U>(u))))
    {
        impl_type::template construct<T>(this->data_, std::forward<U>(u));
    }

    template <typename... Args, typename = std::enable_if_t<std::is_constructible<T, Args &&...>::value>>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE container(deep::core::in_place_t, Args &&... a) noexcept(noexcept(impl_type::template construct<T>(std::declval<container::data_type &>(), std::forward<Args>(a)...)))
    {
        impl_type::template construct<T>(this->data_, std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~container() {
        impl_type::template destruct<T>(this->data_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS container &operator=(container &&other) noexcept(std::is_nothrow_move_assignable<T>::value) {
        *impl_type::template get_pointer<T>(this->data_) = std::move(*impl_type::template get_pointer<T>(other.data_));
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS container &operator=(const container &other) noexcept(std::is_nothrow_copy_assignable<T>::value) {
        *impl_type::template get_pointer<T>(this->data_) = *impl_type::template get_pointer<T>(other.data_);
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *operator->() & noexcept {
        return impl_type::template get_pointer<T>(this->data_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *operator->() const & noexcept {
        return impl_type::template get_pointer<T>(this->data_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T &operator*() & noexcept {
        return *impl_type::template get_pointer<T>(this->data_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T &operator*() const & noexcept {
        return *impl_type::template get_pointer<T>(this->data_);
    }

private:
    data_type data_;
};

} /* pimpl */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_OLDPIMPL_HPP_INCLUDED */
