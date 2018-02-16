#ifndef __DEEPFW_CORE_PIMPL_HPP_INCLUDED
#define __DEEPFW_CORE_PIMPL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <type_traits>
#include <utility>
#include <cstring>
#include <new>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace pimpl {

struct DEEPBASE_CORELIBRARY_CLASS_VISIBILITY data
{
private:
    using pointer_type = void *;

public:
    constexpr data() noexcept : p_{nullptr} {}

    data(data &&) = delete;
    data(const data &) = delete;

    data &operator=(data &&) = delete;
    data &operator=(const data &) = delete;

    union {
        pointer_type p_;
        std::aligned_storage<sizeof(pointer_type), alignof(pointer_type)>::type s_;
    };
};

namespace detail {

template <typename T>
using propagate_const_t = std::conditional_t<
                              std::is_pointer<T>::value,
                              std::add_const_t<std::remove_pointer_t<T>> *,
                              std::add_const_t<T>
                          >;

template <typename T, bool TypeFitsInStorage = (sizeof(std::decay_t<T>) <= sizeof(decltype(deepfw::core::pimpl::data::s_))) &&
                                               (alignof(std::decay_t<T>) <= alignof(decltype(deepfw::core::pimpl::data::s_)))>
class data_handler_impl;

template <typename T>
class data_handler_impl<T, true>
{
public:
    template <typename... Args>
    static inline void construct_data(deepfw::core::pimpl::data &d, Args&&... a) noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
    {
        new (static_cast<void *>(&d.s_)) T{std::forward<Args>(a)...};
    }

    static inline void destruct_data(deepfw::core::pimpl::data &d) noexcept
    {
        reinterpret_cast<T *>(&d.s_)->~T();
    }

    static inline auto cast_data(deepfw::core::pimpl::data &d) noexcept {
        return reinterpret_cast<T *>(&d.s_);
    }

    static inline auto cast_data(const deepfw::core::pimpl::data &d) noexcept {
        return reinterpret_cast<const deepfw::core::pimpl::detail::propagate_const_t<T> *>(&d.s_);
    }
};

template <typename T>
class data_handler_impl<T, false>
{
public:
    template <typename... Args>
    static inline void construct_data(deepfw::core::pimpl::data &d, Args&&... a)
    {
        d.p_ = new T{std::forward<Args>(a)...};
    }

    static inline void destruct_data(deepfw::core::pimpl::data &d) noexcept
    {
        delete reinterpret_cast<T *>(d.p_);
        d.p_ = nullptr;
    }

    static inline auto cast_data(deepfw::core::pimpl::data &d) noexcept {
        return reinterpret_cast<T *>(d.p_);
    }

    static inline auto cast_data(const deepfw::core::pimpl::data &d) noexcept {
        return reinterpret_cast<const deepfw::core::pimpl::detail::propagate_const_t<T> *>(d.p_);
    }
};

} /* detail */

template <typename T> struct accessor;

template <typename T>
inline decltype(auto) get_data(T *cls) noexcept
{
    using accessor_type = deepfw::core::pimpl::accessor<T>;
    return *deepfw::core::pimpl::detail::data_handler_impl<typename accessor_type::implementation_type>::cast_data(accessor_type::get_data(*cls));
}

template <typename T>
inline decltype(auto) get_data(const T *cls) noexcept
{
    using accessor_type = deepfw::core::pimpl::accessor<T>;
    return *deepfw::core::pimpl::detail::data_handler_impl<typename accessor_type::implementation_type>::cast_data(accessor_type::get_data(*cls));
}

/* Porque vocês não implementam noexcept(auto)!? PORQUEEEEEEEEEEEE!!1!?? */
#define DEEPFW_CONSTRUCT_DATA_IMPL \
    deepfw::core::pimpl::detail::data_handler_impl< \
        typename deepfw::core::pimpl::accessor<T>::implementation_type \
    >::construct_data(deepfw::core::pimpl::accessor<T>::get_data(*cls), std::forward<Args>(a)...)

template <typename T, typename... Args>
inline decltype(auto) construct_data(T *cls, Args&&... a) noexcept(noexcept(DEEPFW_CONSTRUCT_DATA_IMPL))
{
    DEEPFW_CONSTRUCT_DATA_IMPL;

    return deepfw::core::pimpl::get_data(cls);
}

#undef DEEPFW_CONSTRUCT_DATA_IMPL

template <typename T>
inline decltype(auto) copy_construct_data(T *dest, const T *src) noexcept(noexcept(deepfw::core::pimpl::construct_data(dest, deepfw::core::pimpl::get_data(src))))
{
    return deepfw::core::pimpl::construct_data(dest, deepfw::core::pimpl::get_data(src));
}

template <typename T>
inline decltype(auto) move_construct_data(T *dest, T *src) noexcept(noexcept(deepfw::core::pimpl::construct_data(dest, std::move(deepfw::core::pimpl::get_data(src)))))
{
    return deepfw::core::pimpl::construct_data(dest, std::move(deepfw::core::pimpl::get_data(src)));
}

template <typename T>
inline void destruct_data(T *cls) noexcept
{
    using accessor_type = deepfw::core::pimpl::accessor<T>;
    deepfw::core::pimpl::detail::data_handler_impl<typename accessor_type::implementation_type>::destruct_data(accessor_type::get_data(*cls));
}

template <typename T>
inline void copy_assign_data(T *dest, const T *src) noexcept(noexcept(deepfw::core::pimpl::get_data(dest) = deepfw::core::pimpl::get_data(src)))
{
    deepfw::core::pimpl::get_data(dest) = deepfw::core::pimpl::get_data(src);
}

template <typename T>
inline void move_assign_data(T *dest, T *src) noexcept(noexcept(deepfw::core::pimpl::get_data(dest) = std::move(deepfw::core::pimpl::get_data(src))))
{
    deepfw::core::pimpl::get_data(dest) = std::move(deepfw::core::pimpl::get_data(src));
}

} /* pimpl */
} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#define DEEPFW_D(_m_Obj) \
    decltype(auto) d = deepfw::core::pimpl::get_data(_m_Obj)

#define DEEPFW_DECLARE_PIMPL(_m_Class) \
    friend struct deepfw::core::pimpl::accessor<_m_Class>; \
    \
    deepfw::core::pimpl::data impl_;

#define DEEPFW_DEFINE_PIMPL(_m_Class, _m_Impl) \
    namespace deepfw { \
    DEEPFW_VERSIONNAMESPACE_BEGIN \
    namespace core { \
    namespace pimpl { \
    \
    template <> \
    struct accessor<_m_Class> { \
        static_assert(std::is_class<_m_Class>::value, "Invalid class type"); \
        static_assert(!std::is_reference<_m_Impl>::value, "The implementation type cannot be a reference"); \
    \
        using class_type = std::decay_t<_m_Class>; \
        using implementation_type = std::decay_t<_m_Impl>; \
    \
        static inline deepfw::core::pimpl::data &get_data(class_type &c) noexcept { \
            return c.impl_; \
        } \
    \
        static inline const deepfw::core::pimpl::data &get_data(const class_type &c) noexcept { \
            return c.impl_; \
        } \
    }; \
    \
    } \
    } \
    DEEPFW_VERSIONNAMESPACE_END \
    }

#endif /* __DEEPFW_CORE_PIMPL_HPP_INCLUDED */
