#ifndef DEEP_CORE_PIMPLPTR_HPP_INCLUDED
#define DEEP_CORE_PIMPLPTR_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/utility.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE pimpl_ptr
{
    static_assert(!std::is_void<T>::value, "T cannot be void");
    static_assert(!std::is_reference<T>::value, "T cannot be a reference");
    static_assert(!std::is_function<T>::value, "T cannot be a function type");
    static_assert(!std::is_array<T>::value, "T cannot be an array");

public:
    using element_type = T;
    using pointer = pimpl_ptr::element_type *;
    using const_pointer = const pimpl_ptr::element_type *;
    using reference = pimpl_ptr::element_type &;
    using const_reference = const pimpl_ptr::element_type &;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr() noexcept
        : p_{nullptr}
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr(pimpl_ptr &&other) noexcept
        : p_{other.p_}
    {
        other.p_ = nullptr;
    }

    pimpl_ptr(const pimpl_ptr &) = delete;

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args &&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE pimpl_ptr(deep::core::in_place_t, Args &&... a)
        : pimpl_ptr()
    {
        this->p_ = new T(std::forward<Args>(a)...);
    }

    template <typename U, std::enable_if_t<std::is_convertible<typename deep::core::pimpl_ptr<U>::pointer, pimpl_ptr::pointer>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr pimpl_ptr(deep::core::pimpl_ptr<U> &&other) noexcept
        : p_{other.p_}
    {
        other.p_ = nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~pimpl_ptr()
    {
        this->clear();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void swap(pimpl_ptr &other) noexcept
    {
        T *ptr = this->p_;

        this->p_ = other.p_;
        other.p_ = ptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void clear()
    {
        if(this->p_ != nullptr)
            delete this->p_;

        this->p_ = nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr::pointer get() noexcept {
        return this->p_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr::const_pointer get() const noexcept {
        return this->p_;
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<std::is_constructible<T, Args &&...>::value, pimpl_ptr::pointer> emplace(Args &&... a)
    {
        pimpl_ptr tmp(deep::core::in_place_t{}, std::forward<Args>(a)...);

        this->swap(tmp);

        return this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS pimpl_ptr &operator=(pimpl_ptr &&other) noexcept
    {
        pimpl_ptr tmp{std::move(other)};
        this->swap(tmp);
        return *this;
    }

    pimpl_ptr &operator=(const pimpl_ptr &) = delete;

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<
        std::is_convertible<
            typename deep::core::pimpl_ptr<U>::pointer,
            pimpl_ptr::pointer
        >::value,
        pimpl_ptr &
    > operator=(deep::core::pimpl_ptr<U> &&other) noexcept
    {
        pimpl_ptr tmp{std::move(other)};
        this->swap(tmp);
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr::reference operator*() {
        return *(this->get());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr::const_reference operator*() const {
        return *(this->get());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr::pointer operator->() noexcept {
        return this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr pimpl_ptr::const_pointer operator->() const noexcept {
        return this->get();
    }

    /*** friend comparsion operators ***/
    friend inline bool operator==(const deep::core::pimpl_ptr<T> &a, const deep::core::pimpl_ptr<T> &b) noexcept {
        return a.p_ == b.p_;
    }

    friend inline bool operator==(const deep::core::pimpl_ptr<T> &a, std::nullptr_t) noexcept {
        return a.p_ == nullptr;
    }

    friend inline bool operator==(std::nullptr_t, const deep::core::pimpl_ptr<T> &b) noexcept {
        return nullptr == b.p_;
    }

    friend inline bool operator!=(const deep::core::pimpl_ptr<T> &a, const deep::core::pimpl_ptr<T> &b) noexcept {
        return !(a == b);
    }

    friend inline bool operator!=(const deep::core::pimpl_ptr<T> &a, std::nullptr_t) noexcept {
        return !(a == nullptr);
    }

    friend inline bool operator!=(std::nullptr_t, const deep::core::pimpl_ptr<T> &b) noexcept {
        return !(nullptr == b);
    }

private:
    template <typename>
    friend class deep::core::pimpl_ptr;

    T *p_;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE pimpl_iterator_data
{
    static constexpr std::size_t buffer_size = sizeof(void *);
    static constexpr std::size_t buffer_alignment = alignof(void *);

public:
    pimpl_iterator_data() = delete;
    pimpl_iterator_data(pimpl_iterator_data &&) = delete;
    pimpl_iterator_data(const pimpl_iterator_data &) = delete;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~pimpl_iterator_data() {
        this->get()->~T();
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args &&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE pimpl_iterator_data(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value)
    {
        static_assert(alignof(T) <= pimpl_iterator_data::buffer_alignment && sizeof(T) <= pimpl_iterator_data::buffer_size, "This type cannot be stored inside the 'buffer_' member");

        new (this->get_ptr()) T(std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *get() noexcept {
        return static_cast<T *>(this->get_ptr());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *get() const noexcept {
        return static_cast<const T *>(this->get_ptr());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *operator->() noexcept {
        return this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *operator->() const noexcept {
        return this->get();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T &operator*() noexcept {
        return *(this->get());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T &operator*() const noexcept {
        return *(this->get());
    }

    pimpl_iterator_data &operator=(pimpl_iterator_data &&) = delete;
    pimpl_iterator_data &operator=(const pimpl_iterator_data &) = delete;

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void *get_ptr() noexcept {
        return this->buffer_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const void *get_ptr() const noexcept {
        return this->buffer_;
    }

   alignas(pimpl_iterator_data::buffer_alignment) unsigned char buffer_[pimpl_iterator_data::buffer_size];
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void swap(deep::core::pimpl_ptr<T> &a, deep::core::pimpl_ptr<T> &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_CORE_PIMPLPTR_HPP_INCLUDED */
