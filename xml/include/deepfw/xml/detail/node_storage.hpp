#ifndef __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED

#include "deepfw/core/type_traits.hpp"
#include "deepfw/core/aligned_storage.hpp"

namespace deepfw {
namespace xml {
namespace detail {

class node_storage
{
    typedef deepfw::core::aligned_storage<sizeof(void *) * 2, deepfw::core::alignment_of<void *>::value>::type __data_type;

public:
    template <typename T, typename Arg> T &activate(const Arg &a);
    template <typename T> void deactivate();
    template <typename T> T &as();
    template <typename T> const T &as() const;

private:
    template <typename T> struct must_use_heap {
        static const bool value = sizeof(__data_type) < sizeof(T) ||
                                  static_cast<int>(deepfw::core::alignment_of<__data_type>::value) < static_cast<int>(deepfw::core::alignment_of<T>::value);
    };

    template <typename T> struct can_store_as_pointer {
        static const bool value = !must_use_heap<T *>::value;
    };

    template <typename T, bool MustUseHeap = must_use_heap<T>::value, bool CanStoreAsPointer = can_store_as_pointer<T>::value> struct impl;

    __data_type data_;
};

template <typename T, bool CanStoreAsPointer>
struct node_storage::impl<T, false, CanStoreAsPointer>
{
    template <typename Arg>
    static inline T &activate(node_storage::__data_type &data, const Arg &a) {
        new (&data) T(a);
        return node_storage::impl<T>::as(data);
    }

    static inline void deactivate(node_storage::__data_type &data) {
        reinterpret_cast<T *>(&data)->~T();
    }

    static inline T &as(node_storage::__data_type &data) {
        return *reinterpret_cast<T *>(&data);
    }

    static inline const T &as(const node_storage::__data_type &data) {
        return *reinterpret_cast<const T *>(&data);
    }
};

template <typename T>
struct node_storage::impl<T, true, true>
{
    typedef T * __pointer_type;

    template <typename Arg>
    static inline T &activate(node_storage::__data_type &data, const Arg &a) {
        __pointer_type ptr = new T(a);
        new (&data) __pointer_type(ptr);
        return node_storage::impl<T>::as(data);
    }

    static inline void deactivate(node_storage::__data_type &data) {
        __pointer_type ptr = *reinterpret_cast<__pointer_type *>(&data);

        reinterpret_cast<__pointer_type *>(&data)->~__pointer_type();
        delete ptr;
    }

    static inline T &as(node_storage::__data_type &data) {
        return **reinterpret_cast<__pointer_type *>(&data);
    }

    static inline const T &as(const node_storage::__data_type &data) {
        return **reinterpret_cast<const __pointer_type *>(&data);
    }
};

} /* detail */
} /* xml */
} /* deepfw */

template <typename T, typename Arg>
inline T &deepfw::xml::detail::node_storage::activate(const Arg &a)
{
    return deepfw::xml::detail::node_storage::impl<T>::activate(data_, a);
}

template <typename T>
inline void deepfw::xml::detail::node_storage::deactivate()
{
    return deepfw::xml::detail::node_storage::impl<T>::deactivate(data_);
}

template <typename T>
inline T &deepfw::xml::detail::node_storage::as()
{
    return deepfw::xml::detail::node_storage::impl<T>::as(data_);
}

template <typename T>
inline const T &deepfw::xml::detail::node_storage::as() const
{
    return deepfw::xml::detail::node_storage::impl<T>::as(data_);
}

#endif /* __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED */
