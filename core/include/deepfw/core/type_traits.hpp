#ifndef __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED
#define __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED

namespace deepfw {
namespace core {

/* [C++11]: std::integral_constant */
template <typename T, T V> struct integral_constant {
    typedef T value_type;
    typedef integral_constant type;

    static const T value = V;

    operator value_type() const /* [C++11]: noexcept, constexpr */ {
        return value;
    }
};

/* [C++11]: std::true_type and std::false_type */
typedef deepfw::core::integral_constant<bool, true> true_type;
typedef deepfw::core::integral_constant<bool, false> false_type;

/* [C++11]: std::is_const */
template <typename T> struct is_const : deepfw::core::false_type {};
template <typename T> struct is_const<const T> : deepfw::core::true_type {};

/* [C++11]: std::is_same */
template <typename T, typename U> struct is_same : deepfw::core::false_type {};
template <typename T> struct is_same<T, T> : deepfw::core::true_type {};

/* [C++11]: std::is_lvalue_reference */
template <typename T> struct is_lvalue_reference : deepfw::core::false_type {};
template <typename T> struct is_lvalue_reference<T &> : deepfw::core::true_type {};

/* [C++11]: std::is_pointer */
template <typename T> struct is_pointer : deepfw::core::false_type {};
template <typename T> struct is_pointer<T *> : deepfw::core::true_type {};

/* [C++11]: use alignof */
template <typename T> struct alignment_of
{
private:
    struct __alignment_of_helper {
        char a;
        T b;
    };

public:
    static const unsigned value = sizeof(__alignment_of_helper) - sizeof(T);
};

template <typename T> struct alignment_of<T &> : deepfw::core::alignment_of<T> {};
template <typename T> struct alignment_of<T[]> : deepfw::core::alignment_of<T> {};

/* [C++11]: std::conditional */
template <bool B, typename T, typename U> struct conditional {
    typedef U type;
};

template <typename T, typename U> struct conditional<true, T, U> {
    typedef T type;
};

/* [C++11]: std::enable_if */
template <bool B, typename T = void> struct enable_if {
};

template <typename T> struct enable_if<true, T> {
    typedef T type;
};

/* [C++11]: std::remove_const */
template <typename T> struct remove_const {
    typedef T type;
};

template <typename T> struct remove_const<const T> {
    typedef T type;
};

/* [C++11]: std::remove_volatile */
template <typename T> struct remove_volatile {
    typedef T type;
};

template <typename T> struct remove_volatile<volatile T> {
    typedef T type;
};

/* [C++11]: std::remove_cv */
template <typename T> struct remove_cv {
    typedef typename deepfw::core::remove_const<typename deepfw::core::remove_volatile<T>::type>::type type;
};

/* [C++11]: std::remove_reference */
template <typename T> struct remove_reference {
    typedef T type;
};

template <typename T> struct remove_reference<T &> {
    typedef T type;
};

/* [C++11]: std::remove_pointer */
template <typename T> struct remove_pointer { typedef T type; };
template <typename T> struct remove_pointer<T *> { typedef T type; };
template <typename T> struct remove_pointer<T * const> { typedef T type; };
template <typename T> struct remove_pointer<T * volatile> { typedef T type; };
template <typename T> struct remove_pointer<T * const volatile> { typedef T type; };

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_TYPE_TRAITS_HPP_INCLUDED */
