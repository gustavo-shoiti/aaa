#ifndef DEEP_CORE_EXPECTED_HPP_INCLUDED
#define DEEP_CORE_EXPECTED_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"

#include <algorithm>
#include <new>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

//enum class unexpected_handler_action {
//    destroy,
//    copy_to,
//    move_to,
//    //get_id
//};
//
//union DEEPBASE_CORE_VISIBILITY_HIDDEN unexpected_storage {
//    void *ptr_ = nullptr;
//    std::aligned_storage_t<sizeof(void *) * 2, alignof(void *)> buffer_;
//};
//
//using unexpected_handler_func_ptr = void *(*)(deep::core::detail::unexpected_handler_action, const deep::core::detail::unexpected_storage *, deep::core::detail::unexpected_storage *);
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE unexpected_small_handler
//{
//public:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *entry_point(deep::core::detail::unexpected_handler_action act,
//                                                                           const deep::core::detail::unexpected_storage *source_storage,
//                                                                           deep::core::detail::unexpected_storage *target_storage)
//    {
//        switch(act) {
//        case deep::core::detail::unexpected_handler_action::destroy:
//            unexpected_small_handler::destroy(const_cast<deep::core::detail::unexpected_storage *>(source_storage));
//            break;
//
//        case deep::core::detail::unexpected_handler_action::copy_to:
//            return unexpected_small_handler::copy_to(target_storage, source_storage);
//
//        case deep::core::detail::unexpected_handler_action::move_to:
//            return unexpected_small_handler::move_to(target_storage, const_cast<deep::core::detail::unexpected_storage *>(source_storage));
//
//        //case deep::core::detail::unexpected_handler_action::get_id:
//        //    return unexpected_small_handler::get_id();
//        }
//
//        return nullptr;
//    }
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static T *create(deep::core::detail::unexpected_handler_func_ptr &func, deep::core::detail::unexpected_storage &storage, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
//        func = &unexpected_small_handler::entry_point;
//        return new (static_cast<void *>(&storage.buffer_)) T(std::forward<Args>(a)...);
//    }
//
//private:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void destroy(deep::core::detail::unexpected_storage *storage) {
//        static_cast<T *>(static_cast<void *>(&storage->buffer_))->~T();
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static T *copy_to(deep::core::detail::unexpected_storage *target, const deep::core::detail::unexpected_storage *source) {
//        void *target_buffer = static_cast<void *>(&target->buffer_);
//        const void *source_buffer = static_cast<const void *>(&source->buffer_);
//
//        return new (target_buffer) T(*static_cast<const T *>(source_buffer));
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static T *move_to(deep::core::detail::unexpected_storage *target, deep::core::detail::unexpected_storage *source) {
//        void *target_buffer = static_cast<void *>(&target->buffer_);
//        void *source_buffer = static_cast<void *>(&source->buffer_);
//
//        return new (target_buffer) T(std::move(*static_cast<const T *>(source_buffer)));
//    }
//};
//
//DEEPBASE_CORE_VISIBILITY_FUNCTION void *expected_dummy_value_handler(deep::core::detail::unexpected_handler_action, const deep::core::detail::unexpected_storage *, deep::core::detail::unexpected_storage *);
//
//template <typename T>
//using unexpected_handler = deep::core::detail::unexpected_small_handler<T>;

enum class expected_data_handler_action {
    destroy
};

template <typename T, bool IsVoid = std::is_void<T>::value>
union expected_storage;

template <typename T>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_storage<T, false>
{
    void *ptr_ = nullptr;
    T value_;
    std::aligned_storage_t<sizeof(void *) * 2, alignof(void *)> buffer_;
};

template <typename T>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_storage<T, true>
{
    void *ptr_ = nullptr;
    std::aligned_storage_t<sizeof(void *) * 2, alignof(void *)> buffer_;
};

template <typename T, bool IsVoid = std::is_void<T>::value>
class expected_base;

template <typename T, typename CurrentType, bool IsSmallType = ((sizeof(CurrentType) <= sizeof(deep::core::detail::expected_storage<T>::buffer_)) &&
                                                                (alignof(decltype(deep::core::detail::expected_storage<T>::buffer_)) % alignof(CurrentType)) == 0)>
class expected_data_handler_impl;

template <typename T, typename CurrentType>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_data_handler_impl<T, CurrentType, true>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *entry_point(deep::core::detail::expected_data_handler_action act, const deep::core::detail::expected_storage<T> *storage) {
        switch(act) {
        case deep::core::detail::expected_data_handler_action::destroy:
            expected_data_handler_impl::destroy(*const_cast<deep::core::detail::expected_storage<T> *>(storage));
            break;
        }

        return nullptr;
    }

    template <bool IsVoid, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static CurrentType *create(deep::core::detail::expected_base<T, IsVoid> &eb, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
        CurrentType *p = new (static_cast<void *>(&eb.storage.buffer_)) CurrentType(std::forward<Args>(a)...);
        eb.handler_ = &expected_data_handler_impl::entry_point;
        return p;
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void destroy(deep::core::detail::expected_storage<T> &storage) {
        static_cast<CurrentType *>(&storage.buffer_)->~CurrentType();
    }
};

template <typename T, typename CurrentType>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_data_handler_impl<T, CurrentType, false>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *entry_point(deep::core::detail::expected_data_handler_action act, const deep::core::detail::expected_storage<T> *storage) {
        switch(act) {
        case deep::core::detail::expected_data_handler_action::destroy:
            expected_data_handler_impl::destroy(*const_cast<deep::core::detail::expected_storage<T> *>(storage));
            break;
        }

        return nullptr;
    }

    template <bool IsVoid, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static CurrentType *create(deep::core::detail::expected_base<T, IsVoid> &eb, Args &&... a) {
        CurrentType *p = new CurrentType(std::forward<Args>(a)...);

        eb.handler_ = &expected_data_handler_impl::entry_point;
        eb.storage_.ptr_ = p;

        return p;
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void destroy(deep::core::detail::expected_storage<T> &storage) {
        delete static_cast<CurrentType *>(storage.ptr_);
    }
};


template <typename T, typename CurrentType>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_data_handler : public deep::core::detail::expected_data_handler_impl<T, CurrentType>
{
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_data_handler<T, T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *entry_point(deep::core::detail::expected_data_handler_action act, const deep::core::detail::expected_storage<T> *storage) {
        switch(act) {
        case deep::core::detail::expected_data_handler_action::destroy:
            storage->value_.~T();
            break;
        }

        return nullptr;
    }

    template <bool IsVoid, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static T *create(deep::core::detail::expected_base<T, IsVoid> &eb, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
        T *p = new (static_cast<void *>(&eb.storage_.value_)) T(std::forward<Args>(a)...);
        eb.handler_ = &expected_data_handler::entry_point;
        return p;
    }
};

//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_base<T, false>
//{
//public:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr expected_base() noexcept : handler_(nullptr)
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_base() {
//        this->do_destroy();
//    }
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE T *do_construct_value(Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
//        T *p = new (static_cast<void *>(&this->value_)) T(std::forward<Args>(a)...);
//        this->handler_ = &deep::core::detail::expected_dummy_value_handler;
//        return p;
//    }
//
//    template <typename E, typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *do_construct_error(Args &&... a) /* FIXME: noexcept? */ {
//        return deep::core::detail::unexpected_handler<E>::create(this->handler_, this->storage_, std::forward<Args>(a)...);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void copy_error_to(expected_base &other) /* FIXME: noexcept? */ {
//        this->handler_(deep::core::detail::unexpected_handler_action::copy_to, &this->storage_, &other.storage_);
//        other.handler_ = this->handler_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void move_error_to(expected_base &other) /* FIXME: noexcept? */ {
//        this->handler_(deep::core::detail::unexpected_handler_action::move_to, &this->storage_, &other.storage_);
//        other.handler_ = this->handler_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_destroy() {
//        if(this->has_value()) {
//            this->value_.~T();
//        } else if(this->has_error()) {
//            this->handler_(deep::core::detail::unexpected_handler_action::destroy, &this->storage_, nullptr);
//        }
//
//        this->handler_ = nullptr;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_value() noexcept {
//        return this->value_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_value() const noexcept {
//        return this->value_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value() const noexcept {
//        return this->handler_ == &deep::core::detail::expected_dummy_value_handler;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error() const noexcept {
//        return !this->has_value() && this->handler_ != nullptr;
//    }
//
//private:
//    deep::core::detail::unexpected_handler_func_ptr handler_;
//    union {
//        deep::core::detail::unexpected_storage storage_;
//        T value_;
//    };
//};
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_base<T, true>
//{
//public:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr expected_base() noexcept : handler_(nullptr)
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_base() {
//        this->do_destroy();
//    }
//
//    template <typename E, typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *do_construct_error(Args &&... a) /* FIXME: noexcept? */ {
//        return deep::core::detail::unexpected_handler<E>::create(this->handler_, this->storage_, std::forward<Args>(a)...);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void copy_error_to(expected_base &other) /* FIXME: noexcept? */ {
//        this->handler_(deep::core::detail::unexpected_handler_action::copy_to, &this->storage_, &other.storage_);
//        other.handler_ = this->handler_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void move_error_to(expected_base &other) /* FIXME: noexcept? */ {
//        this->handler_(deep::core::detail::unexpected_handler_action::move_to, &this->storage_, &other.storage_);
//        other.handler_ = this->handler_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_destroy() {
//        if(this->has_error()) {
//            this->handler_(deep::core::detail::unexpected_handler_action::destroy, &this->storage_, nullptr);
//            this->handler_ = nullptr;
//        }
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value() const noexcept {
//        return false;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error() const noexcept {
//        return this->handler_ != nullptr;
//    }
//
//private:
//    void *(*handler_)();
//    union {
//        deep::core::detail::unexpected_storage storage_;
//        T value_;
//    };
//};

template <typename T, bool IsVoid = std::is_void<T>::value, bool IsCopyConstructible = std::is_copy_constructible<T>::value>
class expected_copy_constructible_base;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_copy_constructible_base<T, false, true> : public deep::core::detail::expected_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(expected_copy_constructible_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(const expected_copy_constructible_base &other) {
        if(other.has_value())
            this->do_construct_value(other.get_value());
        else if(other.has_error())
            other.copy_error_to(*this);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base &operator=(expected_copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base &operator=(const expected_copy_constructible_base &) = default;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_copy_constructible_base<T, false, false> : public deep::core::detail::expected_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(expected_copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(const expected_copy_constructible_base &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base &operator=(expected_copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base &operator=(const expected_copy_constructible_base &) = default;
};

template <typename T, bool IsCopyConstructible>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_copy_constructible_base<T, true, IsCopyConstructible> : public deep::core::detail::expected_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(expected_copy_constructible_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(const expected_copy_constructible_base &other) {
        if(other.has_error())
            other.copy_error_to(*this);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base &operator=(expected_copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base &operator=(const expected_copy_constructible_base &) = default;
};

template <typename T, bool IsVoid = std::is_void<T>::value, bool IsMoveConstructible = std::is_move_constructible<T>::value>
class expected_move_constructible_base;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_move_constructible_base<T, false, true> : public deep::core::detail::expected_copy_constructible_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base(expected_move_constructible_base &&other) {
        if(other.has_value())
            this->do_construct_value(std::move(other.get_value()));
        else if(other.has_error())
            other.move_error_to(*this);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base(const expected_move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base &operator=(expected_move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base &operator=(const expected_move_constructible_base &) = default;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_move_constructible_base<T, false, false> : public deep::core::detail::expected_copy_constructible_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base(expected_move_constructible_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base(const expected_move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base &operator=(expected_move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base &operator=(const expected_move_constructible_base &) = default;
};

template <typename T, bool IsMoveConstructible>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_move_constructible_base<T, true, IsMoveConstructible> : public deep::core::detail::expected_copy_constructible_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base(expected_move_constructible_base &&other) {
        if(other.has_error())
            other.move_error_to(*this);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base(const expected_move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base &operator=(expected_move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_constructible_base &operator=(const expected_move_constructible_base &) = default;
};

template <typename T, bool IsVoid = std::is_void<T>::value, bool IsCopyAssignable = std::is_copy_assignable<T>::value>
class expected_copy_assignable_base;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_copy_assignable_base<T, false, true> : public deep::core::detail::expected_move_constructible_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base(expected_copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base(const expected_copy_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_copy_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base &operator=(expected_copy_assignable_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base &operator=(const expected_copy_assignable_base &other) {
        this->do_destroy();

        if(other.has_value())
            this->do_construct_value(other.get_value());
        else if(other.has_error())
            other.copy_error_to(*this);

        return *this;
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_copy_assignable_base<T, false, false> : public deep::core::detail::expected_move_constructible_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base(expected_copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base(const expected_copy_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_copy_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base &operator=(expected_copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base &operator=(const expected_copy_assignable_base &) = delete;
};

template <typename T, bool IsCopyAssignable>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_copy_assignable_base<T, true, IsCopyAssignable> : public deep::core::detail::expected_move_constructible_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base(expected_copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base(const expected_copy_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_copy_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base &operator=(expected_copy_assignable_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_assignable_base &operator=(const expected_copy_assignable_base &other) {
        this->do_destroy();

        if(other.has_error())
            other.copy_error_to(*this);

        return *this;
    }
};

template <typename T, bool IsVoid = std::is_void<T>::value, bool IsCopyAssignable = std::is_move_assignable<T>::value>
class expected_move_assignable_base;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_move_assignable_base<T, false, true> : public deep::core::detail::expected_copy_assignable_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base(expected_move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base(const expected_move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base &operator=(expected_move_assignable_base &&other) {
        this->do_destroy();

        if(other.has_value())
            this->do_construct_value(std::move(other.get_value()));
        else if(other.has_error())
            other.move_error_to(*this);

        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base &operator=(const expected_move_assignable_base &) = default;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_move_assignable_base<T, false, false> : public deep::core::detail::expected_copy_assignable_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base(expected_move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base(const expected_move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base &operator=(expected_move_assignable_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base &operator=(const expected_move_assignable_base &) = default;
};

template <typename T, bool IsCopyAssignable>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_move_assignable_base<T, true, IsCopyAssignable> : public deep::core::detail::expected_copy_assignable_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base(expected_move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base(const expected_move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base &operator=(expected_move_assignable_base &&other) {
        this->do_destroy();

        if(other.has_error())
            other.move_error_to(*this);

        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base &operator=(const expected_move_assignable_base &);
};

} /* detail */

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE unexpected
{
    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled = std::is_constructible<T, U &&>::value &&
                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value;
                                           /* FIXME: disable if U is deep::core::unexpected<?> */

        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && std::is_convertible<U &&, T>::value;
    };

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected(unexpected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected(const unexpected &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~unexpected() = default;

    template <typename U = T, std::enable_if_t<unexpected::value_constructor_properties<U>::must_be_explicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(U &&value) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : value_(std::forward<U>(value))
    {
    }

    template <typename U = T, std::enable_if_t<unexpected::value_constructor_properties<U>::must_be_implicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr unexpected(U &&value) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : value_(std::forward<U>(value))
    {
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args &&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value)
        : value_(std::forward<Args>(a)...)
    {
    }

    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args &&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a) noexcept(std::is_nothrow_constructible<T, std::initializer_list<U> &, Args &&...>::value)
        : value_(ilist, std::forward<Args>(a)...)
    {
    }

    constexpr T &get_value() & noexcept {
        return this->value_;
    }

    constexpr const T &get_value() const & noexcept {
        return this->value_;
    }

    constexpr T &&get_value() && noexcept {
        return std::move(this->value_);
    }

    constexpr const T &&get_value() const && noexcept {
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected &operator=(unexpected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS unexpected &operator=(const unexpected &) = default;

private:
    T value_;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected : private deep::core::detail::expected_move_assignable_base<T>
{
    using base_type = deep::core::detail::expected_move_assignable_base<T>;

    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled = std::is_constructible<T, U &&>::value &&
                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value;
                                           /* FIXME: disable if U is deep::core::expected<?> */
                                           /* FIXME: disable if U is deep::core::unexpected<?> */

        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && std::is_convertible<U &&, T>::value;
    };

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected() = default;

    template <typename U = T, std::enable_if_t<expected::value_constructor_properties<U>::must_be_explicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(U &&value)
    {
        this->do_construct_value(std::forward<U>(value));
    }

    template <typename U = T, std::enable_if_t<expected::value_constructor_properties<U>::must_be_implicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(U &&value)
    {
        this->do_construct_value(std::forward<U>(value));
    }

    template <typename E>
    expected(deep::core::unexpected<E> &&u) {
        this->template do_construct_error<E>(std::move(u.get_value()));
    }

    template <typename E>
    expected(const deep::core::unexpected<E> &u) {
        this->template do_construct_error<E>(u.get_value());
    }

    //T *get_value();
    //const T *get_value() const;
    //
    //template <typename E>
    //E *get_error();
    //
    //template <typename E>
    //const E *get_error() const;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;
};

//template <>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<void>
//{
//public:
//    constexpr expected() noexcept = default;
//    expected(expected &&) = default;
//};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_EXPECTED_HPP_INCLUDED */
