#ifndef __DEEPFW_CORE_OPTIONAL_HPP_INCLUDED
#define __DEEPFW_CORE_OPTIONAL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <exception>
#include <type_traits>
#include <functional>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

struct nullopt_t {};
struct in_place_t {};

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY bad_optional_access : public std::exception
{
public:
    bad_optional_access();
    ~bad_optional_access() noexcept;

    const char *what() const noexcept;
};

template <typename T> class optional
{
public:
    optional();
    optional(nullopt_t);
    optional(const T &value);
    optional(const optional &other);
    ~optional();

    template <typename Arg0>
    explicit optional(deepfw::core::in_place_t, Arg0 a0);

    template <typename Arg0, typename Arg1>
    explicit optional(deepfw::core::in_place_t, Arg0 a0, Arg1 a1);

    template <typename Arg0, typename Arg1, typename Arg2>
    explicit optional(deepfw::core::in_place_t, Arg0 a0, Arg1 a1, Arg2 a2);

    template <typename Arg0, typename Arg1, typename Arg2, typename Arg3>
    explicit optional(deepfw::core::in_place_t, Arg0 a0, Arg1 a1, Arg2 a2, Arg3 a3);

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

    inline explicit operator bool() const {
        return this->has_value_;
    }

private:
    template <typename Arg0> void construct_data(Arg0 a0);
    template <typename Arg0, typename Arg1> void construct_data(Arg0 a0, Arg1 a1);
    template <typename Arg0, typename Arg1, typename Arg2> void construct_data(Arg0 a0, Arg1 a1, Arg2 a2);
    template <typename Arg0, typename Arg1, typename Arg2, typename Arg3> void construct_data(Arg0 a0, Arg1 a1, Arg2 a2, Arg3 a3);

    void destruct_data();

    T &get_data();
    const T &get_data() const;

    bool has_value_;
    typename std::aligned_storage<sizeof(T), alignof(T)>::type value_storage_;
};

template <typename T>
deepfw::core::optional<typename std::decay<T>::type> make_optional(const T &value);

template <typename T, typename Arg0>
deepfw::core::optional<T> make_optional(Arg0 a0);

template <typename T, typename Arg0, typename Arg1>
deepfw::core::optional<T> make_optional(Arg0 a0, Arg1 a1);

template <typename T, typename Arg0, typename Arg1, typename Arg2>
deepfw::core::optional<T> make_optional(Arg0 a0, Arg1 a1, Arg2 a2);

template <typename T, typename Arg0, typename Arg1, typename Arg2, typename Arg3>
deepfw::core::optional<T> make_optional(Arg0 a0, Arg1 a1, Arg2 a2, Arg3 a3);

extern DEEPBASE_CORELIBRARY_VARIABLE_VISIBILITY deepfw::core::nullopt_t nullopt;
extern DEEPBASE_CORELIBRARY_VARIABLE_VISIBILITY deepfw::core::in_place_t in_place;

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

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
    this->construct_data<const T &>(std::cref(value));
}

template <typename T>
inline deepfw::core::optional<T>::optional(const deepfw::core::optional<T> &other) : has_value_(false)
{
    if(other.has_value_)
        this->construct_data<const T &>(std::cref(other.get_data()));
}

template <typename T>
inline deepfw::core::optional<T>::~optional()
{
    this->destruct_data();
}

template <typename T>
template <typename Arg0>
inline deepfw::core::optional<T>::optional(deepfw::core::in_place_t, Arg0 a0) : has_value_(false)
{
    this->construct_data<Arg0>(a0);
}

template <typename T>
template <typename Arg0, typename Arg1>
inline deepfw::core::optional<T>::optional(deepfw::core::in_place_t, Arg0 a0, Arg1 a1) : has_value_(false)
{
    this->construct_data<Arg0, Arg1>(a0, a1);
}

template <typename T>
template <typename Arg0, typename Arg1, typename Arg2>
inline deepfw::core::optional<T>::optional(deepfw::core::in_place_t, Arg0 a0, Arg1 a1, Arg2 a2) : has_value_(false)
{
    this->construct_data<Arg0, Arg1, Arg2>(a0, a1, a2);
}

template <typename T>
template <typename Arg0, typename Arg1, typename Arg2, typename Arg3>
inline deepfw::core::optional<T>::optional(deepfw::core::in_place_t, Arg0 a0, Arg1 a1, Arg2 a2, Arg3 a3) : has_value_(false)
{
    this->construct_data<Arg0, Arg1, Arg2, Arg3>(a0, a1, a2, a3);
}

template <typename T>
inline bool deepfw::core::optional<T>::has_value() const
{
    return this->has_value_;
}

template <typename T>
inline T &deepfw::core::optional<T>::value()
{
    if(!this->has_value_)
        throw deepfw::core::bad_optional_access();

    return reinterpret_cast<T &>(this->value_storage_);
}

template <typename T>
inline const T &deepfw::core::optional<T>::value() const
{
    if(!this->has_value_)
        throw deepfw::core::bad_optional_access();

    return reinterpret_cast<const T &>(this->value_storage_);
}

template <typename T>
inline T *deepfw::core::optional<T>::operator->()
{
    return reinterpret_cast<T *>(&this->value_storage_);
}

template <typename T>
inline const T *deepfw::core::optional<T>::operator->() const
{
    return reinterpret_cast<const T *>(&this->value_storage_);
}

template <typename T>
inline T &deepfw::core::optional<T>::operator*()
{
    return reinterpret_cast<T &>(this->value_storage_);
}

template <typename T>
inline const T &deepfw::core::optional<T>::operator*() const
{
    return reinterpret_cast<const T &>(this->value_storage_);
}

template <typename T>
inline deepfw::core::optional<T> &deepfw::core::optional<T>::operator=(deepfw::core::nullopt_t)
{
    this->destruct_data();
    return *this;
}

template <typename T>
inline deepfw::core::optional<T> &deepfw::core::optional<T>::operator=(const T &value)
{
    this->destruct_data();
    this->construct_data<const T &>(std::cref(value));

    return *this;
}

template <typename T>
inline deepfw::core::optional<T> &deepfw::core::optional<T>::operator=(const deepfw::core::optional<T> &other)
{
    if(other.has_value_)
        *this = other.get_data();
    else
        this->destruct_data();

    return *this;
}

template <typename T>
template <typename Arg0>
inline void deepfw::core::optional<T>::construct_data(Arg0 a0)
{
    new (&value_storage_) T(static_cast<Arg0>(a0));
    has_value_ = true;
}

template <typename T>
template <typename Arg0, typename Arg1>
inline void deepfw::core::optional<T>::construct_data(Arg0 a0, Arg1 a1)
{
    new (&value_storage_) T(static_cast<Arg0>(a0), static_cast<Arg1>(a1));
    has_value_ = true;
}

template <typename T>
template <typename Arg0, typename Arg1, typename Arg2>
inline void deepfw::core::optional<T>::construct_data(Arg0 a0, Arg1 a1, Arg2 a2)
{
    new (&value_storage_) T(static_cast<Arg0>(a0), static_cast<Arg1>(a1), static_cast<Arg2>(a2));
    has_value_ = true;
}

template <typename T>
template <typename Arg0, typename Arg1, typename Arg2, typename Arg3>
inline void deepfw::core::optional<T>::construct_data(Arg0 a0, Arg1 a1, Arg2 a2, Arg3 a3)
{
    new (&value_storage_) T(static_cast<Arg0>(a0), static_cast<Arg1>(a1), static_cast<Arg2>(a2), static_cast<Arg3>(a3));
    has_value_ = true;
}

template <typename T>
inline void deepfw::core::optional<T>::destruct_data()
{
    if(this->has_value_) {
        this->get_data().~T();
        this->has_value_ = false;
    }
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

template <typename T>
inline deepfw::core::optional<typename std::decay<T>::type> deepfw::core::make_optional(const T &value)
{
    return deepfw::core::optional<typename std::decay<T>::type>(value);
}

template <typename T, typename Arg0>
inline deepfw::core::optional<T> deepfw::core::make_optional(Arg0 a0)
{
    return deepfw::core::optional<T>(deepfw::core::in_place, static_cast<Arg0>(a0));
}

template <typename T, typename Arg0, typename Arg1>
inline deepfw::core::optional<T> deepfw::core::make_optional(Arg0 a0, Arg1 a1)
{
    return deepfw::core::optional<T>(deepfw::core::in_place, static_cast<Arg0>(a0),
                                                             static_cast<Arg1>(a1));
}

template <typename T, typename Arg0, typename Arg1, typename Arg2>
inline deepfw::core::optional<T> deepfw::core::make_optional(Arg0 a0, Arg1 a1, Arg2 a2)
{
    return deepfw::core::optional<T>(deepfw::core::in_place, static_cast<Arg0>(a0),
                                                             static_cast<Arg1>(a1),
                                                             static_cast<Arg2>(a2));
}

template <typename T, typename Arg0, typename Arg1, typename Arg2, typename Arg3>
inline deepfw::core::optional<T> deepfw::core::make_optional(Arg0 a0, Arg1 a1, Arg2 a2, Arg3 a3)
{
    return deepfw::core::optional<T>(deepfw::core::in_place, static_cast<Arg0>(a0),
                                                             static_cast<Arg1>(a1),
                                                             static_cast<Arg2>(a2),
                                                             static_cast<Arg3>(a3));
}

#endif /* __DEEPFW_CORE_OPTIONAL_HPP_INCLUDED */
