#ifndef DEEP_CORE_VECTOR_HPP_INCLUDED
#define DEEP_CORE_VECTOR_HPP_INCLUDED

#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/math.hpp"

#include <initializer_list>
#include <exception>
#include <cstring>

namespace deep {
namespace core {

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE vector;

namespace vector_impl {

DEEPBASE_CORE_VISIBILITY_FUNCTION std::size_t get_new_vector_capacity(std::size_t required) noexcept;

enum class availability : int
{
    unavailable,
    available,
    trivially_available
};

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr availability get_destruct_object_availability()
{
    if (std::is_trivially_destructible<T>::value)
        return deep::core::vector_impl::availability::trivially_available;

    if (std::is_destructible<T>::value)
        return deep::core::vector_impl::availability::available;

    return deep::core::vector_impl::availability::unavailable;
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr availability get_copy_object_availability()
{
    if (std::is_standard_layout<T>::value && std::is_trivially_copy_constructible<T>::value)
        return deep::core::vector_impl::availability::trivially_available;

    if (std::is_copy_constructible<T>::value)
        return deep::core::vector_impl::availability::available;

    return deep::core::vector_impl::availability::unavailable;
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr availability get_realloc_memory_availability()
{
    if (std::is_standard_layout<T>::value && std::is_trivially_copyable<T>::value)
        return deep::core::vector_impl::availability::trivially_available;

    return deep::core::vector_impl::availability::available;
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr availability get_destructor_availability()
{
    if (std::is_trivially_destructible<T>::value)
        return deep::core::vector_impl::availability::trivially_available;

    if (std::is_destructible<T>::value)
        return deep::core::vector_impl::availability::available;

    return deep::core::vector_impl::availability::unavailable;
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr availability get_copy_constructor_availability()
{
    if (std::is_standard_layout<T>::value && std::is_trivially_copy_constructible<T>::value)
        return deep::core::vector_impl::availability::trivially_available;

    if (std::is_copy_constructible<T>::value)
        return deep::core::vector_impl::availability::available;

    return deep::core::vector_impl::availability::unavailable;
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr availability get_copy_assignment_availability()
{
    if (std::is_copy_constructible<T>::value)
        return deep::core::vector_impl::availability::available;

    return deep::core::vector_impl::availability::unavailable;
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr availability get_remove_object_availability()
{
    if (std::is_standard_layout<T>::value && std::is_trivially_copy_constructible<T>::value && std::is_trivially_destructible<T>::value)
        return deep::core::vector_impl::availability::trivially_available;

    if (std::is_copy_constructible<T>::value)
        return deep::core::vector_impl::availability::available;

    return deep::core::vector_impl::availability::unavailable;
}

DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr bool is_nothrow_free()    { return noexcept (std::free(std::declval<void *>())); }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr bool is_nothrow_malloc()  { return noexcept (std::malloc(std::declval<std::size_t>())); }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr bool is_nothrow_memcpy()  { return noexcept (std::memcpy(std::declval<void *>(), std::declval<void *>(), std::declval<std::size_t>())); }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr bool is_nothrow_realloc() { return noexcept (std::realloc(std::declval<void *>(), std::declval<std::size_t>())); }

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE vector_data
{
    typedef T                           value_type;
    typedef const std::decay_t<T>       const_type;
    typedef value_type *                pointer;
    typedef std::decay_t<value_type> *  mutable_pointer;
    typedef const_type *                const_pointer;
    typedef value_type &                reference;
    typedef const_type &                const_reference;
    typedef std::size_t                 size_type;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static mutable_pointer allocate(size_type size) noexcept(deep::core::vector_impl::is_nothrow_malloc()) {
        if (size < 1)
            return nullptr;

        return static_cast<mutable_pointer>(std::malloc(sizeof(value_type) * size));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void deallocate(mutable_pointer block) noexcept(deep::core::vector_impl::is_nothrow_free()) {
        std::free(block);
    }

    mutable_pointer data_ = nullptr;
    size_type capacity_ = 0;
    size_type size_ = 0;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE swap_vector : public deep::core::vector_impl::vector_data<T>
{
    using base_type = deep::core::vector_impl::vector_data<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_swap(swap_vector &other) noexcept
    {
        swap_vector tmp = *this;
        *this = other;
        other = tmp;
    }
};

template <deep::core::vector_impl::availability A, typename T>
class destruct_object_t;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destruct_object_t<deep::core::vector_impl::availability::unavailable, T> : public swap_vector<T>
{
    using base_type = deep::core::vector_impl::swap_vector<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_destruct_object(typename base_type::mutable_pointer p) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_destruct_memory_block(typename base_type::mutable_pointer p, typename base_type::size_type size) = delete;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destruct_object_t<deep::core::vector_impl::availability::available, T> : public swap_vector<T>
{
    using base_type = deep::core::vector_impl::swap_vector<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_destruct_object(typename base_type::mutable_pointer p) noexcept(std::is_nothrow_destructible<typename base_type::value_type>())
    {
        (p)->~T();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_destruct_memory_block(typename base_type::mutable_pointer p, typename base_type::size_type size) noexcept(std::is_nothrow_destructible<typename base_type::value_type>())
    {
        for (typename base_type::size_type pos = 0; pos < size; ++pos)
            (p + pos)->~T();
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destruct_object_t<deep::core::vector_impl::availability::trivially_available, T> : public swap_vector<T>
{
    using base_type = deep::core::vector_impl::swap_vector<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr static void do_destruct_object(typename base_type::mutable_pointer) noexcept {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr static void do_destruct_memory_block(typename base_type::mutable_pointer, typename base_type::size_type) noexcept {}
};

template <typename T>
using destruct_object = deep::core::vector_impl::destruct_object_t<deep::core::vector_impl::get_destruct_object_availability<T>(), T>;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_object_t : public deep::core::vector_impl::destruct_object<T>
{
    using base_type = deep::core::vector_impl::destruct_object<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_move_object(typename base_type::mutable_pointer dst, typename base_type::pointer src) noexcept(std::is_nothrow_move_constructible<typename base_type::value_type>::value)
    {
        new (dst) typename base_type::value_type(std::move(*src));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_move_object(typename base_type::mutable_pointer dst, typename base_type::reference value) noexcept(std::is_nothrow_move_constructible<typename base_type::value_type>::value)
    {
        new (dst) typename base_type::value_type(std::move(value));
    }
};

template <deep::core::vector_impl::availability A, typename T>
class copy_object_t;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_object_t<deep::core::vector_impl::availability::unavailable, T> : public deep::core::vector_impl::move_object_t<T>
{
    using base_type = deep::core::vector_impl::destruct_object<T>;

protected:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_object(typename base_type::mutable_pointer p, typename base_type::pointer src) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_object(typename base_type::mutable_pointer dst, typename base_type::const_reference value) = delete;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_object_t<deep::core::vector_impl::availability::available, T> : public deep::core::vector_impl::move_object_t<T>
{
    using base_type = deep::core::vector_impl::destruct_object<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_object(typename base_type::mutable_pointer dst, typename base_type::pointer src) noexcept(std::is_nothrow_copy_constructible<typename base_type::value_type>::value)
    {
        new (dst) typename base_type::value_type(*src);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_object(typename base_type::mutable_pointer dst, typename base_type::const_reference value) noexcept(std::is_nothrow_copy_constructible<typename base_type::value_type>::value)
    {
        new (dst) typename base_type::value_type(value);
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_object_t<deep::core::vector_impl::availability::trivially_available, T> : public deep::core::vector_impl::move_object_t<T>
{
    using base_type = deep::core::vector_impl::destruct_object<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_object(typename base_type::mutable_pointer dst, typename base_type::pointer src) noexcept(deep::core::vector_impl::is_nothrow_memcpy())
    {
        std::memcpy(dst, src, sizeof(typename base_type::value_type));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_object(typename base_type::mutable_pointer dst, typename base_type::const_reference value) noexcept(deep::core::vector_impl::is_nothrow_memcpy())
    {
        std::memcpy(dst, std::addressof(value), sizeof(typename base_type::value_type));
    }
};

template <typename T>
using copy_object = deep::core::vector_impl::copy_object_t<deep::core::vector_impl::get_copy_object_availability<T>(), T>;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE construct_object : public deep::core::vector_impl::copy_object<T>
{
    using base_type = deep::core::vector_impl::copy_object<T>;

public:
    using base_type::base_type;
    using base_type::operator=;


    template <typename... Args> DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    static void do_construct_object(typename base_type::mutable_pointer dst, Args &&... args) noexcept(std::is_nothrow_constructible<typename base_type::value_type, Args...>::value)
    {
        new (dst) typename base_type::value_type(std::forward<Args>(args)...);
    }

};

template <deep::core::vector_impl::availability A, typename T>
class destructor_t;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor_t<deep::core::vector_impl::availability::unavailable, T> : public deep::core::vector_impl::construct_object<T>
{
    using base_type = deep::core::vector_impl::construct_object<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr destructor_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t(destructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t(const destructor_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor_t() = delete;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t &operator=(destructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t &operator=(const destructor_t &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_destruct() = delete;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor_t<deep::core::vector_impl::availability::available, T> : public construct_object<T>
{
    using base_type = deep::core::vector_impl::construct_object<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr destructor_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t(destructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t(const destructor_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor_t() {
        this->do_destruct();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t &operator=(destructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t &operator=(const destructor_t &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_destruct() {
        for (typename base_type::size_type index = 0; index < this->size_; ++index)
            this->do_destruct_object(this->data_  + index);

        base_type::deallocate(this->data_);
        this->data_ = nullptr;
        this->size_ = 0;
        this->capacity_ = 0;
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor_t<deep::core::vector_impl::availability::trivially_available, T> : public deep::core::vector_impl::construct_object<T>
{
    using base_type = deep::core::vector_impl::construct_object<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr destructor_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t(destructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t(const destructor_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor_t() {
        this->do_destruct();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t &operator=(destructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor_t &operator=(const destructor_t &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_destruct() {
        base_type::deallocate(this->data_);
        this->data_ = nullptr;
        this->size_ = 0;
        this->capacity_ = 0;
    }
};

template <typename T>
using destructor = deep::core::vector_impl::destructor_t<deep::core::vector_impl::get_destructor_availability<T>(), T>;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor : public deep::core::vector_impl::destructor<T>
{
    using base_type = deep::core::vector_impl::destructor<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_constructor() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(move_constructor &&other) noexcept
        : base_type()
    {
        this->do_move_construct(std::move(other));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_move_construct(move_constructor &&other) noexcept {
        this->data_ = other.data_;
        this->size_ = other.size_;
        this->capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
};

template <deep::core::vector_impl::availability A, typename T>
class copy_constructor_t;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor_t<deep::core::vector_impl::availability::unavailable, T> : public deep::core::vector_impl::move_constructor<T>
{
    using base_type = deep::core::vector_impl::move_constructor<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_constructor_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t(copy_constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t(const copy_constructor_t &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t &operator=(copy_constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t &operator=(const copy_constructor_t &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_memory_block(typename base_type::mutable_pointer dst,
                                                                                   typename base_type::const_pointer src,
                                                                                   typename base_type::size_type size) = delete;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_copy_construct(const copy_constructor_t &other) = delete;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor_t<deep::core::vector_impl::availability::available, T> : public deep::core::vector_impl::move_constructor<T>
{
    using base_type = deep::core::vector_impl::move_constructor<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_constructor_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t(copy_constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t(const copy_constructor_t &other)
        : base_type()
    {
        this->do_copy_construct(other);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t &operator=(copy_constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t &operator=(const copy_constructor_t &) = default;

protected:
    /* static template member */
    template <typename A = typename base_type::value_type>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static
    std::enable_if_t<std::is_nothrow_copy_constructible<A>::value &&
                     std::is_same<A, typename base_type::value_type>::value,
                     void>
    do_copy_memory_block(typename base_type::mutable_pointer dst,
                         typename base_type::const_pointer src,
                         typename base_type::size_type size) noexcept
    {
        for (typename base_type::size_type pos = 0; pos < size; ++pos)
            new (dst + pos) typename base_type::value_type(src[pos]);
    }

    /* static template member */
    template <typename A = typename base_type::value_type>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static
    std::enable_if_t<!std::is_nothrow_copy_constructible<A>::value &&
                     std::is_same<A, typename base_type::value_type>::value,
                     void>
    do_copy_memory_block(typename base_type::mutable_pointer dst,
                         typename base_type::const_pointer src,
                         typename base_type::size_type size)
    {
        typename base_type::size_type count = 0;

        try {
            for (typename base_type::size_type pos = 0; pos < size; ++pos) {
                base_type::do_copy_object(dst + pos, src[pos]);
                ++count;
            }

        } catch (const std::exception &e) {

            /* Se o destrutor lançar uma 'exception',
             * esta irá 'sobrescrever' o throw após o loop
             */
            for (typename base_type::size_type pos = 0; pos < count; ++pos)
                base_type::do_destruct_object(dst + pos);

            throw e;
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_copy_construct(const copy_constructor_t &other) noexcept (std::is_nothrow_copy_constructible<T>::value)
    {
        this->data_ = base_type::allocate(other.size_);
        if (this->data_ == nullptr)
            deep::core::show_message_and_exit("deep::core::vector_impl::copy_constructor_t<available, T>::do_copy_construct(): Não foi possível alocar um bloco com o tamanho a ser copiado", 1);

        this->capacity_ = other.size_;
        this->do_copy_memory_block(this->data_, other.data_, other.size_);
        this->size_ = other.size_;
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor_t<deep::core::vector_impl::availability::trivially_available, T> : public deep::core::vector_impl::move_constructor<T>
{
    using base_type = deep::core::vector_impl::move_constructor<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_constructor_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t(copy_constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t(const copy_constructor_t &other)
        : base_type()
    {
        this->do_copy_construct(other);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t &operator=(copy_constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor_t &operator=(const copy_constructor_t &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void do_copy_memory_block(typename base_type::mutable_pointer dst,
                                                                                   typename base_type::const_pointer src,
                                                                                   typename base_type::size_type size) noexcept(deep::core::vector_impl::is_nothrow_memcpy())
    {
        std::memcpy(dst, src, sizeof(typename base_type::value_type) * size);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_copy_construct(const copy_constructor_t &other) noexcept(deep::core::vector_impl::is_nothrow_memcpy())
    {
        if (other.size_ == 0)
            return;

        this->data_ = base_type::allocate(other.size_);
        if (this->data_ == nullptr)
            deep::core::show_message_and_exit("deep::core::vector_impl::copy_constructor_t<trivially_available, T>::do_copy_construct(): Não foi possível alocar um bloco com o tamanho a ser copiado", 1);

        this->capacity_ = other.size_;
        this->do_copy_memory_block(this->data_, other.data_, other.size_);
        this->size_ = other.size_;
    }
};

template <typename T>
using copy_constructor = deep::core::vector_impl::copy_constructor_t<deep::core::vector_impl::get_copy_constructor_availability<T>(), T>;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignment : public deep::core::vector_impl::copy_constructor<T>
{
    using base_type = deep::core::vector_impl::copy_constructor<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr move_assignment() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(move_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(const move_assignment &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignment() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment &operator=(move_assignment &&other) noexcept (std::is_nothrow_destructible<T>::value && std::is_nothrow_destructible<T>::value) {
        move_assignment(std::move(other)).do_swap(*this);
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment &operator=(const move_assignment &) = default;
};

template <deep::core::vector_impl::availability A, typename T>
class copy_assignment_t;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignment_t<deep::core::vector_impl::availability::unavailable, T> : public deep::core::vector_impl::move_assignment<T>
{
    using base_type = deep::core::vector_impl::move_assignment<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_assignment_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t(copy_assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t(const copy_assignment_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assignment_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t &operator=(copy_assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t &operator=(const copy_assignment_t &) = delete;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignment_t<deep::core::vector_impl::availability::available, T> : public deep::core::vector_impl::move_assignment<T>
{
    using base_type = deep::core::vector_impl::move_assignment<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr copy_assignment_t() noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t(copy_assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t(const copy_assignment_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assignment_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t &operator=(copy_assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment_t &operator=(const copy_assignment_t &other) noexcept (std::is_nothrow_destructible<T>::value && std::is_nothrow_copy_constructible<T>::value) {
        copy_assignment_t tmp(other);
        *this = std::move(tmp);
        return *this;
    }
};

template <typename T>
using copy_assignment = deep::core::vector_impl::copy_assignment_t<deep::core::vector_impl::get_copy_assignment_availability<T>(), T>;

template <deep::core::vector_impl::availability A, typename T>
class realloc_memory_block_t;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE realloc_memory_block_t<deep::core::vector_impl::availability::unavailable, T> : public deep::core::vector_impl::copy_assignment<T>
{
    using base_type = deep::core::vector_impl::copy_assignment<T>;

protected:
    bool do_realloc(typename base_type::size_type new_capacity) = delete;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE realloc_memory_block_t<deep::core::vector_impl::availability::available, T> : public deep::core::vector_impl::copy_assignment<T>
{
    using base_type = deep::core::vector_impl::copy_assignment<T>;

protected:
    template <typename S = T,
              typename std::enable_if<std::is_move_constructible<S>::value, int>::type = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    void do_realloc_impl(typename base_type::mutable_pointer dst, typename base_type::mutable_pointer src, typename base_type::size_type size)
    {
        for (typename base_type::size_type x = 0; x < size; ++x)
            new (dst + x) T(std::move(*(src + x)));
    }

    template <typename S = T,
              typename std::enable_if<!std::is_move_constructible<S>::value, int>::type = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    void do_realloc_impl(typename base_type::mutable_pointer dst, typename base_type::mutable_pointer src, typename base_type::size_type size)
    {
        this->do_copy_memory_block(dst, src, size);
    }

protected:

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool do_realloc(typename base_type::size_type new_capacity)
    {
        typename base_type::mutable_pointer new_block = base_type::allocate(new_capacity);
        if (new_block == nullptr)
            return false;

        this->do_realloc_impl(new_block, std::move(this->data_), this->size_);

        this->do_destruct_memory_block(this->data_, this->size_);

        base_type::deallocate(this->data_);

        this->data_ = new_block;
        this->capacity_ = new_capacity;

        return true;
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE realloc_memory_block_t<deep::core::vector_impl::availability::trivially_available, T> : public deep::core::vector_impl::copy_assignment<T>
{
    using base_type = deep::core::vector_impl::copy_assignment<T>;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool do_realloc(typename base_type::size_type new_capacity) noexcept(deep::core::vector_impl::is_nothrow_realloc())
    {
        typename base_type::mutable_pointer new_block = static_cast<typename base_type::mutable_pointer>(std::realloc(this->data_, sizeof(typename base_type::value_type) * new_capacity));
        if (new_block == nullptr)
            return false;

        this->data_ = new_block;
        this->capacity_ = new_capacity;
        return true;
    }
};

template <typename T>
using realloc_memory_block = deep::core::vector_impl::realloc_memory_block_t<deep::core::vector_impl::get_realloc_memory_availability<T>(), T>;

template <deep::core::vector_impl::availability A, typename T>
class remove_object_t;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE remove_object_t<deep::core::vector_impl::availability::unavailable, T> : public deep::core::vector_impl::realloc_memory_block<T>
{
    using base_type = deep::core::vector_impl::realloc_memory_block<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_remove_object(typename base_type::size_type pos, typename base_type::size_type count) = delete;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE remove_object_t<deep::core::vector_impl::availability::available, T> : public deep::core::vector_impl::realloc_memory_block<T>
{
    using base_type = deep::core::vector_impl::realloc_memory_block<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_remove_object(typename base_type::size_type pos, typename base_type::size_type count)
    {
        if (pos + count > this->size_)
            deep::core::show_message_and_exit("deep::core::vector_impl::copy_object_t<T>::do_remove_object(pos, count): 'pos + count' must be less than size", 1);

        for (typename base_type::size_type index = pos; index < pos + count; ++index) {
            base_type::do_destruct_object(this->data_ + index);
            base_type::do_copy_object(this->data_ + index, this->data_ + index + count);
            base_type::do_destruct_object(this->data_ + index + count);
            --this->size_;
        }
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE remove_object_t<deep::core::vector_impl::availability::trivially_available, T> : public deep::core::vector_impl::realloc_memory_block<T>
{
    using base_type = deep::core::vector_impl::realloc_memory_block<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_remove_object(typename base_type::size_type pos, typename base_type::size_type count)
    {
        if (pos + count > this->size_)
            deep::core::show_message_and_exit("deep::core::vector_impl::copy_object_t<T>::do_remove_object(pos, count): 'pos + count' must be less than size", 1);

        std::memmove(this->data_ + pos, this->data_ + pos + count, sizeof(typename base_type::value_type) * (this->size_ - pos - count));
        this->size_ -= count;
    }
};

template <typename T>
using remove_object = deep::core::vector_impl::remove_object_t<deep::core::vector_impl::get_remove_object_availability<T>(), T>;

} /* vector_impl */

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE vector_view
{
    static_assert (!std::is_reference<T>::value,                                    "deep::core::vector_view<T &> is not allowed");
    static_assert (std::is_copy_constructible<T>::value,                            "copy constructor is required");
    static_assert (std::is_copy_assignable<T>::value ^ std::is_const<T>::value,     "copy assignment is required");

public:
    using value_type        = T;
    using const_pointer     = const std::decay_t<T> *;
    using size_type         = std::size_t;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr vector_view() noexcept : data_{nullptr}, size_{0} {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr vector_view(const vector_view &) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr vector_view(const_pointer data, size_type size) noexcept : data_{data}, size_{size} {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr vector_view(const deep::core::vector<T> &v) noexcept : data_{v.get_data()}, size_{v.get_size()} {}
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~vector_view() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_pointer get_data() const noexcept {
        return this->data_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS size_type get_size() const noexcept {
        return this->size_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector_view get_subvector(size_type pos, size_type count) const noexcept {
        return vector_view(this->data_ + pos, count);
    }

private:
    const_pointer data_;
    size_type size_;
};

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto begin(deep::core::vector_view<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data();
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto begin(const deep::core::vector_view<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data();
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto end(deep::core::vector_view<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data() + v.get_size();
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto end(const deep::core::vector_view<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data() + v.get_size();
}

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE vector : public deep::core::vector_impl::remove_object<T>
{
    using base_type = deep::core::vector_impl::remove_object<T>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr vector() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector(vector &&other) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector(const vector &other) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector(const std::initializer_list<typename base_type::value_type> &list)
        : vector()
    {
        this->reserve(list.size());

        typename base_type::mutable_pointer p = this->data_;
        for (decltype(auto) value : list)
            base_type::do_copy_object(p++, value);

        this->size_ = list.size();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector(typename base_type::size_type count, typename base_type::value_type value)
        : vector()
    {
        this->reserve(count);

        for (typename base_type::size_type x = 0; x < count; ++x)
            base_type::do_copy_object(this->data_ + x, value);

        this->size_ = count;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector(const deep::core::vector_view<T> &view)
        : base_type()
    {
        this->reserve(view.get_size());
        this->do_copy_memory_block(this->data_, view.get_data(), view.get_size());
        this->size_ = view.get_size();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~vector() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector &operator=(const vector &other) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS vector &operator=(vector &&other) noexcept = default;

    /* Capacity */

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool is_empty() const noexcept
    {
        return this->size_ == 0;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS std::size_t get_size() const noexcept
    {
        return this->size_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS typename base_type::size_type get_capacity() const noexcept
    {
        return this->capacity_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool reserve(typename base_type::size_type new_capacity)
    {
        if (new_capacity > this->capacity_) {

            if (this->capacity_ == 0) {
                this->data_ = base_type::allocate(new_capacity);
                if (this->data_ == nullptr)
                    return false;

                this->capacity_ = new_capacity;
                return true;

            } else {
                return this->do_realloc(new_capacity);
            }
        }

        return true;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void shrink_to_fit()
    {
        deep::core::vector<typename base_type::value_type> temp(*this);
        *this = std::move(temp);
    }

    /* Modifiers */

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void clear()
    {
        this->do_destruct_memory_block(this->data_, this->size_);
        this->size_ = 0;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void insert(typename base_type::size_type pos, typename base_type::const_reference value)
    {
        this->private__forward_move(pos, 1);
        base_type::do_copy_object(this->data_ + pos, value);
        ++this->size_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void insert(typename base_type::size_type pos, const deep::core::vector<T> &view)
    {
        this->private__forward_move(pos, view.get_size());
        base_type::do_copy_memory_block(this->data_ + pos, view.get_data(), view.get_size());
        this->size_ += view.get_size();
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    std::enable_if_t<std::is_constructible<typename base_type::value_type, Args...>::value, void>
    emplace(typename base_type::size_type pos, Args &&... args)
    {
        this->private__forward_move(pos, 1);
        base_type::do_construct_object(this->data_ + pos, std::forward<Args>(args)...);
        ++this->size_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void insert_back(typename base_type::const_reference value)
    {
        this->insert(this->size_, value);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void insert_front(typename base_type::const_reference value)
    {
        this->insert(0, value);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    std::enable_if_t<std::is_constructible<typename base_type::value_type, Args...>::value, void>
    emplace_back(Args &&... args)
    {
        this->emplace(this->size_, std::forward<Args>(args)...);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    std::enable_if_t<std::is_constructible<typename base_type::value_type, Args...>::value, void>
    emplace_front(Args &&... args)
    {
        this->emplace(0, std::forward<Args>(args)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void append(typename base_type::const_reference value)
    {
        this->insert_back(value);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void swap(vector &other) noexcept {
        this->do_swap(other);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void remove(typename base_type::size_type pos)
    {
        this->do_remove_object(pos, 1);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void remove(typename base_type::size_type pos, typename base_type::size_type count)
    {
        this->do_remove_object(pos, count);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void resize(typename base_type::size_type new_size, typename base_type::const_reference value = typename base_type::value_type())
    {
        if (new_size < this->size_) {
            this->remove(new_size, this->size_ - new_size);
            this->size_ = new_size;

        } else {
            if (new_size > this->capacity_)
                this->reserve(new_size);

            for (typename base_type::size_type index = this->size_; index < new_size; ++index)
                base_type::do_copy_object(this->data_ + index, value);

            this->size_ = new_size;
        }
    }

    /* Element Access */

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS typename base_type::pointer get_data() noexcept
    {
        return this->data_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS typename base_type::const_pointer get_data() const noexcept
    {
        return this->data_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS typename base_type::reference at(typename base_type::size_type index) /* expected */
    {
        if (index >= this->size_)
            deep::core::show_message_and_exit("deep::core::vector<T>: out of range", 1);

        return this->data_[index];
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS typename base_type::const_reference at(typename base_type::size_type index) const /* expected */
    {
        if (index >= this->size_)
            deep::core::show_message_and_exit("deep::core::vector<T>: out of range", 1);

        return this->data_[index];
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS typename base_type::reference operator[](typename base_type::size_type index)
    {
        if (index >= this->size_)
            deep::core::show_message_and_exit("deep::core::vector<T>: out of range", 1);

        return this->data_[index];
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS typename base_type::const_reference operator[](typename base_type::size_type index) const
    {
        if (index >= this->size_)
            deep::core::show_message_and_exit("deep::core::vector<T>: out of range", 1);

        return this->data_[index];
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline void private__copy_backward(typename base_type::mutable_pointer dst,
                                                                                     typename base_type::mutable_pointer begin,
                                                                                     typename base_type::mutable_pointer end)
    {
        while (begin != end) {
            base_type::do_move_object(--dst, --begin);
            base_type::do_destruct_object(begin);
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline void private__forward_move(typename base_type::size_type pos, typename base_type::size_type count)
    {

        if (pos > this->size_)
            deep::core::show_message_and_exit("deep::core::vector<T>::private__forward_move(pos, count): 'pos' must be less than or equal get_size()", 1);

        if (this->size_ + count > this->capacity_) {
            typename base_type::size_type block_size = deep::core::vector_impl::get_new_vector_capacity(this->capacity_ + count);
            if (block_size < 1)
                deep::core::show_message_and_exit("deep::core::vector<T>::private__forward_move(pos, count): Não foi possível obter o tamanho do bloco", 1);

            this->reserve(block_size);
        }

        if (this->size_ == 0)
            return;

        this->private__copy_backward(this->data_ + this->size_ + count,
                                     this->data_ + this->size_,
                                     this->data_ + pos);
    }
};

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto begin(deep::core::vector<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data();
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto begin(const deep::core::vector<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data();
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto end(deep::core::vector<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data() + v.get_size();
}

template <typename T> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline auto end(const deep::core::vector<T> &v) noexcept -> decltype(v.get_data())
{
    return v.get_data() + v.get_size();
}

template <typename T, typename A>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
inline std::enable_if_t<std::is_same<decltype(std::declval<T>() == std::declval<A>()), bool>::value, bool>
operator==(const deep::core::vector<T> &first, const deep::core::vector<A> &second)
{
    if (first.get_size() != second.get_size())
        return false;

    for (typename deep::core::vector<T>::size_type index = 0; index < first.get_size(); ++index)
        if (!(first[index] == second[index]))
            return false;

    return true;
}

template <typename T, typename A>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
inline std::enable_if_t<std::is_same<decltype(std::declval<T>() == std::declval<A>()), bool>::value, bool>
operator!=(const deep::core::vector<T> &first, const deep::core::vector<A> &second)
{
    return !(first == second);
}

} /* io */
} /* deep */

#endif /* DEEP_CORE_VECTOR_HPP_INCLUDED */
