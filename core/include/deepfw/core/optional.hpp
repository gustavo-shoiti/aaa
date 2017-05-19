#ifndef __DEEPFW_CORE_OPTIONAL_HPP_INCLUDED
#define __DEEPFW_CORE_OPTIONAL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/aligned_storage.hpp"
#include "deepfw/core/type_traits.hpp"

#include <exception>
#include <algorithm> /* [C++11]: #include <utility> */

namespace deepfw {
namespace core {

struct nullopt_t {};

class DEEPFW_CORELIBRARY_PUBLIC bad_optional_access : public std::exception
{
public:
    bad_optional_access();
    ~bad_optional_access() DEEPFW_NOEXCEPT;

    const char *what() const DEEPFW_NOEXCEPT;
};

template <typename T> class optional
{
    /* https://en.wikibooks.org/wiki/More_C%2B%2B_Idioms/Safe_bool */
    /* [C++11]: use explicit operator bool() */
    typedef bool(optional::* __safe_bool)() const;

public:
    optional();
    optional(nullopt_t);
    optional(const T &value);
    optional(const optional &other);
    ~optional();

    void swap(optional &other);

    bool has_value() const;

    T &value();
    const T &value() const;

    T *operator->();
    const T *operator->() const;
    T &operator*();
    const T &operator*() const;
    optional &operator=(nullopt_t);
    optional &operator=(const T &value);
    optional &operator=(const optional &other);

    inline operator __safe_bool() const {
        return has_value_ ? &optional::has_value : DEEPFW_NULLPTR;
    }

private:
    void destruct_current_value();
    void construct_with_value(const T &value);

    T &get_data();
    const T &get_data() const;

    bool has_value_;
    typename deepfw::core::aligned_storage<sizeof(T), deepfw::core::alignment_of<T>::value>::type value_storage_;
};

extern deepfw::core::nullopt_t nullopt;

} /* core */
} /* deepfw */

namespace std {

template <typename T>
inline void swap(deepfw::core::optional<T> &a, deepfw::core::optional<T> &b) {
    a.swap(b);
}

}

template <typename T>
inline deepfw::core::optional<T>::optional() : has_value_(false)
{
}

template <typename T>
inline deepfw::core::optional<T>::optional(deepfw::core::nullopt_t) : has_value_(false)
{
}

template <typename T>
inline deepfw::core::optional<T>::optional(const T &value) : has_value_(false)
{
    construct_with_value(value);
}

template <typename T>
inline deepfw::core::optional<T>::optional(const deepfw::core::optional<T> &other) : has_value_(false)
{
    if(other.has_value_)
        construct_with_value(other.get_data());
}

template <typename T>
inline deepfw::core::optional<T>::~optional()
{
    destruct_current_value();
}

template <typename T>
inline void deepfw::core::optional<T>::swap(deepfw::core::optional<T> &other)
{
    if(has_value_ == other.has_value_) {
        using std::swap;

        if(has_value_)
            swap(get_data(), other.get_data());
    } else {
        if(has_value_) {
            other.construct_with_value(get_data());
            destruct_current_value();
        } else if(other.has_value_) {
            construct_with_value(other.get_data());
            other.destruct_current_value();
        }
    }
}

template <typename T>
inline bool deepfw::core::optional<T>::has_value() const
{
    return has_value_;
}

template <typename T>
inline T &deepfw::core::optional<T>::value()
{
    if(!has_value_)
        throw deepfw::core::bad_optional_access();

    return reinterpret_cast<T &>(value_storage_);
}

template <typename T>
inline const T &deepfw::core::optional<T>::value() const
{
    if(!has_value_)
        throw deepfw::core::bad_optional_access();

    return reinterpret_cast<const T &>(value_storage_);
}

template <typename T>
inline T *deepfw::core::optional<T>::operator->()
{
    return reinterpret_cast<T *>(&value_storage_);
}

template <typename T>
inline const T *deepfw::core::optional<T>::operator->() const
{
    return reinterpret_cast<const T *>(&value_storage_);
}

template <typename T>
inline T &deepfw::core::optional<T>::operator*()
{
    return reinterpret_cast<T &>(value_storage_);
}

template <typename T>
inline const T &deepfw::core::optional<T>::operator*() const
{
    return reinterpret_cast<const T &>(value_storage_);
}

template <typename T>
inline deepfw::core::optional<T> &deepfw::core::optional<T>::operator=(deepfw::core::nullopt_t)
{
    destruct_current_value();
    return *this;
}

template <typename T>
inline deepfw::core::optional<T> &deepfw::core::optional<T>::operator=(const T &value)
{
    destruct_current_value();
    construct_with_value(value);
    return *this;
}

template <typename T>
inline deepfw::core::optional<T> &deepfw::core::optional<T>::operator=(const deepfw::core::optional<T> &other)
{
    destruct_current_value();

    if(other.has_value_)
        construct_with_value(other.get_data());

    return *this;
}

template <typename T>
inline void deepfw::core::optional<T>::destruct_current_value()
{
    if(has_value_) {
        get_data().~T();
        has_value_ = false;
    }
}

template <typename T>
inline void deepfw::core::optional<T>::construct_with_value(const T &value)
{
    new (&value_storage_) T(value);
    has_value_ = true;
}

template <typename T>
inline T &deepfw::core::optional<T>::get_data()
{
    return reinterpret_cast<T &>(value_storage_);
}

template <typename T>
inline const T &deepfw::core::optional<T>::get_data() const
{
    return reinterpret_cast<const T &>(value_storage_);
}

#endif /* __DEEPFW_CORE_OPTIONAL_HPP_INCLUDED */
