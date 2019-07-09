#ifndef DEEP_CORE_EXPECTED_HPP_INCLUDED
#define DEEP_CORE_EXPECTED_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <algorithm>
#include <new>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename T> class expected;
template <typename T> class unexpected;

namespace detail {

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_expected_impl : std::false_type {};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_expected_impl<deep::core::expected<T>> : std::true_type {};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_unexpected_impl : std::false_type {};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_unexpected_impl<deep::core::unexpected<T>> : std::true_type {};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_type_id {
    static unsigned char id;
};

#define DEEPBASE_REGISTER_EXPECTED_TYPE(_m_Type) \
    template <> \
    unsigned char deep::core::detail::expected_type_id<_m_Type>::id = 0;

#define DEEPBASE_REGISTER_EXPECTED_TYPE_WITH_VISIBILITY(_m_Visibility, _m_Type) \
    template <> \
    _m_Visibility unsigned char deep::core::detail::expected_type_id<_m_Type>::id = 0;

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void *get_expected_type_id() noexcept {
    return &deep::core::detail::expected_type_id<T>::id;
}

enum class expected_data_handler_action {
    destroy,
    get_id,
    copy_construct,
    move_construct,
    get_pointer
};

using expected_buffer_type = std::aligned_storage_t<sizeof(void *) * 2, alignof(void *)>;

template <typename T> class expected_base;

template <typename T, typename CurrentType, bool IsSmallType = ((sizeof(CurrentType) <= sizeof(deep::core::detail::expected_buffer_type)) &&
                                                                (alignof(deep::core::detail::expected_buffer_type) % alignof(CurrentType)) == 0)>
class expected_data_handler;

template <typename T, typename CurrentType>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_data_handler<T, CurrentType, true>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *entry_point(deep::core::detail::expected_data_handler_action act, const void *this_eb, void *other_eb, void *check_id) {
        switch(act) {
        case deep::core::detail::expected_data_handler_action::destroy:
            expected_data_handler::destroy(*const_cast<deep::core::detail::expected_base<T> *>(static_cast<const deep::core::detail::expected_base<T> *>(this_eb)));
            break;

        case deep::core::detail::expected_data_handler_action::get_id:
            return deep::core::detail::get_expected_type_id<CurrentType>();

        case deep::core::detail::expected_data_handler_action::copy_construct:
            return expected_data_handler::copy_construct(*static_cast<const deep::core::detail::expected_base<T> *>(this_eb),
                                                         *static_cast<deep::core::detail::expected_base<T> *>(other_eb));

        case deep::core::detail::expected_data_handler_action::move_construct:
            return expected_data_handler::move_construct(*const_cast<deep::core::detail::expected_base<T> *>(static_cast<const deep::core::detail::expected_base<T> *>(this_eb)),
                                                         *static_cast<deep::core::detail::expected_base<T> *>(other_eb));

        case deep::core::detail::expected_data_handler_action::get_pointer:
            return expected_data_handler::get_pointer(*const_cast<deep::core::detail::expected_base<T> *>(static_cast<const deep::core::detail::expected_base<T> *>(this_eb)), check_id);
        }

        return nullptr;
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static CurrentType *create(deep::core::detail::expected_base<T> &eb, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
        CurrentType *p = new (static_cast<void *>(&eb.storage_.buffer_)) CurrentType(std::forward<Args>(a)...);
        eb.handler_ = &expected_data_handler::entry_point;
        return p;
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void destroy(deep::core::detail::expected_base<T> &eb) {
        static_cast<CurrentType *>(static_cast<void *>(&eb.storage_.buffer_))->~CurrentType();
        eb.handler_ = nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static CurrentType *copy_construct(const deep::core::detail::expected_base<T> &eb, deep::core::detail::expected_base<T> &other_eb) {
        return expected_data_handler::create(other_eb, *static_cast<const CurrentType *>(static_cast<const void *>(&eb.storage_.buffer_)));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static CurrentType *move_construct(deep::core::detail::expected_base<T> &eb, deep::core::detail::expected_base<T> &other_eb) {
        CurrentType *p = expected_data_handler::create(other_eb, std::move(*static_cast<CurrentType *>(static_cast<void *>(&eb.storage_.buffer_))));

        expected_data_handler::destroy(eb);

        return p;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *get_pointer(deep::core::detail::expected_base<T> &eb, void *expected_id) noexcept {
        if(expected_id == deep::core::detail::get_expected_type_id<CurrentType>())
            return &eb.storage_.buffer_;

        return nullptr;
    }
};

template <typename T, typename CurrentType>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_data_handler<T, CurrentType, false>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *entry_point(deep::core::detail::expected_data_handler_action act, const void *this_eb, void *other_eb, void *check_id) {
        switch(act) {
        case deep::core::detail::expected_data_handler_action::destroy:
            expected_data_handler::destroy(*const_cast<deep::core::detail::expected_base<T> *>(static_cast<const deep::core::detail::expected_base<T> *>(this_eb)));
            break;

        case deep::core::detail::expected_data_handler_action::get_id:
            return deep::core::detail::get_expected_type_id<CurrentType>();

        case deep::core::detail::expected_data_handler_action::copy_construct:
            return expected_data_handler::copy_construct(*static_cast<const deep::core::detail::expected_base<T> *>(this_eb),
                                                         *static_cast<deep::core::detail::expected_base<T> *>(other_eb));

        case deep::core::detail::expected_data_handler_action::move_construct:
            return expected_data_handler::move_construct(*const_cast<deep::core::detail::expected_base<T> *>(static_cast<const deep::core::detail::expected_base<T> *>(this_eb)),
                                                         *static_cast<deep::core::detail::expected_base<T> *>(other_eb));

        case deep::core::detail::expected_data_handler_action::get_pointer:
            return expected_data_handler::get_pointer(*const_cast<deep::core::detail::expected_base<T> *>(static_cast<const deep::core::detail::expected_base<T> *>(this_eb)), check_id);
        }

        return nullptr;
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static CurrentType *create(deep::core::detail::expected_base<T> &eb, Args &&... a) {
        CurrentType *p = new CurrentType(std::forward<Args>(a)...);

        eb.handler_ = &expected_data_handler::entry_point;
        eb.storage_.ptr_ = p;

        return p;
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void destroy(deep::core::detail::expected_base<T> &eb) {
        delete static_cast<CurrentType *>(eb.storage_.ptr_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static CurrentType *copy_construct(const deep::core::detail::expected_base<T> &eb, deep::core::detail::expected_base<T> &other_eb) {
        return expected_data_handler::create(other_eb, *static_cast<const CurrentType *>(eb.storage_.ptr_));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static CurrentType *move_construct(deep::core::detail::expected_base<T> &eb, deep::core::detail::expected_base<T> &other_eb) {
        other_eb.storage_.ptr_ = eb.storage_.ptr_;
        other_eb.handler_ = eb.handler_;

        eb.handler_ = nullptr;

        return static_cast<CurrentType *>(other_eb.storage_.ptr_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void *get_pointer(deep::core::detail::expected_base<T> &eb, void *expected_id) noexcept {
        if(expected_id == deep::core::detail::get_expected_type_id<CurrentType>())
            return eb.storage_.ptr_;

        return nullptr;
    }
};

DEEPBASE_CORE_VISIBILITY_FUNCTION void *expected_dummy_value_handler(deep::core::detail::expected_data_handler_action, const void *, void *, void *);

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_base
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr expected_base() noexcept : handler_(nullptr)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_base() {
        this->reset();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void reset() {
        if(this->has_value_impl()) {
            this->storage_.value_.~T();
            this->handler_ = nullptr;
        } else if(this->has_error_impl()) {
            this->call_handler(deep::core::detail::expected_data_handler_action::destroy);
        }
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr T *construct_value(Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
        T *p = new (static_cast<void *>(&this->storage_.value_)) T(std::forward<Args>(a)...);

        this->handler_ = &deep::core::detail::expected_dummy_value_handler;

        return p;
    }

    template <typename U, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE U *construct_error(Args &&... a) /* FIXME: noexcept */ {
        return deep::core::detail::expected_data_handler<T, U>::create(*this, std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value_impl() const noexcept {
        return this->handler_ == &deep::core::detail::expected_dummy_value_handler;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error_impl() const noexcept {
        return this->handler_ != nullptr && !this->has_value_impl();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T *get_value_pointer() noexcept {
        if(this->has_value_impl())
            return &this->storage_.value_;

        return nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T *get_value_pointer() const noexcept {
        if(this->has_value_impl())
            return &this->storage_.value_;

        return nullptr;
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error_pointer() {
        void *p = nullptr;

        if(this->has_error_impl())
            p = this->call_handler(deep::core::detail::expected_data_handler_action::get_pointer, nullptr, deep::core::detail::get_expected_type_id<E>());

        return static_cast<E *>(p);
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error_pointer() const {
        void *p = nullptr;

        if(this->has_error_impl())
            p = this->call_handler(deep::core::detail::expected_data_handler_action::get_pointer, nullptr, deep::core::detail::get_expected_type_id<E>());

        return static_cast<E *>(p);
    }

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void *call_handler(deep::core::detail::expected_data_handler_action act, deep::core::detail::expected_base<T> *other = nullptr, void *check_id = nullptr) {
        return this->handler_(act, this, other, check_id);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void *call_handler(deep::core::detail::expected_data_handler_action act, deep::core::detail::expected_base<T> *other = nullptr, void *check_id = nullptr) const {
        return this->handler_(act, this, other, check_id);
    }

private:
    template <typename, typename, bool>
    friend class deep::core::detail::expected_data_handler;

    union storage_type {
        constexpr storage_type() noexcept : ptr_(nullptr) {}
        ~storage_type() {}

        void *ptr_;
        T value_;
        deep::core::detail::expected_buffer_type buffer_;
    };

    void *(*handler_)(deep::core::detail::expected_data_handler_action, const void *, void *, void *);
    expected_base::storage_type storage_;
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_base<void>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr expected_base() noexcept : handler_(nullptr)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected_base() {
        this->reset();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void reset() {
        if(this->has_error_impl())
            this->call_handler(deep::core::detail::expected_data_handler_action::destroy);
    }

    template <typename U, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE U *construct_error(Args &&... a) /* FIXME: noexcept */ {
        return deep::core::detail::expected_data_handler<void, U>::create(*this, std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error_impl() const noexcept {
        return this->handler_ != nullptr;
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error_pointer() {
        void *p = nullptr;

        if(this->has_error_impl())
            p = this->call_handler(deep::core::detail::expected_data_handler_action::get_pointer, nullptr, deep::core::detail::get_expected_type_id<E>());

        return static_cast<E *>(p);
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error_pointer() const {
        void *p = nullptr;

        if(this->has_error_impl())
            p = this->call_handler(deep::core::detail::expected_data_handler_action::get_pointer, nullptr, deep::core::detail::get_expected_type_id<E>());

        return static_cast<E *>(p);
    }

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void *call_handler(deep::core::detail::expected_data_handler_action act, deep::core::detail::expected_base<void> *other = nullptr, void *check_id = nullptr) {
        return this->handler_(act, this, other, check_id);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void *call_handler(deep::core::detail::expected_data_handler_action act, deep::core::detail::expected_base<void> *other = nullptr, void *check_id = nullptr) const {
        return this->handler_(act, this, other, check_id);
    }

private:
    template <typename, typename, bool>
    friend class deep::core::detail::expected_data_handler;

    void *(*handler_)(deep::core::detail::expected_data_handler_action, const void *, void *, void *);
    union {
        void *ptr_ = nullptr;
        deep::core::detail::expected_buffer_type buffer_;
    } storage_;
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_base<const void> : public deep::core::detail::expected_base<void>
{
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_base<volatile void> : public deep::core::detail::expected_base<void>
{
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_base<const volatile void> : public deep::core::detail::expected_base<void>
{
};

template <typename T, bool IsVoid = std::is_void<T>::value, bool IsCopyConstructible = std::is_copy_constructible<T>::value>
class expected_copy_constructible_base;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected_copy_constructible_base<T, false, true> : public deep::core::detail::expected_base<T>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(expected_copy_constructible_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_copy_constructible_base(const expected_copy_constructible_base &other) {
        if(other.has_value_impl())
            this->construct_value(*other.get_value_pointer());
        else if(other.has_error_impl())
            other.call_handler(deep::core::detail::expected_data_handler_action::copy_construct, this);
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
        if(other.has_error_impl())
            other.call_handler(deep::core::detail::expected_data_handler_action::copy_construct, this);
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
        if(other.has_value_impl())
            this->construct_value(std::move(*other.get_value_pointer()));
        else if(other.has_error_impl())
            other.call_handler(deep::core::detail::expected_data_handler_action::move_construct, this);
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
        if(other.has_error_impl())
            other.call_handler(deep::core::detail::expected_data_handler_action::move_construct, this);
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
        if(this->has_value_impl() && other.has_value_impl()) {
            *this->get_value_pointer() = *other.get_value_pointer();
        } else {
            this->reset();

            if(other.has_value_impl())
                this->construct_value(*other.get_value_pointer());
            else if(other.has_error_impl())
                other.call_handler(deep::core::detail::expected_data_handler_action::copy_construct, this);
        }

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
        this->reset();

        if(other.has_error_impl())
            other.call_handler(deep::core::detail::expected_data_handler_action::copy_construct, this);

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
        if(this->has_value_impl() && other.has_value_impl()) {
            *this->get_value_pointer() = std::move(*other.get_value_pointer());
        } else {
            this->reset();

            if(other.has_value_impl())
                this->construct_value(std::move(*other.get_value_pointer()));
            else if(other.has_error_impl())
                other.call_handler(deep::core::detail::expected_data_handler_action::move_construct, this);
        }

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
        this->reset();

        if(other.has_error_impl())
            other.call_handler(deep::core::detail::expected_data_handler_action::move_construct, this);

        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected_move_assignable_base &operator=(const expected_move_assignable_base &);
};

} /* detail */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_expected : deep::core::detail::is_expected_impl<std::remove_cv_t<T>> {};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_unexpected : deep::core::detail::is_unexpected_impl<std::remove_cv_t<T>> {};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE unexpected
{
    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled = std::is_constructible<T, U &&>::value &&
                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
                                           !deep::core::is_unexpected<deep::core::remove_cvref_t<U>>::value;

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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_value() & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_value() const & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&get_value() && noexcept {
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&get_value() const && noexcept {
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
                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
                                           !deep::core::is_expected<deep::core::remove_cvref_t<U>>::value &&
                                           !deep::core::is_unexpected<deep::core::remove_cvref_t<U>>::value;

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
        this->construct_value(std::forward<U>(value));
    }

    template <typename U = T, std::enable_if_t<expected::value_constructor_properties<U>::must_be_implicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(U &&value)
    {
        this->construct_value(std::forward<U>(value));
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args &&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::in_place_t, Args &&... a)
    {
        this->construct_value(std::forward<Args>(a)...);
    }

    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args &&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a)
    {
        this->construct_value(ilist, std::forward<Args>(a)...);
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::unexpected<E> &&u) {
        this->template construct_error<E>(std::move(u.get_value()));
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::unexpected<E> &u) {
        this->template construct_error<E>(u.get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value() const noexcept {
        return this->has_value_impl();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error() const noexcept {
        return this->has_error_impl();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *get_value() {
        return this->get_value_pointer();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *get_value() const {
        return this->get_value_pointer();
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error() {
        return this->template get_error_pointer<E>();
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error() const {
        return this->template get_error_pointer<E>();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *operator->() {
        if(!this->has_value())
            deep::core::show_message_and_exit(1, "'deep::core::expected<T>::operator->()' called without a value");

        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *operator->() const {
        if(!this->has_value())
            deep::core::show_message_and_exit(1, "'deep::core::expected<T>::operator->() const' called without a value");

        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T &operator*() {
        if(!this->has_value())
            deep::core::show_message_and_exit(1, "'deep::core::expected<T>::operator*()' called without a value");

        return *(this->get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T &operator*() const {
        if(!this->has_value())
            deep::core::show_message_and_exit(1, "'deep::core::expected<T>::operator*() const' called without a value");

        return *(this->get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<void> : private deep::core::detail::expected_move_assignable_base<void>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected() = default;

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::unexpected<E> &&u) {
        this->template construct_error<E>(std::move(u.get_value()));
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::unexpected<E> &u) {
        this->template construct_error<E>(u.get_value());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error() const noexcept {
        return this->has_error_impl();
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error() {
        return this->template get_error_pointer<E>();
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error() const {
        return this->template get_error_pointer<E>();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const void> : public deep::core::expected<void>
{
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<volatile void> : public deep::core::expected<void>
{
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const volatile void> : public deep::core::expected<void>
{
};

template <typename T, typename... Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::unexpected<T> make_unexpected(Args &&... a) noexcept(std::is_nothrow_constructible<deep::core::unexpected<T>, Args &&...>::value)
{
    return deep::core::unexpected<T>(deep::core::in_place_t{}, std::forward<Args>(a)...);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_EXPECTED_HPP_INCLUDED */
