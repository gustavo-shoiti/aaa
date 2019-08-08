#ifndef DEEPBASE_CORE_EXPECTED_HPP_INCLUDED
#define DEEPBASE_CORE_EXPECTED_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/variant.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/detail/visitable_union.hpp"

#include <new>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename E> class unexpected;
template <typename T, typename E> class expected;

namespace detail {
namespace expected_impl {

struct cv_void_type {};

static_assert(std::is_trivial<deep::core::detail::expected_impl::cv_void_type>::value, "deep::core::detail::expected_impl::cv_void_type must be trivial");

#if 1
struct none_t {};
//struct value_t {};
//struct error_t {};

template <typename T, typename E, bool IsTriviallyDestructible>
union storage;

template <typename T, typename E>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<T, E, true>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage() {}
    storage(storage &&) = delete;
    storage(const storage &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~storage() = default;

    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage(deep::core::detail::expected_impl::value_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
    //    : value_(std::forward<Args>(a)...)
    //{
    //}
    //
    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage(deep::core::detail::expected_impl::error_t, Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
    //    : error_(std::forward<Args>(a)...)
    //{
    //}

    storage &operator=(storage &&) = delete;
    storage &operator=(const storage &) = delete;

    T value_;
    E error_;
};

template <typename T, typename E>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<T, E, false>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage() noexcept {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(const storage &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~storage() {}

    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage(deep::core::detail::expected_impl::value_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
    //    : value_(std::forward<Args>(a)...)
    //{
    //}
    //
    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage(deep::core::detail::expected_impl::error_t, Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
    //    : error_(std::forward<Args>(a)...)
    //{
    //}

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = delete;

    T value_;
    E error_;
};

template <typename T, typename E>
using storage_t = deep::core::detail::expected_impl::storage<T, E, std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value>;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE base_t
{
    static constexpr unsigned char no_member    = 0;
    static constexpr unsigned char value_member = 1;
    static constexpr unsigned char error_member = 2;

public:
    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr base_t(deep::core::detail::expected_impl::value_t tag, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
    //    : storage_(tag, std::forward<Args>(a)...),
    //      active_member_(base_t::value_member)
    //{
    //}
    //
    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr base_t(deep::core::detail::expected_impl::error_t tag, Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
    //    : storage_(tag, std::forward<Args>(a)...),
    //      active_member_(base_t::error_member)
    //{
    //}

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS base_t(base_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS base_t(const base_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~base_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS base_t &operator=(base_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS base_t &operator=(const base_t &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit base_t(deep::core::detail::expected_impl::none_t) noexcept
        : storage_{},
          active_member_(base_t::no_member)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value_impl() const noexcept {
        return this->active_member_ == base_t::value_member;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error_impl() const noexcept {
        return this->active_member_ == base_t::error_member;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T *get_value_ptr() noexcept {
        if(this->has_value_impl())
            return &this->storage_.value_;

        return nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T *get_value_ptr() const noexcept {
        if(this->has_value_impl())
            return &this->storage_.value_;

        return nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E *get_error_ptr() noexcept {
        if(this->has_error_impl())
            return &this->storage_.error_;

        return nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E *get_error_ptr() const noexcept {
        if(this->has_error_impl())
            return &this->storage_.error_;

        return nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_unchecked_value_ref() & noexcept {
        return this->storage_.value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_unchecked_value_ref() const & noexcept {
        return this->storage_.value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&get_unchecked_value_ref() && noexcept {
        return std::move(this->storage_.value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&get_unchecked_value_ref() const && noexcept {
        return std::move(this->storage_.value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &get_unchecked_error_ref() & noexcept {
        return this->storage_.error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &get_unchecked_error_ref() const & noexcept {
        return this->storage_.error_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &&get_unchecked_error_ref() && noexcept {
        return std::move(this->storage_.error_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &&get_unchecked_error_ref() const && noexcept {
        return std::move(this->storage_.error_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void mark_no_member_active() noexcept {
        this->active_member_ = base_t::no_member;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void mark_value_as_active_member() noexcept {
        this->active_member_ = base_t::value_member;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void mark_error_as_active_member() noexcept {
        this->active_member_ = base_t::error_member;
    }

private:
    deep::core::detail::expected_impl::storage_t<T, E> storage_;
    unsigned char active_member_;
};

template <typename T, typename E, bool IsDestructible, bool IsTriviallyDestructible>
class destructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructible_base<T, E, true, false> : public deep::core::detail::expected_impl::base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(const destructible_base &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructible_base() {
        this->destroy();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(const destructible_base &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void destroy() noexcept {
        if(this->has_value_impl()) {
            this->get_unchecked_value_ref().~T();
        } else if(this->has_error_impl()) {
            this->get_unchecked_error_ref().~E();
        }

        this->mark_no_member_active();
    }
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructible_base<T, E, true, true> : public deep::core::detail::expected_impl::base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(const destructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(const destructible_base &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void destroy() noexcept {
        this->mark_no_member_active();
    }
};

template <typename T, typename E>
using destructible_base_t = deep::core::detail::expected_impl::destructible_base<
                                T,
                                E,
                                std::is_destructible<T>::value && std::is_destructible<E>::value,
                                std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value
                            >;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE constructible_base_t : public deep::core::detail::expected_impl::destructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::destructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t(constructible_base_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t(const constructible_base_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~constructible_base_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t &operator=(constructible_base_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t &operator=(const constructible_base_t &) = default;

protected:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE T &construct_value(Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
    {
        T *ptr = this->construct_impl<T>(this->get_unchecked_value_ref(), std::forward<Args>(a)...);

        this->mark_value_as_active_member();

        return *ptr;
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E &construct_error(Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
    {
        E *ptr = this->construct_impl<E>(this->get_unchecked_error_ref(), std::forward<Args>(a)...);

        this->mark_error_as_active_member();

        return *ptr;
    }

    template <typename Other>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr void construct_from_other(Other &&other) {
        //this->do_destroy();

        if(other.has_value_impl()) {
            this->construct_value(std::forward<Other>(other).get_unchecked_value_ref());
        } else if(other.has_error_impl()) {
            this->construct_error(std::forward<Other>(other).get_unchecked_error_ref());
        }
    }

private:
    template <typename U, typename Storage, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static U *construct_impl(Storage &s, Args &&... a) noexcept(std::is_nothrow_constructible<U, Args...>::value) {
        return new (static_cast<void *>(std::addressof(s))) U(std::forward<Args>(a)...);
    }
};

template <typename T, typename E, bool ValueIsDefaultConstructible>
class default_constructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructible_base<T, E, true> : public deep::core::detail::expected_impl::constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr default_constructible_base() noexcept(std::is_nothrow_default_constructible<T>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(const default_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~default_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(const default_constructible_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructible_base<T, E, false> : public deep::core::detail::expected_impl::constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    default_constructible_base() = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(const default_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~default_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(const default_constructible_base &) = default;
};

template <typename T, typename E>
using default_constructible_base_t = deep::core::detail::expected_impl::default_constructible_base<T, E, std::is_default_constructible<T>::value>;

template <typename T, typename E, bool IsMoveConstructible, bool IsTriviallyMoveConstructible>
class move_constructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructible_base<T, E, true, true> : public deep::core::detail::expected_impl::default_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base(move_constructible_base &&) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base(const move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(const move_constructible_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructible_base<T, E, true, false> : public deep::core::detail::expected_impl::default_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_constructible_base(move_constructible_base &&other) noexcept(std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_constructible<E>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(std::move(other));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base(const move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(const move_constructible_base &) = default;
};

template <typename T, typename E, bool IsTriviallyMoveConstructible>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructible_base<T, E, false, IsTriviallyMoveConstructible> : public deep::core::detail::expected_impl::default_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base() = default;
    move_constructible_base(move_constructible_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base(const move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(const move_constructible_base &) = default;
};

template <typename T, typename E>
using move_constructible_base_t = deep::core::detail::expected_impl::move_constructible_base<
                                      T,
                                      E,
                                      std::is_move_constructible<T>::value && std::is_move_constructible<E>::value,
                                      std::is_trivially_move_constructible<T>::value && std::is_trivially_move_constructible<E>::value
                                  >;

template <typename T, typename E, bool IsCopyConstructible, bool IsTriviallyCopyConstructible>
class copy_constructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructible_base<T, E, true, true> : public deep::core::detail::expected_impl::move_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base(copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base(const copy_constructible_base &) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(const copy_constructible_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructible_base<T, E, true, false> : public deep::core::detail::expected_impl::move_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base(copy_constructible_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_constructible_base(const copy_constructible_base &other) noexcept(std::is_nothrow_copy_constructible<T>::value && std::is_nothrow_copy_constructible<E>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(other);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(const copy_constructible_base &) = default;
};

template <typename T, typename E, bool IsTriviallyCopyConstructible>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructible_base<T, E, false, IsTriviallyCopyConstructible> : public deep::core::detail::expected_impl::move_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base(copy_constructible_base &&) = default;
    copy_constructible_base(const copy_constructible_base &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(const copy_constructible_base &) = default;
};

template <typename T, typename E>
using copy_constructible_base_t = deep::core::detail::expected_impl::copy_constructible_base<
                                      T,
                                      E,
                                      std::is_copy_constructible<T>::value && std::is_copy_constructible<E>::value,
                                      std::is_trivially_copy_constructible<T>::value && std::is_trivially_copy_constructible<E>::value
                                  >;

template <typename T, typename E, bool EnableMoveAssignment>
class move_assignable_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignable_base<T, E, true> : public deep::core::detail::expected_impl::copy_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(const move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base &operator=(move_assignable_base &&other) noexcept(deep::core::conjunction<
                                                                                                                             std::is_nothrow_move_constructible<T>,
                                                                                                                             std::is_nothrow_move_constructible<E>,
                                                                                                                             std::is_nothrow_move_assignable<T>,
                                                                                                                             std::is_nothrow_move_assignable<E>
                                                                                                                         >::value)
    {
        if(other.has_value_impl()) {
            if(this->has_value_impl()) {
                this->get_unchecked_value_ref() = std::move(other).get_unchecked_value_ref();
            } else if(this->has_error_impl()) {
                if(std::is_nothrow_move_constructible<T>::value) {
                    this->destroy();
                    this->construct_value(std::move(other).get_unchecked_value_ref());
                } else {
                    E tmp(std::move(this->get_unchecked_error_ref()));

                    this->destroy();

                    try {
                        this->construct_value(std::move(other).get_unchecked_value_ref());
                    } catch(...) {
                        this->construct_error(std::move(tmp));
                        throw;
                    }
                }
            } else {
                this->construct_value(std::move(other).get_unchecked_value_ref());
            }
        } else if(other.has_error_impl()) {
            if(this->has_value_impl()) {
                if(std::is_nothrow_move_constructible<E>::value) {
                    this->destroy();
                    this->construct_error(std::move(other).get_unchecked_error_ref());
                } else {
                    T tmp(std::move(this->get_unchecked_value_ref()));

                    this->destroy();

                    try {
                        this->construct_error(std::move(other).get_unchecked_error_ref());
                    } catch(...) {
                        this->construct_value(std::move(tmp));
                        throw;
                    }
                }
            } else if(this->has_error_impl()) {
                this->get_unchecked_error_ref() = std::move(other).get_unchecked_error_ref();
            } else {
                this->construct_error(std::move(other).get_unchecked_error_ref());
            }
        } else {
            this->destroy();
        }

        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base &operator=(const move_assignable_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignable_base<T, E, false> : public deep::core::detail::expected_impl::copy_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(const move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base &operator=(move_assignable_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base &operator=(const move_assignable_base &) = default;
};

template <typename T, typename E>
using move_assignable_base_t = deep::core::detail::expected_impl::move_assignable_base<
                                   T,
                                   E,
                                   deep::core::conjunction<
                                       std::is_move_constructible<T>,
                                       std::is_move_assignable<T>,
                                       std::is_move_constructible<E>,
                                       std::is_move_assignable<E>,
                                       deep::core::disjunction<
                                           std::is_nothrow_move_constructible<T>,
                                           std::is_nothrow_move_constructible<E>
                                       >
                                   >::value
                               >;


template <typename T, typename E, bool EnableCopyAssignment>
class copy_assignable_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignable_base<T, E, true> : public deep::core::detail::expected_impl::move_assignable_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_assignable_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base(copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base(const copy_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base &operator=(copy_assignable_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base &operator=(const copy_assignable_base &other) noexcept(deep::core::conjunction<
                                                                                                                                  std::is_nothrow_copy_assignable<T>,
                                                                                                                                  std::is_nothrow_copy_assignable<E>,
                                                                                                                                  std::is_nothrow_copy_constructible<T>,
                                                                                                                                  std::is_nothrow_copy_constructible<E>
                                                                                                                              >::value)
    {
        if(other.has_value_impl()) {
            if(this->has_value_impl()) {
                this->get_unchecked_value_ref() = other.get_unchecked_value_ref();
            } else if(this->has_error_impl()) {
                if(std::is_nothrow_copy_constructible<T>::value) {
                    this->destroy();
                    this->construct_value(other.get_unchecked_value_ref());
                } else if(std::is_nothrow_move_constructible<T>::value) {
                    T tmp(other.get_unchecked_value_ref());

                    this->destroy();
                    this->construct_value(std::move(tmp));
                } else {
                    E tmp(this->get_unchecked_error_ref());

                    this->destroy();

                    try {
                        this->construct_value(other.get_unchecked_value_ref());
                    } catch(...) {
                        this->construct_error(std::move(tmp));
                        throw;
                    }
                }
            } else {
                this->construct_value(other.get_unchecked_value_ref());
            }
        } else if(other.has_error_impl()) {
            if(this->has_value_impl()) {
                if(std::is_nothrow_copy_constructible<E>::value) {
                    this->destroy();
                    this->construct_error(other.get_unchecked_error_ref());
                } else if(std::is_nothrow_move_constructible<E>::value) {
                    E tmp(other.get_unchecked_error_ref());

                    this->destroy();
                    this->construct_error(std::move(tmp));
                } else {
                    T tmp(this->get_unchecked_value_ref());

                    this->destroy();

                    try {
                        this->construct_error(other.get_unchecked_error_ref());
                    } catch(...) {
                        this->construct_value(std::move(tmp));
                        throw;
                    }
                }
            } else if(this->has_error_impl()) {
                this->get_unchecked_error_ref() = other.get_unchecked_error_ref();
            } else {
                this->construct_error(other.get_unchecked_error_ref());
            }
        } else {
            this->destroy();
        }

        return *this;
    }
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignable_base<T, E, false> : public deep::core::detail::expected_impl::move_assignable_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_assignable_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base(copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base(const copy_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base &operator=(copy_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignable_base &operator=(const copy_assignable_base &) = delete;
};

template <typename T, typename E>
using copy_assignable_base_t = deep::core::detail::expected_impl::copy_assignable_base<
                                   T,
                                   E,
                                   deep::core::conjunction<
                                       std::is_copy_assignable<T>,
                                       std::is_copy_constructible<T>,
                                       std::is_copy_assignable<E>,
                                       std::is_copy_constructible<E>,
                                       deep::core::disjunction<
                                           std::is_nothrow_move_constructible<T>,
                                           std::is_nothrow_move_constructible<E>
                                       >
                                   >::value
                               >;

template <typename T, typename E, bool EnableSwap>
class swappable_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE swappable_base<T, E, true> : public deep::core::detail::expected_impl::copy_assignable_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_assignable_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base(swappable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base(const swappable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~swappable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void swap(swappable_base &other) noexcept(deep::core::conjunction<
                                                                                                deep::core::is_nothrow_swappable<T>,
                                                                                                deep::core::is_nothrow_swappable<E>,
                                                                                                std::is_nothrow_move_constructible<T>,
                                                                                                std::is_nothrow_move_constructible<E>
                                                                                            >::value)
    {
        using std::swap;

        if(other.has_value_impl()) {
            if(this->has_value_impl()) {
                swap(this->get_unchecked_value_ref(), other.get_unchecked_value_ref());
            } else if(this->has_error_impl()) {
                other.swap(*this);
            } else {
                other.swap(*this);
            }
        } else if(other.has_error_impl()) {
            if(this->has_value_impl()) {
                if(std::is_nothrow_move_constructible<E>::value) {
                    E tmp(std::move(other.get_unchecked_error_ref()));

                    other.destroy();

                    try {
                        other.construct_value(std::move(this->get_unchecked_value_ref()));
                    } catch(...) {
                        other.construct_error(std::move(tmp));
                        throw;
                    }

                    this->destroy();
                    this->construct_error(std::move(tmp));
                } else if(std::is_nothrow_move_constructible<T>::value) {
                    T tmp(std::move(this->get_unchecked_value_ref()));

                    this->destroy();

                    try {
                        this->construct_error(std::move(other.get_unchecked_error_ref()));
                    } catch(...) {
                        this->construct_value(std::move(tmp));
                        throw;
                    }

                    other.destroy();
                    other.construct_value(std::move(tmp));
                } else {
                    static_assert(std::is_nothrow_move_constructible<E>::value || std::is_nothrow_move_constructible<T>::value, "O swap deve estar habilitado somente quando ao menos um dos tipos for 'nothrow-move-constructible'");
                }
            } else if(this->has_error_impl()) {
                swap(this->get_unchecked_error_ref(), other.get_unchecked_error_ref());
            } else {
                other.swap(*this);
            }
        } else {
            if(this->has_value_impl()) {
                other.construct_value(std::move(this->get_unchecked_value_ref()));
                this->destroy();
            } else if(this->has_error_impl()) {
                other.construct_error(std::move(this->get_unchecked_error_ref()));
                this->destroy();
            }
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base &operator=(swappable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base &operator=(const swappable_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE swappable_base<T, E, false> : public deep::core::detail::expected_impl::copy_assignable_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_assignable_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base(swappable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base(const swappable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~swappable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base &operator=(swappable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swappable_base &operator=(const swappable_base &) = default;
};

template <typename T, typename E>
using swappable_base_t = deep::core::detail::expected_impl::swappable_base<
                             T,
                             E,
                             deep::core::conjunction<
                                 deep::core::is_swappable<T>,
                                 deep::core::is_swappable<E>,
                                 deep::core::disjunction<
                                     std::is_move_constructible<T>,
                                     std::is_move_constructible<E>
                                 >
                             >::value
                         >;

template <typename TargetExpected, typename SourceValue, typename SourceError, typename QualifiedSourceValue, typename QualifiedSourceError>
struct converting_constructor_properties;

template <typename TargetValue, typename TargetError, typename SourceValue, typename SourceError, typename QualifiedSourceValue, typename QualifiedSourceError>
struct converting_constructor_properties<deep::core::expected<TargetValue, TargetError>, SourceValue, SourceError, QualifiedSourceValue, QualifiedSourceError>
{
    static constexpr bool is_enabled = deep::core::disjunction<
                                           deep::core::conjunction<
                                               std::is_void<TargetValue>,
                                               std::is_void<SourceValue>
                                           >,
                                           deep::core::conjunction<
                                               std::is_constructible<TargetValue, QualifiedSourceValue>,
                                               deep::core::negation<std::is_constructible<TargetValue, deep::core::expected<SourceValue, SourceError> &>>,
                                               deep::core::negation<std::is_constructible<TargetValue, const deep::core::expected<SourceValue, SourceError> &>>,
                                               deep::core::negation<std::is_constructible<TargetValue, deep::core::expected<SourceValue, SourceError> &&>>,
                                               deep::core::negation<std::is_constructible<TargetValue, const deep::core::expected<SourceValue, SourceError> &&>>,
                                               deep::core::negation<std::is_convertible<deep::core::expected<SourceValue, SourceError> &, TargetValue>>,
                                               deep::core::negation<std::is_convertible<const deep::core::expected<SourceValue, SourceError> &, TargetValue>>,
                                               deep::core::negation<std::is_convertible<deep::core::expected<SourceValue, SourceError> &&, TargetValue>>,
                                               deep::core::negation<std::is_convertible<const deep::core::expected<SourceValue, SourceError> &&, TargetValue>>,
                                               std::is_constructible<TargetError, QualifiedSourceError>,
                                               deep::core::negation<std::is_constructible<deep::core::unexpected<TargetError>, deep::core::expected<SourceValue, SourceError> &>>,
                                               deep::core::negation<std::is_constructible<deep::core::unexpected<TargetError>, const deep::core::expected<SourceValue, SourceError> &>>,
                                               deep::core::negation<std::is_constructible<deep::core::unexpected<TargetError>, deep::core::expected<SourceValue, SourceError> &&>>,
                                               deep::core::negation<std::is_constructible<deep::core::unexpected<TargetError>, const deep::core::expected<SourceValue, SourceError> &&>>,
                                               deep::core::negation<std::is_convertible<deep::core::expected<SourceValue, SourceError> &, deep::core::unexpected<TargetError>>>,
                                               deep::core::negation<std::is_convertible<const deep::core::expected<SourceValue, SourceError> &, deep::core::unexpected<TargetError>>>,
                                               deep::core::negation<std::is_convertible<deep::core::expected<SourceValue, SourceError> &&, deep::core::unexpected<TargetError>>>,
                                               deep::core::negation<std::is_convertible<const deep::core::expected<SourceValue, SourceError> &&, deep::core::unexpected<TargetError>>>
                                           >
                                       >::value;

    static constexpr bool must_be_explicit = converting_constructor_properties::is_enabled && deep::core::disjunction<
                                                                                                  deep::core::conjunction<
                                                                                                      deep::core::negation<std::is_void<TargetValue>>,
                                                                                                      deep::core::negation<std::is_void<SourceValue>>,
                                                                                                      deep::core::negation<std::is_convertible<QualifiedSourceValue, TargetValue>>
                                                                                                  >,
                                                                                                  deep::core::negation<
                                                                                                      std::is_convertible<QualifiedSourceError, TargetError>
                                                                                                  >
                                                                                              >::value;

    static constexpr bool must_be_implicit = converting_constructor_properties::is_enabled && !converting_constructor_properties::must_be_explicit;
};

template <typename TargetExpected, typename SourceValue, typename SourceError>
struct converting_move_constructor_properties : deep::core::detail::expected_impl::converting_constructor_properties<
                                                    TargetExpected,
                                                    SourceValue,
                                                    SourceError,
                                                    SourceValue &&,
                                                    SourceError &&
                                                >
{
};

template <typename TargetExpected, typename SourceValue, typename SourceError>
struct converting_copy_constructor_properties : deep::core::detail::expected_impl::converting_constructor_properties<
                                                    TargetExpected,
                                                    SourceValue,
                                                    SourceError,
                                                    const SourceValue &,
                                                    const SourceError &
                                                >
{
};

///template <typename T, typename E>
///class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_base_t : public deep::core::detail::expected_impl::swappable_base_t<
///                                                                       std::conditional_t<std::is_void<T>::value, deep::core::detail::expected_impl::cv_void_type, T>,
///                                                                       E
///                                                                   >
///{
///    using base_type = deep::core::detail::expected_impl::swappable_base_t<
///                          std::conditional_t<std::is_void<T>::value, deep::core::detail::expected_impl::cv_void_type, T>,
///                          E
///                      >;
///
///    template <typename U, typename G>
///    struct converting_move_constructor_properties {
///        static constexpr bool is_enabled = deep::core::disjunction<
///                                               deep::core::conjunction<
///                                                   std::is_void<T>,
///                                                   std::is_void<U>
///                                               >,
///                                               deep::core::conjunction<
///                                                   std::is_constructible<T, U &&>,
///                                                   deep::core::negation<std::is_constructible<T, deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<T, deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &, T>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &, T>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &&, T>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &&, T>>,
///                                                   std::is_constructible<E, G &&>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &, deep::core::unexpected<E>>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &, deep::core::unexpected<E>>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &&, deep::core::unexpected<E>>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &&, deep::core::unexpected<E>>>
///                                               >
///                                           >::value;
///
///        static constexpr bool must_be_explicit = converting_move_constructor_properties::is_enabled && deep::core::disjunction<
///                                                                                                           deep::core::conjunction<
///                                                                                                               deep::core::negation<std::is_void<T>>,
///                                                                                                               deep::core::negation<std::is_void<U>>,
///                                                                                                               deep::core::negation<std::is_convertible<U &&, T>>
///                                                                                                           >,
///                                                                                                           deep::core::negation<
///                                                                                                               std::is_convertible<G &&, E>
///                                                                                                           >
///                                                                                                       >::value;
///
///        static constexpr bool must_be_implicit = converting_move_constructor_properties::is_enabled && !converting_move_constructor_properties::must_be_explicit;
///    };
///
///    template <typename U, typename G>
///    struct converting_copy_constructor_properties {
///        static constexpr bool is_enabled = deep::core::disjunction<
///                                               deep::core::conjunction<
///                                                   std::is_void<T>,
///                                                   std::is_void<U>
///                                               >,
///                                               deep::core::conjunction<
///                                                   std::is_constructible<T, const U &>,
///                                                   deep::core::negation<std::is_constructible<T, deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<T, deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_constructible<T, const deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &, T>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &, T>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &&, T>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &&, T>>,
///                                                   std::is_constructible<E, const G &>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &>>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_constructible<deep::core::unexpected<E>, const deep::core::expected<U, G> &&>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &, deep::core::unexpected<E>>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &, deep::core::unexpected<E>>>,
///                                                   deep::core::negation<std::is_convertible<deep::core::expected<U, G> &&, deep::core::unexpected<E>>>,
///                                                   deep::core::negation<std::is_convertible<const deep::core::expected<U, G> &&, deep::core::unexpected<E>>>
///                                               >
///                                           >::value;
///
///        static constexpr bool must_be_explicit = converting_copy_constructor_properties::is_enabled && deep::core::disjunction<
///                                                                                                           deep::core::conjunction<
///                                                                                                               deep::core::negation<std::is_void<T>>,
///                                                                                                               deep::core::negation<std::is_void<U>>,
///                                                                                                               deep::core::negation<std::is_convertible<const U &, T>>
///                                                                                                           >,
///                                                                                                           deep::core::negation<
///                                                                                                               std::is_convertible<const G &, E>
///                                                                                                           >
///                                                                                                       >::value;
///
///        static constexpr bool must_be_implicit = converting_copy_constructor_properties::is_enabled && !converting_copy_constructor_properties::must_be_explicit;
///    };
///
///    template <typename U>
///    struct value_constructor_properties {
///        static constexpr bool is_enabled = deep::core::conjunction<
///                                               deep::core::negation<std::is_void<T>>,
///                                               std::is_constructible<T, U &&>,
///                                               deep::core::negation<std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>>,
///                                               deep::core::negation<std::is_same<deep::core::remove_cvref_t<U>, deep::core::expected<T, E>>>,
///                                               deep::core::negation<std::is_same<deep::core::remove_cvref_t<U>, deep::core::unexpected<E>>>
///                                           >::value;
///
///        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
///        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && !value_constructor_properties::must_be_explicit;
///    };
///
///public:
///    using value_type = T;
///    using error_type = E;
///    using unexpected_type = deep::core::unexpected<E>;
///
///    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_base_t() = default;
///    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_base_t(error_base_t &&) = default;
///    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_base_t(const error_base_t &) = default;
///    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~error_base_t() = default;
///
///    template <
///        typename U,
///        typename G,
///        std::enable_if_t<converting_move_constructor_properties<U, G>::must_be_explicit, int> = 0
///    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr error_base_t(deep::core::expected<U, G> &&other)
///        : base_type(deep::core::detail::expected_impl::none_t{})
///    {
///        this->construct_from_other(std::move(other));
///    }
///
///    template <
///        typename U,
///        typename G,
///        std::enable_if_t<converting_move_constructor_properties<U, G>::must_be_implicit, int> = 0
///    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr error_base_t(deep::core::expected<U, G> &&other)
///        : base_type(deep::core::detail::expected_impl::none_t{})
///    {
///        this->construct_from_other(std::move(other));
///    }
///
///    template <
///        typename U,
///        typename G,
///        std::enable_if_t<converting_copy_constructor_properties<U, G>::must_be_explicit, int> = 0
///    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr error_base_t(const deep::core::expected<U, G> &other)
///        : base_type(deep::core::detail::expected_impl::none_t{})
///    {
///        this->construct_from_other(other);
///    }
///
///    template <
///        typename U,
///        typename G,
///        std::enable_if_t<converting_copy_constructor_properties<U, G>::must_be_implicit, int> = 0
///    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr error_base_t(const deep::core::expected<U, G> &other)
///        : base_type(deep::core::detail::expected_impl::none_t{})
///    {
///        this->construct_from_other(other);
///    }
///
///    template <typename U = T>
///    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit error_base_t(U &&value)
///
///    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_base_t &operator=(error_base_t &&) = default;
///    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS error_base_t &operator=(const error_base_t &) = default;
///};

#else
struct none_t {};
struct value_t {};
struct error_t {};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE base_t
{

    static constexpr std::size_t value_index = 0;
    static constexpr std::size_t error_index = 1;
public:
    using storage_type = deep::core::detail::visitable_union<T, E>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit base_t(deep::core::detail::expected_impl::none_t) noexcept
        : storage_(deep::core::detail::visitable_union_impl::valueless_t{})
    {
    }

    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit base_t(deep::core::detail::expected_impl::value_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
    //    : storage_(deep::core::in_place_index_t<base_t::value_index>{}, std::forward<Args>(a)...)
    //{
    //}
    //
    //template <typename... Args>
    //DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit base_t(deep::core::detail::expected_impl::error_t, Args &&... a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
    //    : storage_(deep::core::in_place_index_t<base_t::error_index>{}, std::forward<Args>(a)...)
    //{
    //}

    base_t() = delete;
    base_t(base_t &&) = delete;
    base_t(const base_t &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~base_t() = default;

    //DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool is_valueless() const noexcept {
    //    return this->storage_.is_valueless();
    //}

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_value_impl() const noexcept {
        return this->storage_.get_index() == base_t::value_index;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool has_error_impl() const noexcept {
        return this->storage_.get_index() == base_t::error_index;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr base_t::storage_type &get_storage() & noexcept {
        return this->storage_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const base_t::storage_type &get_storage() const & noexcept {
        return this->storage_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr base_t::storage_type &&get_storage() && noexcept {
        return std::move(this->storage_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const base_t::storage_type &&get_storage() const && noexcept {
        return std::move(this->storage_);
    }

    base_t &operator=(base_t &&) = delete;
    base_t &operator=(const base_t &) = delete;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr auto get_index() const noexcept {
        return this->storage_.get_index();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool reset_index(typename base_t::storage_type::index_info::type idx = base_t::storage_type::index_info::npos_value) noexcept {
        return this->storage_.set_index(idx);
    }

private:
    base_t::storage_type storage_;
};

//template <typename Func>
//struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE value_base_visitor
//{
//    Func &&f_;
//
//    template <typename... Alternatives>
//    constexpr decltype(auto) operator()(Alternatives &&... alt) const {
//        return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(this->f_), std::forward<Alternatives>(alt).value_...);
//    }
//};
//
//template <typename Func, typename... Bases>
//DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline decltype(auto) visit_base_value(Func &&f, Bases &&... b)
//{
//    return deep::core::detail::visit_union_alternative(
//               deep::core::detail::expected_impl::value_base_visitor<Func>{std::forward<Func>(f)},
//               std::forward<Bases>(b).get_storage()...
//           );
//}
//
//template <typename Func, typename... Bases>
//DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline decltype(auto) visit_base_value_at(std::size_t index, Func &&f, Bases &&... b)
//{
//    return deep::core::detail::visit_union_alternative_at(
//               index,
//               deep::core::detail::expected_impl::value_base_visitor<Func>{std::forward<Func>(f)},
//               std::forward<Bases>(b).get_storage()...
//           );
//}

template <typename Func, typename... Bases>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline decltype(auto) visit_base_alternative(Func &&f, Bases &&... b)
{
    return deep::core::detail::visit_union_alternative(std::forward<Func>(f), std::forward<Bases>(b).get_storage()...);
}

template <typename Func, typename... Bases>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline decltype(auto) visit_base_alternative_at(std::size_t index, Func &&f, Bases &&... b)
{
    return deep::core::detail::visit_union_alternative_at(index, std::forward<Func>(f), std::forward<Bases>(b).get_storage()...);
}

template <typename T, typename E, bool IsDestructible, bool IsTriviallyDestructible>
class destructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructible_base<T, E, true, false> : public deep::core::detail::expected_impl::base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(const destructible_base &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructible_base() {
        this->destroy();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(const destructible_base &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void destroy() noexcept {
        if(!this->has_value_impl() && !this->has_error_impl())
            return;

        deep::core::detail::expected_impl::visit_base_alternative([](auto &alt) {
                                                                      using alternative_type = deep::core::remove_cvref_t<decltype(alt)>;
                                                                      alt.~alternative_type();
                                                                  }, *this);

        this->reset_index();
    }
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructible_base<T, E, true, true> : public deep::core::detail::expected_impl::base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base(const destructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(destructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible_base &operator=(const destructible_base &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void destroy() noexcept {
        this->reset_index();
    }
};

template <typename T, typename E>
using destructible_base_t = deep::core::detail::expected_impl::destructible_base<
                                T,
                                E,
                                std::is_destructible<T>::value && std::is_destructible<E>::value,
                                std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value
                            >;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE constructible_base_t : public deep::core::detail::expected_impl::destructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::destructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t(constructible_base_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t(const constructible_base_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~constructible_base_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t &operator=(constructible_base_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_base_t &operator=(const constructible_base_t &) = default;

protected:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto &construct_value(Args &&... a) {
        return constructible_base_t::construct_impl<constructible_base_t::value_index>(this->get_storage(), std::forward<Args>(a)...);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto &construct_error(Args &&... a) {
        return constructible_base_t::construct_impl<constructible_base_t::error_index>(this->get_storage(), std::forward<Args>(a)...);
    }

    template <typename Other>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr void construct_from_other(Other &&other) {
        this->do_destroy();

        if(other.has_value_impl() || other.has_error_impl()) {
            deep::core::detail::expected_impl::visit_base_alternative_at(
                other.get_index(),
                [](auto &this_alt, auto &&other_alt) {
                    constructible_base_t::construct_alternative_impl(this_alt, std::forward<decltype(other_alt)>(other_alt).value_);
                },
                *this,
                std::forward<Other>(other)
            );

            this->reset_index(other.get_index());
        }
    }

private:
    template <std::size_t I, typename Storage, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr static auto &construct_impl(Storage &s, Args &&... a) {
        auto &v = constructible_base_t::construct_altenative_impl(s.template get_alternative<I>(), std::forward<Args>(a)...);

        s.set_index(I);

        return v;
    }

    template <std::size_t I, typename Value, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr static auto &construct_alternative_impl(deep::core::detail::visitable_union_impl::alternative<Value, I> &alt, Args &&... a) {
        new (static_cast<void *>(std::addressof(alt))) std::remove_reference_t<decltype(alt)>(deep::core::in_place_t(), std::forward<Args>(a)...);
        return alt.value_;
    }
};

template <typename T, typename E, bool ValueIsDefaultConstructible>
class default_constructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructible_base<T, E, true> : public deep::core::detail::expected_impl::constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr default_constructible_base() noexcept(std::is_nothrow_default_constructible<T>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(const default_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~default_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(const default_constructible_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_constructible_base<T, E, false> : public deep::core::detail::expected_impl::constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    default_constructible_base() = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base(const default_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~default_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(default_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS default_constructible_base &operator=(const default_constructible_base &) = default;
};

template <typename T, typename E>
using default_constructible_base_t = deep::core::detail::expected_impl::default_constructible_base<T, E, std::is_default_constructible<T>::value>;

template <typename T, typename E, bool IsMoveConstructible>
class move_constructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructible_base<T, E, true> : public deep::core::detail::expected_impl::default_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_constructible_base(move_constructible_base &&other) noexcept(std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_constructible<E>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(std::move(other));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base(const move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(const move_constructible_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructible_base<T, E, false> : public deep::core::detail::expected_impl::default_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::default_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base() = default;
    move_constructible_base(move_constructible_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base(const move_constructible_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(move_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructible_base &operator=(const move_constructible_base &) = default;
};

template <typename T, typename E>
using move_constructible_base_t = deep::core::detail::expected_impl::move_constructible_base<
                                      T,
                                      E,
                                      std::is_move_constructible<T>::value && std::is_move_constructible<E>::value
                                  >;

template <typename T, typename E, bool IsCopyConstructible>
class copy_constructible_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructible_base<T, E, true> : public deep::core::detail::expected_impl::move_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base(copy_constructible_base &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_constructible_base(const copy_constructible_base &other) noexcept(std::is_nothrow_copy_constructible<T>::value && std::is_nothrow_copy_constructible<E>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(other);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(const copy_constructible_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructible_base<T, E, false> : public deep::core::detail::expected_impl::move_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::move_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base(copy_constructible_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base(const copy_constructible_base &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructible_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(copy_constructible_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructible_base &operator=(const copy_constructible_base &) = default;
};

template <typename T, typename E>
using copy_constructible_base_t = deep::core::detail::expected_impl::copy_constructible_base<
                                      T,
                                      E,
                                      std::is_copy_constructible<T>::value && std::is_copy_constructible<E>::value
                                  >;

template <typename T, typename E, bool IsMoveAssignable>
class move_assignable_base;

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignable_base<T, E, true> : public deep::core::detail::expected_impl::copy_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(const move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_assignable_base &operator=(move_assignable_base &&other) noexcept(std::is_nothrow_move_assignable<T>::value && std::is_nothrow_move_constructible<T>::value)
    {
        //if((this->has_value_impl() && other.has_value_impl()) || (this->has_error_impl() && other.has_error_impl())) {
        //    deep::core::detail::expected_impl::visit_base_alternative_at(
        //        this->get_index(),
        //        [](auto &this_alt, auto &&other_alt) {
        //            this_alt.value_ = std::move(other_alt.value_);
        //        },
        //        *this,
        //        std::move(other)
        //    );
        //} else if(this->has_value_impl() && other.has_error_impl()) {
        //    if(std::is_nothrow_move_constructible<E>::value) {
        //        this->destroy();
        //        deep::core::detail::expected_impl::visit_base_alternative([this](auto &&other_alt) {
        //            this->construct_error(std::move(other_alt.value_));
        //        }, std::move(other));
        //    } else {
        //        deep::core::detail::expected_impl::vi
        //    }
        //}
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base &operator=(const move_assignable_base &) = default;
};

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignable_base<T, E, false> : public deep::core::detail::expected_impl::copy_constructible_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::copy_constructible_base_t<T, E>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(move_assignable_base &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base(const move_assignable_base &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignable_base() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base &operator=(move_assignable_base &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignable_base &operator=(const move_assignable_base &) = default;
};

template <typename T, typename E>
using move_assignable_base_t = deep::core::detail::expected_impl::move_assignable_base<
                                   T,
                                   E,
                                   deep::core::conjunction<
                                       std::is_move_constructible<T>,
                                       std::is_move_assignable<T>,
                                       std::is_nothrow_move_constructible<E>,
                                       std::is_nothrow_move_assignable<E>
                                   >::value
                               >;

//enum class alternative_id : unsigned char {
//    none,
//    value,
//    error
//};
//
//template <deep::core::detail::expected_impl::alternative_id ID>
//struct alternative
//{
//    static constexpr deep::core::detail::expected_impl::alternative_id get_id() noexcept {
//        return ID;
//    }
//};
//
//using none_t  = deep::core::detail::expected_impl::alternative<deep::core::detail::expected_impl::alternative_id::none>;
//using value_t = deep::core::detail::expected_impl::alternative<deep::core::detail::expected_impl::alternative_id::value>;
//using error_t = deep::core::detail::expected_impl::alternative<deep::core::detail::expected_impl::alternative_id::error>;
//
//template <typename T, typename E, bool IsTriviallyDestructible>
//union storage;
//
//template <typename T, typename E>
//union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<T, E, true>
//{
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::expected_impl::none_t) noexcept
//        : dummy_()
//    {
//    }
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::detail::expected_impl::value_t, Args &&...a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
//        : value_(std::forward<Args>(a)...)
//    {
//    }
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::detail::expected_impl::error_t, Args &&...a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
//        : error_(std::forward<Args>(a)...)
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(storage &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(const storage &) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~storage() = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;
//
//    unsigned char dummy_;
//    T value_;
//    E error_;
//};
//
//template <typename T, typename E>
//union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<T, E, false>
//{
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::expected_impl::none_t) noexcept
//        : dummy_()
//    {
//    }
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::detail::expected_impl::value_t, Args &&...a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
//        : value_(std::forward<Args>(a)...)
//    {
//    }
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::detail::expected_impl::error_t, Args &&...a) noexcept(std::is_nothrow_constructible<E, Args...>::value)
//        : error_(std::forward<Args>(a)...)
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(storage &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(const storage &) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~storage() {}
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;
//
//    unsigned char dummy_;
//    T value_;
//    E error_;
//};
//
//template <typename T, typename E>
//using storage_t = deep::core::detail::expected_impl::storage<
//                      T,
//                      E,
//                      std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value
//                  >;
//
//template <typename T, typename E>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE base_t
//{
//    using storage_type = deep::core::detail::expected_impl::storage_t<T, E>;
//
//public:
//    template <deep::core::detail::expected_impl::alternative_id ID, typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit base_t(deep::core::detail::expected_impl::alternative<ID>, Args &&... a) noexcept(std::is_nothrow_constructible<deep::core::detail::expected_impl::alternative<N>, Args...>::value)
//        : storage_(deep::core::detail::expected_impl::alternative<ID>{}, std::forward<Args>(a)...),
//          alternative_id_(ID)
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr deep::core::detail::expected_impl::alternative_id get_current_alternative_id() const noexcept {
//        return this->alternative_id_;
//    }
//
//protected:
//    template <deep::core::detail::expected_impl::alternative_id ID>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void set_current_alternative_id(deep::core::detail::expected_impl::alternative<ID>) noexcept {
//        this->alternative_id_ = ID;
//    }
//
//    template <typename Func>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr void run_for_current_alternative(Func &&f) & {
//        switch(this->alternative_id_) {
//        case deep::core::detail::expected_impl::alternative_id::error:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::error_t{}, this->storage_.error_);
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::value:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::value_t{}, this->storage_.value_);
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::none:
//            break;
//        }
//    }
//
//    template <typename Func>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr void run_for_current_alternative(Func &&f) const & {
//        switch(this->alternative_id_) {
//        case deep::core::detail::expected_impl::alternative_id::error:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::error_t{}, this->storage_.error_);
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::value:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::value_t{}, this->storage_.value_);
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::none:
//            break;
//        }
//    }
//
//    template <typename Func>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr void run_for_current_alternative(Func &&f) && {
//        switch(this->alternative_id_) {
//        case deep::core::detail::expected_impl::alternative_id::error:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::error_t{}, std::move(this->storage_.error_));
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::value:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::value_t{}, std::move(this->storage_.value_));
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::none:
//            break;
//        }
//    }
//
//    template <typename Func>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr void run_for_current_alternative(Func &&f) const && {
//        switch(this->alternative_id_) {
//        case deep::core::detail::expected_impl::alternative_id::error:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::error_t{}, std::move(this->storage_.error_));
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::value:
//            deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::expected_impl::value_t{}, std::move(this->storage_.value_));
//            break;
//
//        case deep::core::detail::expected_impl::alternative_id::none:
//            break;
//        }
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_alternative_ref(deep::core::detail::expected_impl::value_t) noexcept {
//        return this->storage_.value_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_alternative_ref(deep::core::detail::expected_impl::value_t) const noexcept {
//        return this->storage_.value_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_alternative_ref(deep::core::detail::expected_impl::error_t) noexcept {
//        return this->storage_.error_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_alternative_ref(deep::core::detail::expected_impl::error_t) const noexcept {
//        return this->storage_.error_;
//    }
//
//    //DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_value_unchecked() noexcept {
//    //    return this->storage_.value_;
//    //}
//    //
//    //DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_value_unchecked() const noexcept {
//    //    return this->storage_.value_;
//    //}
//    //
//    //DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr E &get_error_unchecked() noexcept {
//    //    return this->storage_.error_;
//    //}
//    //
//    //DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const E &get_error_unchecked() const noexcept {
//    //    return this->storage_.error_;
//    //}
//    //
//    ////template <typename Func>
//    ////DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::common_type_t<
//    ////                                                      deep::core::invoke_result_t<Func, T &>,
//    ////                                                      deep::core::invoke_result_t<Func, E &>
//    ////                                                  > visit_current_alternative(Func &&f)
//    ////{
//    ////    if(this->alternative_id_ == deep::core::detail::expected_impl::value_t::get_id())
//    ////        return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), this->storage_.value_);
//    ////
//    ////    if(this->alternative_id_ == deep::core::detail::expected_impl::error_t::get_id())
//    ////        return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), this->storage_.error_);
//    ////}
//    ////
//    ////template <typename Func>
//    ////DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::common_type_t<
//    ////                                                      deep::core::invoke_result_t<Func, T &>,
//    ////                                                      deep::core::invoke_result_t<Func, E &>
//    ////                                                  > visit_current_alternative(Func &&f) const
//    ////{
//    ////    if(this->alternative_id_ == deep::core::detail::expected_impl::value_t::get_id())
//    ////        return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), this->storage_.value_);
//    ////
//    ////    if(this->alternative_id_ == deep::core::detail::expected_impl::error_t::get_id())
//    ////        return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), this->storage_.error_);
//    ////}
//    ////
//    ////template <typename Func, typename... U, typename... G>
//    ////DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto visit_specific_alternative(deep::core::detail::expected_impl::value_t, Func &&f,
//    ////                                                                                         deep::core::detail::expected_impl::base_t<U, G> &... e)
//    ////{
//    ////    return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), e.storage_.value_...);
//    ////}
//    ////
//    ////template <typename Func, typename... U, typename... G>
//    ////DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto visit_specific_alternative(deep::core::detail::expected_impl::value_t, Func &&f,
//    ////                                                                                         const deep::core::detail::expected_impl::base_t<U, G> &... e)
//    ////{
//    ////    return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), e.storage_.value_...);
//    ////}
//    ////
//    ////template <typename Func, typename... U, typename... G>
//    ////DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto visit_specific_alternative(deep::core::detail::expected_impl::error_t, Func &&f,
//    ////                                                                                         deep::core::detail::expected_impl::base_t<U, G> &... e)
//    ////{
//    ////    return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), e.storage_.error_...);
//    ////}
//    ////
//    ////template <typename Func, typename... U, typename... G>
//    ////DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto visit_specific_alternative(deep::core::detail::expected_impl::error_t, Func &&f,
//    ////                                                                                         const deep::core::detail::expected_impl::base_t<U, G> &... e)
//    ////{
//    ////    return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), e.storage_.error_...);
//    ////}
//
//private:
//    base_t::storage_type storage_;
//    deep::core::detail::expected_impl::alternative_id alternative_id_;
//};
//
//template <typename T, typename E, bool IsTriviallyDestructible>
//class destructible;
//
//template <typename T, typename E>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructible<T, E, true> : public deep::core::detail::expected_impl::base_t<T, E>
//{
//    using base_type = deep::core::detail::expected_impl::base_t<T, E>;
//
//public:
//    using base_type::base_type;
//    using base_type::operator=;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible() = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible(destructible &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible(const destructible &) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructible() = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible &operator=(destructible &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible &operator=(const destructible &) = default;
//
//protected:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void destroy() noexcept {
//        this->set_current_alternative_id(deep::core::detail::expected_impl::none_t());
//    }
//};
//
//template <typename T, typename E>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructible<T, E, false> : public deep::core::detail::expected_impl::base_t<T, E>
//{
//    using base_type = deep::core::detail::expected_impl::base_t<T, E>;
//
//public:
//    using base_type::base_type;
//    using base_type::operator=;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible() = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible(destructible &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible(const destructible &) = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructible() {
//        this->destroy();
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible &operator=(destructible &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructible &operator=(const destructible &) = default;
//
//protected:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void destroy() noexcept {
//        //switch(this->get_current_alternative_id()) {
//        //case deep::core::detail::expected_impl::alternative_id::error:
//        //    this->get_error_unchecked().~E();
//        //    break;
//        //
//        //case deep::core::detail::expected_impl::alternative_id::value:
//        //    this->get_value_unchecked().~T();
//        //    break;
//        //
//        //case deep::core::detail::expected_impl::alternative_id::none:
//        //    break;
//        //}
//        this->run_for_current_alternative([](auto, auto &v) {
//            using type = std::remove_cv_t<decltype(v)>;
//            v.~type();
//        });
//
//        this->set_current_alternative_id(deep::core::detail::expected_impl::none_t());
//    }
//};
//
//template <typename T, typename E>
//using destructible_t = deep::core::detail::expected_impl::destructible<
//                           T,
//                           E,
//                           std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value
//                       >;
//
//template <typename T, typename E>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE constructible_t : public deep::core::detail::expected_impl::destructible_t<T, E>
//{
//    using base_type = deep::core::detail::expected_impl::destructible_t<T, E>;
//
//public:
//    using base_type::base_type;
//    using base_type::operator=;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_t() = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_t(constructible_t &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_t(const constructible_t &) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~constructible_t() = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_t &operator=(constructible_t &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructible_t &operator=(const constructible_t &) = default;
//
//protected:
//    template <deep::core::detail::expected_impl::alternative_id ID, typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto &construct_alternative(Args &&... a) {
//
//    }
//
//    template <typename O>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void generic_construct(O &&other) {
//        this->destroy();
//
//        other.run_for_current_alternative([this](auto alt, auto &&v) {
//            new (static_cast<void *>(&this->get_alternative_ref(alt))) deep::core::remove_cvref_t<decltype(v)>(std::forward<decltype(v)>(v));
//
//            this->set_current_alternative_id(alt.get_id());
//        });
//    }
//};
#endif

} /* expected_impl */
} /* detail */

template <typename T, typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected : public deep::core::detail::expected_impl::swappable_base_t<T, E>
{
    using base_type = deep::core::detail::expected_impl::swappable_base_t<T, E>;

    /* FIXME: verify the types */

    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled = deep::core::conjunction<
                                               /* deep::core::negation<std::is_void<T>>, */
                                               std::is_constructible<T, U &&>,
                                               deep::core::negation<std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>>,
                                               deep::core::negation<std::is_same<deep::core::remove_cvref_t<U>, deep::core::expected<T, E>>>,
                                               deep::core::negation<std::is_same<deep::core::remove_cvref_t<U>, deep::core::unexpected<E>>>
                                           >::value;

        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && !value_constructor_properties::must_be_explicit;
    };

public:
    using value_type = T;
    using error_type = E;
    using unexpected_type = deep::core::unexpected<E>;

    expected() = default;
    expected(expected &&) = default;
    expected(const expected &) = default;
    ~expected() = default;

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_move_constructor_properties<expected, U, G>::must_be_explicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr expected(deep::core::expected<U, G> &&other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(std::move(other));
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_move_constructor_properties<expected, U, G>::must_be_implicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::expected<U, G> &&other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(std::move(other));
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_copy_constructor_properties<expected, U, G>::must_be_explicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr expected(const deep::core::expected<U, G> &other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(other);
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_copy_constructor_properties<expected, U, G>::must_be_implicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::expected<U, G> &other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(other);
    }

    template <
        typename U = T,
        std::enable_if_t<value_constructor_properties<U>::must_be_explicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr expected(U &&v) noexcept(std::is_nothrow_constructible<T, U>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_value(std::forward<U>(v));
    }

    template <
        typename U = T,
        std::enable_if_t<value_constructor_properties<U>::must_be_implicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(U &&v) noexcept(std::is_nothrow_constructible<T, U>::value)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_value(std::forward<U>(v));
    }

    expected &operator=(expected &&) = default;
    expected &operator=(const expected &) = default;
};

template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<void, E> : public deep::core::detail::expected_impl::swappable_base_t<deep::core::detail::expected_impl::cv_void_type, E>
{
    using base_type = deep::core::detail::expected_impl::swappable_base_t<deep::core::detail::expected_impl::cv_void_type, E>;

public:
    using value_type = void;
    using error_type = E;
    using unexpected_type = deep::core::unexpected<E>;

    expected() = default;
    expected(expected &&) = default;
    expected(const expected &) = default;
    ~expected() = default;

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_move_constructor_properties<expected, U, G>::must_be_explicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr expected(deep::core::expected<U, G> &&other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(std::move(other));
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_move_constructor_properties<expected, U, G>::must_be_implicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(deep::core::expected<U, G> &&other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(std::move(other));
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_copy_constructor_properties<expected, U, G>::must_be_explicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr expected(const deep::core::expected<U, G> &other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(other);
    }

    template <
        typename U,
        typename G,
        std::enable_if_t<deep::core::detail::expected_impl::converting_copy_constructor_properties<expected, U, G>::must_be_implicit, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr expected(const deep::core::expected<U, G> &other)
        : base_type(deep::core::detail::expected_impl::none_t{})
    {
        this->construct_from_other(other);
    }

    expected &operator=(expected &&) = default;
    expected &operator=(const expected &) = default;
};

template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const void, E> : public deep::core::expected<void, E>
{
    using base_type = deep::core::expected<void, E>;

public:
    using base_type::base_type;
    using base_type::operator=;
};

template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<volatile void, E> : public deep::core::expected<void, E>
{
    using base_type = deep::core::expected<void, E>;

public:
    using base_type::base_type;
    using base_type::operator=;
};

template <typename E>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const volatile void, E> : public deep::core::expected<void, E>
{
    using base_type = deep::core::expected<void, E>;

public:
    using base_type::base_type;
    using base_type::operator=;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

//#include "deep/core/config.hpp"
//#include "deep/core/type_traits.hpp"
//#include "deep/core/utility.hpp"
//#include "deep/core/show_message_and_exit.hpp"
//#include "deep/core/variant.hpp"
//#include "deep/core/functional.hpp"
//
//#include <algorithm>
//#include <new>
//
//namespace deep {
//namespace core {
//DEEPBASE_VERSIONNAMESPACE_BEGIN
//
//template <typename T> class expected;
//template <typename T> class unexpected;
//
//namespace detail {
//namespace expected_impl {
//
//template <typename T>
//struct is_expected_impl : std::false_type {};
//
//template <typename T>
//struct is_expected_impl<deep::core::expected<T>> : std::true_type {};
//
//template <typename T>
//struct is_unexpected_impl : std::false_type {};
//
//template <typename T>
//struct is_unexpected_impl<deep::core::unexpected<T>> : std::true_type {};
//
//template <typename T>
//struct is_expected : deep::core::detail::expected_impl::is_expected_impl<std::remove_cv_t<T>> {};
//
//template <typename T>
//struct is_unexpected : deep::core::detail::expected_impl::is_unexpected_impl<std::remove_cv_t<T>> {};
//
//template <typename T>
//struct is_in_place_type_impl : std::false_type {};
//
//template <typename T>
//struct is_in_place_type_impl<deep::core::in_place_type_t<T>> : std::true_type {};
//
//template <typename T>
//struct is_in_place_type : deep::core::detail::expected_impl::is_in_place_type_impl<std::remove_cv_t<T>> {};
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information
//{
//public:
//    static std::size_t dump_error_info(const T &error, char *buffer, std::size_t buffer_size);
//    static std::uintptr_t get_unique_id() noexcept;
//};
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information<const T> : public deep::core::detail::expected_impl::error_type_information<T> {};
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information<volatile T> : public deep::core::detail::expected_impl::error_type_information<T> {};
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information<const volatile T> : public deep::core::detail::expected_impl::error_type_information<T> {};
//
//#define DEEPBASE_CORE_EXPECTED_DECLARE_ERROR_TYPE_INFORMATION(_m_Visibility, _m_Type) \
//    namespace deep { \
//    namespace core { \
//    DEEPBASE_VERSIONNAMESPACE_BEGIN \
//    namespace detail { \
//    namespace expected_impl { \
//    \
//    template <> \
//    class _m_Visibility error_type_information<_m_Type> \
//    { \
//    public: \
//        static std::size_t dump_error_info(const _m_Type &error, char *buffer, std::size_t buffer_size); \
//        static std::uintptr_t get_unique_id() noexcept; \
//    }; \
//    \
//    } \
//    } \
//    DEEPBASE_VERSIONNAMESPACE_END \
//    } \
//    }
//
//#define DEEPBASE_CORE_EXPECTED_DEFINE_ERROR_TYPE_INFORMATION(_m_Type, _m_DumpErrorFunction) \
//    std::size_t deep::core::detail::expected_impl::error_type_information<_m_Type>::dump_error_info(const _m_Type &error, char *buffer, std::size_t buffer_size) \
//    { \
//        return _m_DumpErrorFunction(error, buffer, buffer_size); \
//    } \
//    \
//    std::uintptr_t deep::core::detail::expected_impl::error_type_information<_m_Type>::get_unique_id() noexcept \
//    { \
//        static unsigned char s_dummy = 0; \
//        return reinterpret_cast<std::uintptr_t>(&s_dummy); \
//    }
//
//class any_storage_handler_parameter;
//
//using any_storage_handler_entry_point_t = void (*)(deep::core::detail::expected_impl::any_storage_handler_parameter &&);
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage
//{
//    static constexpr std::size_t buffer_size      = sizeof(void *) * 2;
//    static constexpr std::size_t buffer_alignment = alignof(void *);
//
//    constexpr any_storage() noexcept : handler_{nullptr}, ptr_{nullptr}
//    {
//    }
//
//    any_storage(any_storage &&) = delete;
//    any_storage(const any_storage &) = delete;
//    ~any_storage() noexcept = default;
//
//    any_storage &operator=(any_storage &&) = delete;
//    any_storage &operator=(const any_storage &) = delete;
//
//    deep::core::detail::expected_impl::any_storage_handler_entry_point_t handler_;
//    union {
//        void *ptr_;
//        alignas(any_storage::buffer_alignment) unsigned char buffer_[any_storage::buffer_size];
//    };
//};
//
//enum class any_storage_handler_action {
//    move_construct,
//    copy_construct,
//    destroy,
//    get_type_id,
//    get_data_pointer,
//    get_const_data_pointer,
//    dump
//};
//
//class DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter
//{
//public:
//    struct move_construct;
//    struct copy_construct;
//    struct destroy;
//    struct get_type_id;
//    struct get_data_pointer;
//    struct get_const_data_pointer;
//    struct dump;
//
//    constexpr deep::core::detail::expected_impl::any_storage_handler_action get_action() const noexcept {
//        return this->action_;
//    }
//
//protected:
//    constexpr explicit any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action a) noexcept
//        : action_{a}
//    {
//    }
//
//private:
//    deep::core::detail::expected_impl::any_storage_handler_action action_;
//};
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::move_construct : deep::core::detail::expected_impl::any_storage_handler_parameter
//{
//    constexpr explicit move_construct(deep::core::detail::expected_impl::any_storage &target, deep::core::detail::expected_impl::any_storage &source) noexcept
//        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::move_construct),
//          target_(&target),
//          source_(&source)
//    {
//    }
//
//    deep::core::detail::expected_impl::any_storage *target_;
//    deep::core::detail::expected_impl::any_storage *source_;
//};
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::copy_construct : deep::core::detail::expected_impl::any_storage_handler_parameter
//{
//    constexpr explicit copy_construct(deep::core::detail::expected_impl::any_storage &target, const deep::core::detail::expected_impl::any_storage &source) noexcept
//        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::copy_construct),
//          target_(&target),
//          source_(&source)
//    {
//    }
//
//    deep::core::detail::expected_impl::any_storage *target_;
//    const deep::core::detail::expected_impl::any_storage *source_;
//};
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::destroy : deep::core::detail::expected_impl::any_storage_handler_parameter
//{
//    constexpr explicit destroy(deep::core::detail::expected_impl::any_storage &s) noexcept
//        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::destroy),
//          storage_(&s)
//    {
//    }
//
//    deep::core::detail::expected_impl::any_storage *storage_;
//};
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::get_type_id : deep::core::detail::expected_impl::any_storage_handler_parameter
//{
//    constexpr explicit get_type_id(std::uintptr_t &id) noexcept
//        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::get_type_id),
//          id_(&id)
//    {
//    }
//
//    std::uintptr_t *id_;
//};
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::get_data_pointer : deep::core::detail::expected_impl::any_storage_handler_parameter
//{
//    constexpr explicit get_data_pointer(deep::core::detail::expected_impl::any_storage &s, void *&ptr) noexcept
//        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::get_data_pointer),
//          pointer_(&ptr),
//          storage_(&s)
//    {
//    }
//
//    void **pointer_;
//    deep::core::detail::expected_impl::any_storage *storage_;
//};
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::get_const_data_pointer : deep::core::detail::expected_impl::any_storage_handler_parameter
//{
//    constexpr explicit get_const_data_pointer(const deep::core::detail::expected_impl::any_storage &s, const void *&ptr) noexcept
//        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::get_const_data_pointer),
//          pointer_(&ptr),
//          storage_(&s)
//    {
//    }
//
//    const void **pointer_;
//    const deep::core::detail::expected_impl::any_storage *storage_;
//};
//
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::dump : deep::core::detail::expected_impl::any_storage_handler_parameter
//{
//    constexpr explicit dump(const deep::core::detail::expected_impl::any_storage &s, char *buffer, std::size_t buffer_size, std::size_t &total_bytes) noexcept
//        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::dump),
//          buffer_(buffer),
//          buffer_size_(buffer_size),
//          total_bytes_(&total_bytes),
//          storage_(&s)
//    {
//    }
//
//    char *buffer_;
//    std::size_t buffer_size_;
//    std::size_t *total_bytes_;
//    const deep::core::detail::expected_impl::any_storage *storage_;
//};
//
//template <typename T, bool MustAllocateDynamically>
//class any_storage_handler_base;
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE any_storage_handler_base<T, false>
//{
//protected:
//    template <typename... Args>
//    static T *allocate(deep::core::detail::expected_impl::any_storage &s, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
//        return new (static_cast<void *>(s.buffer_)) T(std::forward<Args>(a)...);
//    }
//
//    static void move_construct_impl(deep::core::detail::expected_impl::any_storage &target, deep::core::detail::expected_impl::any_storage &source) noexcept {
//        static_assert(std::is_nothrow_move_constructible<T>::value, "Esta especialização não deveria estar sendo utilizada para esta tipo");
//
//        new (static_cast<void *>(target.buffer_)) T(std::move(*any_storage_handler_base::get_memory_block(source)));
//
//        target.handler_ = source.handler_;
//
//        any_storage_handler_base::destroy_impl(source);
//
//        source.handler_ = nullptr;
//    }
//
//    static void destroy_impl(deep::core::detail::expected_impl::any_storage &s) noexcept(std::is_nothrow_destructible<T>::value) {
//        any_storage_handler_base::get_memory_block(s)->~T();
//    }
//
//    static T *get_memory_block(deep::core::detail::expected_impl::any_storage &s) noexcept {
//        return static_cast<T *>(static_cast<void *>(s.buffer_));
//    }
//
//    static const T *get_memory_block(const deep::core::detail::expected_impl::any_storage &s) noexcept {
//        return static_cast<const T *>(static_cast<const void *>(s.buffer_));
//    }
//};
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE any_storage_handler_base<T, true>
//{
//protected:
//    template <typename... Args>
//    static T *allocate(deep::core::detail::expected_impl::any_storage &s, Args &&... a) {
//        T *ptr = new T(std::forward<Args>(a)...);
//
//        s.ptr_ = ptr;
//
//        return ptr;
//    }
//
//    static void move_construct_impl(deep::core::detail::expected_impl::any_storage &target, deep::core::detail::expected_impl::any_storage &source) noexcept {
//        target.ptr_ = source.ptr_;
//        target.handler_ = source.handler_;
//
//        source.ptr_ = nullptr;
//        source.handler_ = nullptr;
//    }
//
//    static void destroy_impl(deep::core::detail::expected_impl::any_storage &s) {
//        delete any_storage_handler_base::get_memory_block(s);
//    }
//
//    static T *get_memory_block(deep::core::detail::expected_impl::any_storage &s) noexcept {
//        return static_cast<T *>(s.ptr_);
//    }
//
//    static const T *get_memory_block(const deep::core::detail::expected_impl::any_storage &s) noexcept {
//        return static_cast<const T *>(s.ptr_);
//    }
//};
//
//template <typename T>
//using any_storage_handler_base_t = deep::core::detail::expected_impl::any_storage_handler_base<
//                                   T,
//                                   std::is_nothrow_move_constructible<T>::value && (sizeof(T) > deep::core::detail::expected_impl::any_storage::buffer_size ||
//                                                                                   alignof(T) > deep::core::detail::expected_impl::any_storage::buffer_alignment)
//                               >;
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE any_storage_handler : public deep::core::detail::expected_impl::any_storage_handler_base_t<T>
//{
//public:
//    template <typename... Args>
//    static T *create(deep::core::detail::expected_impl::any_storage &s, Args &&... a) {
//        T *ptr = any_storage_handler::allocate(s, std::forward<Args>(a)...);
//
//        s.handler_ = &any_storage_handler::handle;
//
//        return ptr;
//    }
//
//private:
//    static void destroy(deep::core::detail::expected_impl::any_storage *s) {
//        any_storage_handler::destroy_impl(*s);
//        s->handler_ = nullptr;
//    }
//
//    static void destroy(deep::core::detail::expected_impl::any_storage_handler_parameter::destroy &&args) {
//        any_storage_handler::destroy(args.storage_);
//    }
//
//    static void move_construct(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct &&args) noexcept {
//        any_storage_handler::move_construct_impl(*args.target_, *args.source_);
//    }
//
//    static void copy_construct(deep::core::detail::expected_impl::any_storage_handler_parameter::copy_construct &&args) {
//        any_storage_handler::create(*args.target_, *any_storage_handler::get_memory_block(*args.source_));
//    }
//
//    static void get_type_id(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id &&args) {
//        *args.id_ = deep::core::detail::expected_impl::error_type_information<T>::get_unique_id();
//    }
//
//    static void get_data_pointer(deep::core::detail::expected_impl::any_storage_handler_parameter::get_data_pointer &&args) {
//        *args.pointer_ = any_storage_handler::get_memory_block(*args.storage_);
//    }
//
//    static void get_data_pointer(deep::core::detail::expected_impl::any_storage_handler_parameter::get_const_data_pointer &&args) {
//        *args.pointer_ = any_storage_handler::get_memory_block(*args.storage_);
//    }
//
//    static void dump_value(deep::core::detail::expected_impl::any_storage_handler_parameter::dump &&args) {
//        *args.total_bytes_ = deep::core::detail::expected_impl::error_type_information<T>::dump_error_info(*any_storage_handler::get_memory_block(*args.storage_),
//                                                                                                           args.buffer_,
//                                                                                                           args.buffer_size_);
//    }
//
//    static void handle(deep::core::detail::expected_impl::any_storage_handler_parameter &&param) {
//        switch(param.get_action()) {
//        case deep::core::detail::expected_impl::any_storage_handler_action::move_construct:
//            any_storage_handler::move_construct(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct &&>(param));
//            break;
//
//        case deep::core::detail::expected_impl::any_storage_handler_action::copy_construct:
//            any_storage_handler::copy_construct(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::copy_construct &&>(param));
//            break;
//
//        case deep::core::detail::expected_impl::any_storage_handler_action::destroy:
//            any_storage_handler::destroy(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::destroy &&>(param));
//            break;
//
//        case deep::core::detail::expected_impl::any_storage_handler_action::get_type_id:
//            any_storage_handler::get_type_id(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id &&>(param));
//            break;
//
//        case deep::core::detail::expected_impl::any_storage_handler_action::get_data_pointer:
//            any_storage_handler::get_data_pointer(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::get_data_pointer &&>(param));
//            break;
//
//        case deep::core::detail::expected_impl::any_storage_handler_action::get_const_data_pointer:
//            any_storage_handler::get_data_pointer(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::get_const_data_pointer &&>(param));
//            break;
//
//        case deep::core::detail::expected_impl::any_storage_handler_action::dump:
//            any_storage_handler::dump_value(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::dump &&>(param));
//            break;
//        }
//    }
//};
//
//template <typename T>
//using any_storage_handler_t = deep::core::detail::expected_impl::any_storage_handler<T>;
//
//class any_error;
//
//template <typename T> T *any_error_cast(deep::core::detail::expected_impl::any_error *) noexcept;
//template <typename T> const T *any_error_cast(const deep::core::detail::expected_impl::any_error *) noexcept;
//
//class DEEPBASE_CORE_VISIBILITY_HIDDEN any_error
//{
//public:
//    constexpr any_error() noexcept = default;
//
//    any_error(any_error &&other) noexcept
//        : any_error()
//    {
//        if(other.has_value())
//            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(this->storage_, other.storage_));
//    }
//
//    any_error(const any_error &other)
//        : any_error()
//    {
//        if(other.has_value())
//            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::copy_construct(this->storage_, other.storage_));
//    }
//
//    ~any_error() {
//        this->reset();
//    }
//
//    template <
//        typename T,
//        typename VT = std::decay_t<T>,
//        std::enable_if_t<
//            !std::is_same<VT, any_error>::value && !deep::core::detail::expected_impl::is_in_place_type<VT>::value && std::is_copy_constructible<VT>::value,
//            int
//        > = 0
//    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any_error(T &&value)
//    {
//        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<T>(value));
//    }
//
//    template <
//        typename T,
//        typename... Args,
//        typename VT = std::decay_t<T>,
//        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, Args...>::value, int> = 0
//    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any_error(deep::core::in_place_type_t<T>, Args &&... a)
//    {
//        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<Args>(a)...);
//    }
//
//    template <
//        typename T,
//        typename U,
//        typename... Args,
//        typename VT = std::decay_t<T>,
//        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, std::initializer_list<U> &, Args...>::value, int> = 0
//    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any_error(deep::core::in_place_type_t<T>, std::initializer_list<U> ilist, Args &&... a)
//    {
//        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, ilist, std::forward<Args>(a)...);
//    }
//
//    template <
//        typename T,
//        typename... Args,
//        typename VT = std::decay_t<T>,
//        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, Args...>::value, int> = 0
//    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE VT &emplace(Args &&... a)
//    {
//        this->reset();
//        return *deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<Args>(a)...);
//    }
//
//    template <
//        typename T,
//        typename U,
//        typename... Args,
//        typename VT = std::decay_t<T>,
//        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, std::initializer_list<U> &, Args...>::value, int> = 0
//    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE VT &emplace(std::initializer_list<U> ilist, Args &&... a)
//    {
//        this->reset();
//        return *deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, ilist, std::forward<Args>(a)...);
//    }
//
//    void reset() noexcept
//    {
//        if(this->has_value())
//            this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::destroy(this->storage_));
//    }
//
//    void swap(any_error &other) noexcept
//    {
//        if(this == &other)
//            return;
//
//        if(this->has_value() && other.has_value()) {
//            deep::core::detail::expected_impl::any_storage tmp;
//
//            this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(tmp, this->storage_));
//            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(this->storage_, other.storage_));
//            tmp.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(other.storage_, tmp));
//        } else if(this->has_value()) {
//            this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(other.storage_, this->storage_));
//        } else if(other.has_value()) {
//            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(this->storage_, other.storage_));
//        }
//    }
//
//    /*
//    * TODO: Criar macro para ser possível utilizar o constexpr aqui no GCC < 7.2 (e nos outros
//    *       compiladores que suportam). Para mais informações ver:
//    *
//    *           + https://gcc.gnu.org/bugzilla/show_bug.cgi?id=66297
//    *           + http://www.open-std.org/jtc1/sc22/wg21/docs/cwg_defects.html#1684
//    *           + https://clang.llvm.org/cxx_dr_status.html
//    */
//    /*constexpr*/ bool has_value() const noexcept {
//        return this->storage_.handler_ != nullptr;
//    }
//
//    //std::uintptr_t get_unique_type_id() const noexcept {
//    //    std::uintptr_t id = 0;
//    //
//    //    if(this->has_value())
//    //        this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id(id));
//    //
//    //    return id;
//    //}
//
//    std::size_t dump(char *buffer, std::size_t buffer_size) const {
//        if(!this->has_value())
//            return 0;
//
//        std::size_t total_bytes;
//
//        this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::dump(this->storage_, buffer, buffer_size, total_bytes));
//
//        return total_bytes;
//    }
//
//    any_error &operator=(any_error &&other) noexcept {
//        any_error(std::move(other)).swap(*this);
//        return *this;
//    }
//
//    any_error &operator=(const any_error &other) {
//        any_error(other).swap(*this);
//        return *this;
//    }
//
//    template <
//        typename T,
//        typename VT = std::decay_t<T>,
//        std::enable_if_t<!std::is_same<VT, any_error>::value && std::is_copy_constructible<VT>::value, int> = 0
//    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE any_error &operator=(T &&value) {
//        this->reset();
//        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<T>(value));
//        return *this;
//    }
//
//private:
//    template <typename T>
//    friend T *deep::core::detail::expected_impl::any_error_cast(any_error *) noexcept;
//
//    template <typename T>
//    friend const T *deep::core::detail::expected_impl::any_error_cast(const any_error *) noexcept;
//
//
//    deep::core::detail::expected_impl::any_storage storage_;
//};
//
//template <typename T, typename... Args>
//DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE deep::core::detail::expected_impl::any_error make_any_error(Args &&... a)
//{
//    return deep::core::detail::expected_impl::any_error(deep::core::in_place_type_t<T>{}, std::forward<Args>(a)...);
//}
//
//template <typename T, typename U, typename... Args>
//DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE deep::core::detail::expected_impl::any_error make_any_error(std::initializer_list<U> ilist, Args &&... a)
//{
//    return deep::core::detail::expected_impl::any_error(deep::core::in_place_type_t<T>{}, ilist, std::forward<Args>(a)...);
//}
//
//template <typename T>
//DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline T *any_error_cast(deep::core::detail::expected_impl::any_error *any) noexcept
//{
//    if(any == nullptr || !any->has_value())
//        return nullptr;
//
//    std::uintptr_t id;
//
//    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id(id));
//
//    if(id != deep::core::detail::expected_impl::error_type_information<T>::get_unique_id())
//        return nullptr;
//
//    void *ptr;
//
//    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_data_pointer(any->storage_, ptr));
//
//    return static_cast<T *>(ptr);
//}
//
//template <typename T>
//DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline const T *any_error_cast(const deep::core::detail::expected_impl::any_error *any) noexcept
//{
//    if(any == nullptr || !any->has_value())
//        return nullptr;
//
//    std::uintptr_t id;
//
//    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id(id));
//
//    if(id != deep::core::detail::expected_impl::error_type_information<T>::get_unique_id())
//        return nullptr;
//
//    const void *ptr;
//
//    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_const_data_pointer(any->storage_, ptr));
//
//    return static_cast<const T *>(ptr);
//}
//
//} /* expected_impl */
//
//class DEEPBASE_CORE_VISIBILITY_HIDDEN expected_error_handle
//{
//public:
//    expected_error_handle() = delete;
//    expected_error_handle(expected_error_handle &&) = default;
//    expected_error_handle(const expected_error_handle &) = delete;
//    ~expected_error_handle() = default;
//
//    expected_error_handle &operator=(expected_error_handle &&) = default;
//    expected_error_handle &operator=(const expected_error_handle &) = delete;
//
//private:
//    template <typename>
//    friend class deep::core::expected;
//
//    explicit expected_error_handle(deep::core::detail::expected_impl::any_error &&e)
//        : error_(std::move(e))
//    {
//    }
//
//    explicit expected_error_handle(const deep::core::detail::expected_impl::any_error &e)
//        : error_(e)
//    {
//    }
//
//    deep::core::detail::expected_impl::any_error error_;
//};
//
//} /* detail */
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE unexpected
//{
//    template <typename U>
//    struct value_constructor_properties {
//        static constexpr bool is_enabled = std::is_constructible<T, U &&>::value &&
//                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
//                                           !deep::core::detail::expected_impl::is_unexpected<deep::core::remove_cvref_t<U>>::value;
//
//        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
//        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && std::is_convertible<U &&, T>::value;
//    };
//
//    /* Manter esta lista sincronizada com a lista do deep::core::expected */
//    static_assert(!std::is_array<T>::value, "T cannot be an array");
//    static_assert(!std::is_reference<T>::value, "T cannot be a reference");
//    static_assert(!std::is_function<T>::value, "T cannot be a function");
//
//public:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected() = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected(unexpected &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected(const unexpected &) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~unexpected() = default;
//
//    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_explicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(U &&value) noexcept(std::is_nothrow_constructible<T, U &&>::value)
//        : value_(std::forward<U>(value))
//    {
//    }
//
//    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_implicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr unexpected(U &&value) noexcept(std::is_nothrow_constructible<T, U &&>::value)
//        : value_(std::forward<U>(value))
//    {
//    }
//
//    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args...>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
//        : value_(std::forward<Args>(a)...)
//    {
//    }
//
//    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args &&...>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a) noexcept(std::is_nothrow_constructible<T, std::initializer_list<U> &, Args...>::value)
//        : value_(ilist, std::forward<Args>(a)...)
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_value() & noexcept {
//        return this->value_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_value() const & noexcept {
//        return this->value_;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&get_value() && noexcept {
//        return std::move(this->value_);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&get_value() const && noexcept {
//        return std::move(this->value_);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected &operator=(unexpected &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected &operator=(const unexpected &) = default;
//
//private:
//    T value_;
//};
//
//template <typename T>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected
//{
//    template <typename U>
//    struct value_constructor_properties {
//        static constexpr bool is_enabled = std::is_constructible<T, U &&>::value &&
//                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
//                                           !deep::core::detail::expected_impl::is_expected<deep::core::remove_cvref_t<U>>::value &&
//                                           !deep::core::detail::expected_impl::is_unexpected<deep::core::remove_cvref_t<U>>::value;
//
//        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
//        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && std::is_convertible<U &&, T>::value;
//    };
//
//    template <typename U>
//    struct converting_void_constructor_properties {
//        static constexpr bool is_enabled = std::is_void<U>::value && std::is_default_constructible<T>::value;
//    };
//
//    template <typename U, typename Q>
//    struct converting_constructor_properties_impl {
//        static constexpr bool is_enabled = !std::is_void<U>::value &&
//                                           std::is_constructible<T, Q>::value &&
//                                           !std::is_constructible<T, deep::core::expected<U> &>::value &&
//                                           !std::is_constructible<T, const deep::core::expected<U> &>::value &&
//                                           !std::is_constructible<T, deep::core::expected<U> &&>::value &&
//                                           !std::is_constructible<T, const deep::core::expected<U> &&>::value &&
//                                           !std::is_convertible<deep::core::expected<U> &, T>::value &&
//                                           !std::is_convertible<const deep::core::expected<U> &, T>::value &&
//                                           !std::is_convertible<deep::core::expected<U> &&, T>::value &&
//                                           !std::is_convertible<const deep::core::expected<U> &&, T>::value;
//
//        static constexpr bool must_be_explicit = converting_constructor_properties_impl::is_enabled && !std::is_convertible<Q, T>::value;
//        static constexpr bool must_be_implicit = converting_constructor_properties_impl::is_enabled && std::is_convertible<Q, T>::value;
//    };
//
//    template <typename U>
//    struct converting_move_constructor_properties : converting_constructor_properties_impl<U, U &&> {};
//
//    template <typename U>
//    struct converting_copy_constructor_properties : converting_constructor_properties_impl<U, const U &> {};
//
//    template <typename U>
//    struct perfect_forwarded_assignment_properties {
//        static constexpr bool is_enabled = !deep::core::detail::expected_impl::is_expected<deep::core::remove_cvref_t<U>>::value &&
//                                           !deep::core::detail::expected_impl::is_unexpected<deep::core::remove_cvref_t<U>>::value &&
//                                           !deep::core::conjunction<std::is_scalar<T>, std::is_same<T, std::decay_t<U>>>::value &&
//                                           std::is_constructible<T, U>::value &&
//                                           std::is_assignable<T &, U>::value;
//    };
//
//    template <typename U>
//    struct converting_void_assignment_properties {
//        static constexpr bool is_enabled = std::is_void<U>::value && std::is_default_constructible<T>::value;
//    };
//
//    template <typename U, typename Q>
//    struct converting_assignment_properties_impl {
//        static constexpr bool is_enabled = !std::is_void<U>::value &&
//                                           std::is_convertible<T, Q>::value &&
//                                           std::is_assignable<T &, Q>::value &&
//                                           !std::is_constructible<T, deep::core::expected<U> &>::value &&
//                                           !std::is_constructible<T, const deep::core::expected<U> &>::value &&
//                                           !std::is_constructible<T, deep::core::expected<U> &&>::value &&
//                                           !std::is_constructible<T, const deep::core::expected<U> &&>::value &&
//                                           !std::is_convertible<deep::core::expected<U> &, T>::value &&
//                                           !std::is_convertible<const deep::core::expected<U> &, T>::value &&
//                                           !std::is_convertible<deep::core::expected<U> &&, T>::value &&
//                                           !std::is_convertible<const deep::core::expected<U> &&, T>::value &&
//                                           !std::is_assignable<T &, deep::core::expected<U> &>::value &&
//                                           !std::is_assignable<T &, const deep::core::expected<U> &>::value &&
//                                           !std::is_assignable<T &, deep::core::expected<U> &&>::value &&
//                                           !std::is_assignable<T &, const deep::core::expected<U> &&>::value;
//    };
//
//    template <typename U>
//    struct converting_move_assignment_properties : converting_assignment_properties_impl<U, U &&> {};
//
//    template <typename U>
//    struct converting_copy_assignment_properties : converting_assignment_properties_impl<U, const U &> {};
//
//    /* Manter esta lista sincronizada com a lista do deep::core::unexpected */
//    static_assert(!std::is_array<T>::value, "T cannot be an array");
//    static_assert(!std::is_reference<T>::value, "T cannot be a reference");
//    static_assert(!std::is_function<T>::value, "T cannot be a function");
//
//public:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = delete;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected() = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(deep::core::detail::expected_error_handle &&h)
//    {
//        this->emplace_error(std::move(h.error_));
//    }
//
//    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_explicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(U &&value)
//    {
//        this->emplace_value(std::forward<U>(value));
//    }
//
//    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_implicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(U &&value)
//    {
//        this->emplace_value(std::forward<U>(value));
//    }
//
//    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args...>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::in_place_t, Args &&... a)
//    {
//        this->emplace_value(std::forward<Args>(a)...);
//    }
//
//    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args...>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a)
//    {
//        this->emplace_value(ilist, std::forward<Args>(a)...);
//    }
//
//    template <typename U, std::enable_if_t<converting_move_constructor_properties<U>::must_be_explicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::expected<U> &&other)
//    {
//        if(other.has_error())
//            this->emplace_error(std::move(*other.get_any_error()));
//        else
//            this->emplace_value(std::move(*other.get_value()));
//    }
//
//    template <typename U, std::enable_if_t<converting_move_constructor_properties<U>::must_be_implicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::expected<U> &&other)
//    {
//        if(other.has_error())
//            this->emplace_error(std::move(*other.get_any_error()));
//        else
//            this->emplace_value(std::move(*other.get_value()));
//    }
//
//    template <typename U, std::enable_if_t<converting_copy_constructor_properties<U>::must_be_explicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(const deep::core::expected<U> &other)
//    {
//        if(other.has_error())
//            this->emplace_error(*other.get_any_error());
//        else
//            this->emplace_value(*other.get_value());
//    }
//
//    template <typename U, std::enable_if_t<converting_copy_constructor_properties<U>::must_be_implicit, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::expected<U> &other)
//    {
//        if(other.has_error())
//            this->emplace_error(*other.get_any_error());
//        else
//            this->emplace_value(*other.get_value());
//    }
//
//    template <typename U, std::enable_if_t<converting_void_constructor_properties<U>::is_enabled, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::expected<U> &&other)
//    {
//        if(other.has_error())
//            this->emplace_error(std::move(*other.get_any_error()));
//        else
//            this->emplace_value(U{});
//    }
//
//    template <typename U, std::enable_if_t<converting_void_constructor_properties<U>::is_enabled, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::expected<U> &other)
//    {
//        if(other.has_error())
//            this->emplace_error(*other.get_any_error());
//        else
//            this->emplace_value(U{});
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::unexpected<E> &&u)
//        : storage_(deep::core::in_place_index_t<2>{}, std::move(u.get_value()))
//    {
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::unexpected<E> &u)
//        : storage_(deep::core::in_place_index_t<2>{}, u.get_value())
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool has_error() const noexcept {
//        return this->get_any_error() != nullptr;
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *get_value() noexcept {
//        return deep::core::get_if<1>(&this->storage_);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *get_value() const noexcept {
//        return deep::core::get_if<1>(&this->storage_);
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error() noexcept {
//        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error() const noexcept {
//        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS std::size_t dump_error(char *buffer, std::size_t buffer_size) const {
//        auto any = this->get_any_error();
//
//        if(any == nullptr)
//            return 0;
//
//        return any->dump(buffer, buffer_size);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() const & {
//        if(!this->has_error())
//            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);
//
//        return deep::core::detail::expected_error_handle(*this->get_any_error());
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() && {
//        if(!this->has_error())
//            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);
//
//        return deep::core::detail::expected_error_handle(std::move(*this->get_any_error()));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, T &>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto transform(Func &&f) &
//    {
//        return expected::call_if_contains_value<deep::core::expected<deep::core::invoke_result_t<Func, T &>>>(*this, std::forward<Func>(f));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, const T &>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto transform(Func &&f) const &
//    {
//        return expected::call_if_contains_value<deep::core::expected<deep::core::invoke_result_t<Func, T &&>>>(*this, std::forward<Func>(f));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, T &&>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto transform(Func &&f) &&
//    {
//        return expected::call_if_contains_value<deep::core::expected<deep::core::invoke_result_t<Func, T &&>>>(std::move(*this), std::forward<Func>(f));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, const T &&>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto transform(Func &&f) const &&
//    {
//        return expected::call_if_contains_value<deep::core::expected<deep::core::invoke_result_t<Func, const T &&>>>(std::move(*this), std::forward<Func>(f));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, T &>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto and_then(Func &&f) &
//    {
//        using return_type = deep::core::invoke_result_t<Func, T &>;
//
//        static_assert(deep::core::detail::expected_impl::is_expected<return_type>::value, "Func must return a deep::core::expected object");
//
//        return expected::call_if_contains_value<return_type>(*this, std::forward<Func>(f));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, const T &>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto and_then(Func &&f) const &
//    {
//        using return_type = deep::core::invoke_result_t<Func, const T &>;
//
//        static_assert(deep::core::detail::expected_impl::is_expected<return_type>::value, "Func must return a deep::core::expected object");
//
//        return expected::call_if_contains_value<return_type>(*this, std::forward<Func>(f));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, T &&>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto and_then(Func &&f) &&
//    {
//        using return_type = deep::core::invoke_result_t<Func, T &&>;
//
//        static_assert(deep::core::detail::expected_impl::is_expected<return_type>::value, "Func must return a deep::core::expected object");
//
//        return expected::call_if_contains_value<return_type>(std::move(*this), std::forward<Func>(f));
//    }
//
//    template <typename Func, std::enable_if_t<deep::core::is_invocable<Func, const T &&>::value, int> = 0>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto and_then(Func &&f) const &&
//    {
//        using return_type = deep::core::invoke_result_t<Func, const T &&>;
//
//        static_assert(deep::core::detail::expected_impl::is_expected<return_type>::value, "Func must return a deep::core::expected object");
//
//        return expected::call_if_contains_value<return_type>(std::move(*this), std::forward<Func>(f));
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *operator->() noexcept {
//        return this->get_value();
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *operator->() const noexcept {
//        return this->get_value();
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T &operator*() & {
//        return *this->get_value();
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T &operator*() const & {
//        return *this->get_value();
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T &&operator*() && {
//        return std::move(*this->get_value());
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T &&operator*() const && {
//        return std::move(*this->get_value());
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(deep::core::detail::expected_error_handle &&h)
//    {
//        this->assign_error(std::move(h.error_));
//        return *this;
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<perfect_forwarded_assignment_properties<U>::is_enabled, expected &> operator=(U &&v)
//    {
//        this->assign_value(std::forward<U>(v));
//        return *this;
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_move_assignment_properties<U>::is_enabled, expected &> operator=(deep::core::expected<U> &&other)
//    {
//        if(other.has_error())
//            this->assign_error(std::move(*other.get_any_error()));
//        else
//            this->assign_value(std::move(*other.get_value()));
//
//        return *this;
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_copy_assignment_properties<U>::is_enabled, expected &> operator=(const deep::core::expected<U> &other)
//    {
//        if(other.has_error())
//            this->assign_error(*other.get_any_error());
//        else
//            this->assign_value(*other.get_value());
//
//        return *this;
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_void_assignment_properties<U>::is_enabled, expected &> operator=(deep::core::expected<U> &&other)
//    {
//        if(other.has_error())
//            this->assign_error(std::move(*other.get_any_error()));
//        else
//            this->assign_value(U{});
//
//        return *this;
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_void_assignment_properties<U>::is_enabled, expected &> operator=(const deep::core::expected<U> &other)
//    {
//        if(other.has_error())
//            this->assign_error(*other.get_any_error());
//        else
//            this->assign_value(U{});
//
//        return *this;
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(deep::core::unexpected<E> &&u)
//    {
//        this->assign_error(std::move(u.get_value()));
//        return *this;
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(const deep::core::unexpected<E> &u)
//    {
//        this->assign_error(u.get_value());
//        return *this;
//    }
//
//private:
//    template <typename>
//    friend class deep::core::expected;
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void emplace_value(Args &&... a) {
//        this->storage_.template emplace<1>(std::forward<Args>(a)...);
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void assign_value(U &&v) {
//        if(this->has_error())
//            this->emplace_value(std::forward<U>(v));
//        else
//            *this->get_value() = std::forward<U>(v);
//    }
//
//    template <typename... Args>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void emplace_error(Args &&... a) {
//        this->storage_.template emplace<2>(std::forward<Args>(a)...);
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void assign_error(E &&error) {
//        if(this->has_error())
//            *this->get_any_error() = std::forward<E>(error);
//        else
//            this->emplace_error(std::forward<E>(error));
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_impl::any_error *get_any_error() noexcept {
//        return deep::core::get_if<2>(&this->storage_);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const deep::core::detail::expected_impl::any_error *get_any_error() const noexcept {
//        return deep::core::get_if<2>(&this->storage_);
//    }
//
//    template <typename ReturnType, typename Expected, typename Func>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static ReturnType call_if_contains_value(Expected &&e, Func &&f)
//    {
//        if(e.has_error())
//            return std::forward<Expected>(e).get_error_handle();
//
//        return deep::core::invoke(std::forward<Func>(f), *std::forward<Expected>(e));
//    }
//
//    deep::core::variant<deep::core::monostate, T, deep::core::detail::expected_impl::any_error> storage_;
//};
//
//template <>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<void>
//{
//public:
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected() = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(deep::core::detail::expected_error_handle &&h)
//        : storage_(std::move(h.error_))
//    {
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::expected<U> &&e)
//        : expected()
//    {
//        if(e.has_error())
//            this->storage_ = std::move(*e.get_any_error());
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::expected<U> &e)
//        : expected()
//    {
//        if(e.has_error())
//            this->storage_ = *e.get_any_error();
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::unexpected<E> &&u)
//        : storage_(std::move(u.get_value()))
//    {
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::unexpected<E> &u)
//        : storage_(u.get_value())
//    {
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool has_error() const noexcept {
//        return this->storage_.has_value();
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error() noexcept {
//        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error() const noexcept {
//        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS std::size_t dump_error(char *buffer, std::size_t buffer_size) const {
//        return this->storage_.dump(buffer, buffer_size);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() const & {
//        if(!this->has_error())
//            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);
//
//        return deep::core::detail::expected_error_handle(this->storage_);
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() && {
//        if(!this->has_error())
//            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);
//
//        return deep::core::detail::expected_error_handle(std::move(this->storage_));
//    }
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;
//
//    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(deep::core::detail::expected_error_handle &&h)
//    {
//        this->storage_ = std::move(h.error_);
//        return *this;
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(deep::core::expected<U> &&other)
//    {
//        if(other.has_error())
//            this->storage_ = std::move(*other.get_any_error());
//        else
//            this->storage_.reset();
//
//        return *this;
//    }
//
//    template <typename U>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(const deep::core::expected<U> &other)
//    {
//        if(other.has_error())
//            this->storage_ = *other.get_any_error();
//        else
//            this->storage_.reset();
//
//        return *this;
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(deep::core::unexpected<E> &&u)
//    {
//        this->storage_ = std::move(u.get_value());
//        return *this;
//    }
//
//    template <typename E>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(const deep::core::unexpected<E> &u)
//    {
//        this->storage_ = u.get_value();
//        return *this;
//    }
//
//private:
//    template <typename>
//    friend class deep::core::expected;
//
//    deep::core::detail::expected_impl::any_error *get_any_error() noexcept {
//        if(this->has_error())
//            return &this->storage_;
//
//        return nullptr;
//    }
//
//    const deep::core::detail::expected_impl::any_error *get_any_error() const noexcept {
//        if(this->has_error())
//            return &this->storage_;
//
//        return nullptr;
//    }
//
//    deep::core::detail::expected_impl::any_error storage_;
//};
//
//template <>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const void> : public deep::core::expected<void> {};
//
//template <>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<volatile void> : public deep::core::expected<void> {};
//
//template <>
//class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const volatile void> : public deep::core::expected<void> {};
//
//template <typename T, typename... Args>
//DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::unexpected<T> make_unexpected(Args &&... a) noexcept(std::is_nothrow_constructible<deep::core::unexpected<T>, Args...>::value)
//{
//    return deep::core::unexpected<T>(deep::core::in_place_t{}, std::forward<Args>(a)...);
//}
//
//DEEPBASE_VERSIONNAMESPACE_END
//} /* core */
//} /* deep */
//
//namespace std {
//
//inline void swap(deep::core::detail::expected_impl::any_error &a, deep::core::detail::expected_impl::any_error &b) noexcept
//{
//    a.swap(b);
//}
//
//} /* std */

#endif /* DEEPBASE_CORE_EXPECTED_HPP_INCLUDED */
