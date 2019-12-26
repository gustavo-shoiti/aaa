#ifndef DEEP_JSON_ARRAY_HPP_INCLUDED
#define DEEP_JSON_ARRAY_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/stdlib_conversions.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class array;
class value;

namespace detail {

template <typename T, typename U>
struct enable_default_make_json_array_impl : std::enable_if<
                                                 deep::json::detail::is_std_container_compatible_with_array<T>::value,
                                                 U
                                             >
{
};

template <typename T, std::size_t N, typename U>
struct enable_default_make_json_array_impl<T[N], U> : std::enable_if<
                                                          std::is_constructible<deep::json::value, T>::value && !deep::core::is_char<T>::value,
                                                          U
                                                      >
{
};

template <typename T, typename U>
struct enable_default_make_json_array : deep::json::detail::enable_default_make_json_array_impl<std::remove_reference_t<T>, U>
{
};

template <typename T, typename U>
using enable_default_make_json_array_t = typename deep::json::detail::enable_default_make_json_array<T, U>::type;

} /* detail */

template <typename T>
deep::json::detail::enable_default_make_json_array_t<T, deep::json::array> make_json_array(T &&t);

namespace detail {

template <typename T, typename... Args>
struct is_array_compatible_impl : std::false_type {};

template <typename... Args>
struct is_array_compatible_impl<deep::core::void_t<decltype(make_json_array(std::declval<Args &&>()...))>, Args...>
    : std::true_type
{
};

template <typename... Args>
struct is_array_compatible : deep::json::detail::is_array_compatible_impl<deep::core::void_t<>, Args...>
{
};

} /* detail */

class DEEPBASE_JSON_VISIBILITY_CLASS array
{
public:
    struct pimpl_allocator_type;

    array() noexcept;
    array(array &&other) noexcept;
    array(const array &other);
    ~array();

    /*
    * Este constructor está declarado desta maneira para que seja possível que o
    * std::initializer_list seja instanciado somente no momento da utilização já que
    * o std::initializer_list não pode ser utilizado com tipos incompletos.
    */
    template <typename T = deep::json::value>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE array(std::initializer_list<deep::core::type_identity_t<T>> ilist)
        : array()
    {
        for(auto &v : ilist)
            this->append(v);
    }

    template <typename... Args, std::enable_if_t<deep::json::detail::is_array_compatible<Args...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE array(Args &&... a)
        : array()
    {
        *this = make_json_array(std::forward<Args>(a)...);
    }

    bool is_empty() const noexcept;
    std::size_t get_size() const noexcept;

    deep::json::value *get_data() noexcept;
    const deep::json::value *get_data() const noexcept;

    void swap(array &other) noexcept;    void clear() noexcept;
    void append(deep::json::value &&v);
    void append(const deep::json::value &v);
    void prepend(deep::json::value &&v);
    void prepend(const deep::json::value &v);
    void insert(std::size_t index, deep::json::value &&v);
    void insert(std::size_t index, const deep::json::value &v);
    void remove(std::size_t index);
    void remove(std::size_t index, std::size_t count);
    void resize(std::size_t count);
    void resize(std::size_t count, const deep::json::value &v);

    array &operator=(array &&other) noexcept;
    array &operator=(const array &other);
    deep::json::value &operator[](std::size_t n) &;
    const deep::json::value &operator[](std::size_t n) const &;
    deep::json::value &&operator[](std::size_t n) &&;
    const deep::json::value &&operator[](std::size_t n) const &&;

    template <typename T = deep::json::value>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE array &operator=(std::initializer_list<deep::core::type_identity_t<T>> ilist) {
        deep::json::array(ilist).swap(*this);
        return *this;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<deep::json::detail::is_array_compatible<T>::value, array &> operator=(T &&t)
    {
        *this = make_json_array(std::forward<T>(t));
        return *this;
    }

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::array &a, deep::json::array &b) noexcept {
        a.swap(b);
    }

    DEEPBASE_JSON_VISIBILITY_FUNCTION friend deep::json::value *begin(deep::json::array &a) noexcept;
    DEEPBASE_JSON_VISIBILITY_FUNCTION friend const deep::json::value *begin(const deep::json::array &a) noexcept;
    DEEPBASE_JSON_VISIBILITY_FUNCTION friend deep::json::value *end(deep::json::array &a) noexcept;
    DEEPBASE_JSON_VISIBILITY_FUNCTION friend const deep::json::value *end(const deep::json::array &a) noexcept;

    deep::core::pimpl::storage<array> impl_;
};

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE deep::json::detail::enable_default_make_json_array_t<
                                              T,
                                              deep::json::array
                                          > make_json_array(T &&t)
{
    deep::json::array json_array;

    for(auto &&e : std::forward<T>(t))
        json_array.append(std::forward<deep::core::copy_cvref_t<std::remove_reference_t<decltype(e)>, T &&>>(e));

    return json_array;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_ARRAY_HPP_INCLUDED */
