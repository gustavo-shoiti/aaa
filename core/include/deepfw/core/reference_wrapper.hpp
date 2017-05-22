#ifndef __DEEPFW_CORE_REFERENCE_WRAPPER_HPP_INCLUDED
#define __DEEPFW_CORE_REFERENCE_WRAPPER_HPP_INCLUDED

namespace deepfw {
namespace core {
namespace detail {

template <typename T>
inline T *__addressof(T &t) /* [C++11]: noexcept */ {
    return reinterpret_cast<T *>(const_cast<char *>(&reinterpret_cast<const volatile char &>(t)));
}

}

/* TODO: implementar operator() no reference_wrapper */
/* [C++11]: std::reference_wrapper */
template <typename T> class reference_wrapper
{
public:
    typedef T type;

    reference_wrapper(T &t); /* [C++11]: noexcept */
    reference_wrapper(const reference_wrapper &other); /* [C++11]: noexcept */

    /* [C++11]: FIXME: reference_wrapper(T &&) tem que ser desativado */

    T &get() const; /* [C++11]: noexcept */
    operator T &() const; /* [C++11]: noexcept */

    reference_wrapper &operator=(const reference_wrapper &other); /* [C++11]: noexcept */

private:
    T *value_;
};

/* [C++11]: std::ref e std::cref */
template <typename T>
deepfw::core::reference_wrapper<T> ref(T &t); /* [C++11]: noexcept */

template <typename T>
deepfw::core::reference_wrapper<T> ref(deepfw::core::reference_wrapper<T> t); /* [C++11]: noexcept */

template <typename T>
deepfw::core::reference_wrapper<const T> cref(const T &t); /* [C++11]: noexcept */

template <typename T>
deepfw::core::reference_wrapper<const T> cref(deepfw::core::reference_wrapper<T> t); /* [C++11]: noexcept */

} /* core */
} /* deepfw */

template <typename T>
inline deepfw::core::reference_wrapper<T>::reference_wrapper(T &t) : value_(deepfw::core::detail::__addressof(t))
{
}

template <typename T>
inline deepfw::core::reference_wrapper<T>::reference_wrapper(const deepfw::core::reference_wrapper<T> &other)
    : value_(other.value_)
{
}

template <typename T>
inline deepfw::core::reference_wrapper<T> &deepfw::core::reference_wrapper<T>::operator=(const deepfw::core::reference_wrapper<T> &other)
{
    this->value_ = other.value_;
    return *this;
}

template <typename T>
inline T &deepfw::core::reference_wrapper<T>::get() const
{
    return *this->value_;
}

template <typename T>
inline deepfw::core::reference_wrapper<T>::operator T &() const
{
    return *this->value_;
}

template <typename T>
inline deepfw::core::reference_wrapper<T> deepfw::core::ref(T &t) /* [C++11]: noexcept */
{
    return deepfw::core::reference_wrapper<T>(t);
}

template <typename T>
inline deepfw::core::reference_wrapper<T> deepfw::core::ref(deepfw::core::reference_wrapper<T> t) /* [C++11]: noexcept */
{
    return deepfw::core::ref(t.get());
}

template <typename T>
inline deepfw::core::reference_wrapper<const T> deepfw::core::cref(const T &t) /* [C++11]: noexcept */
{
    return deepfw::core::reference_wrapper<const T>(t);
}

template <typename T>
inline deepfw::core::reference_wrapper<const T> deepfw::core::cref(deepfw::core::reference_wrapper<T> t) /* [C++11]: noexcept */
{
    return deepfw::core::cref(t.get());
}

#endif /* __DEEPFW_CORE_REFERENCE_WRAPPER_HPP_INCLUDED */
