#ifndef DEEP_JSON_NUMBER_HPP_INCLUDED
#define DEEP_JSON_NUMBER_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class number_impl;

} /* detail */

class value;

class DEEPBASE_JSON_VISIBILITY_CLASS number
{
    template <typename T, typename... I>
    using is_valid_integer_impl = deep::core::disjunction<std::is_same<T, I>...>;

    template <typename T>
    using is_valid_integer = number::is_valid_integer_impl<
                                 T,
                                 signed char,
                                 unsigned char,
                                 short int,
                                 unsigned short int,
                                 int,
                                 unsigned int,
                                 long int,
                                 unsigned long int,
                                 long long int,
                                 unsigned long long int
                             >;

    template <typename T, typename R = void>
    using enable_if_signed_integer_t = std::enable_if_t<
                                           number::is_valid_integer<T>::value && std::is_signed<T>::value,
                                           R
                                       >;

    template <typename T, typename R = void>
    using enable_if_unsigned_integer_t = std::enable_if_t<
                                             number::is_valid_integer<T>::value && std::is_unsigned<T>::value,
                                             R
                                         >;

public:
    number() noexcept;
    number(number &&other) noexcept;
    number(const number &other);
    ~number();

    template <typename T, number::enable_if_signed_integer_t<T, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE number(T &&n)
        : number()
    {
        *this = std::forward<T>(n);
    }

    template <typename T, number::enable_if_unsigned_integer_t<T, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE number(T &&n)
        : number()
    {
        *this = std::forward<T>(n);
    }

    void swap(number &other) noexcept;

    bool is_int() const;
    int get_int() const;

    bool is_uint() const;
    unsigned int get_uint() const;

    bool is_lint() const;
    long int get_lint() const;

    bool is_ulint() const;
    unsigned long int get_ulint() const;

    bool is_llint() const;
    long long int get_llint() const;

    bool is_ullint() const;
    unsigned long long int get_ullint() const;

    number &operator=(number &&other) noexcept;
    number &operator=(const number &other);

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE number::enable_if_signed_integer_t<T, number &> operator=(T &&n)
    {
        this->set_number(static_cast<long long>(n));
        return *this;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE number::enable_if_unsigned_integer_t<T, number &> operator=(T &&n)
    {
        this->set_number(static_cast<unsigned long long>(n));
        return *this;
    }

private:
    friend class deep::json::value;

    void set_number(long long int value);
    void set_number(unsigned long long int value);

    deep::core::pimpl_ptr<deep::json::detail::number_impl> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

namespace std {

inline void swap(deep::json::number &a, deep::json::number &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_JSON_NUMBER_HPP_INCLUDED */
