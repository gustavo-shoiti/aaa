#ifndef DEEP_LAUNCHER_CURL_FUNCTIONS_HPP_INCLUDED
#define DEEP_LAUNCHER_CURL_FUNCTIONS_HPP_INCLUDED

#include "deep/launcher/curl/config.hpp"

#include "deep/core/pimpl.hpp"

#include <curl/curl.h>

#include <type_traits>
#include <functional>
#include <tuple>
#include <string>

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace curl {
namespace detail {

template <typename From, typename To> struct all_is_convertible;
template <bool IsFunction, typename, typename...> struct c_function_arguments_match_impl;

template <typename... From>
struct all_is_convertible<std::tuple<From...>, std::tuple<>> : std::false_type {};

template <typename... To>
struct all_is_convertible<std::tuple<>, std::tuple<To...>> : std::false_type {};

template <typename From, typename To>
struct all_is_convertible<std::tuple<From>, std::tuple<To>> : std::is_convertible<From, To> {};

template <>
struct all_is_convertible<std::tuple<>, std::tuple<>> : std::true_type {};

template <typename From1, typename To1, typename... FromN, typename... ToN>
struct all_is_convertible<std::tuple<From1, FromN...>, std::tuple<To1, ToN...>>
        : std::integral_constant<bool, std::is_convertible<From1, To1>::value &&
                                       all_is_convertible<std::tuple<FromN...>, std::tuple<ToN...>>::value>
{
};

template <typename T, typename... U>
struct c_function_arguments_match_impl<false, T, U...> : std::false_type {};

template <typename R, typename... RArgs, typename... Args>
struct c_function_arguments_match_impl<true, R(RArgs...), Args...> : all_is_convertible<std::tuple<Args...>, std::tuple<RArgs...>> {};

template <typename F, typename... Args>
struct c_function_arguments_match : c_function_arguments_match_impl<std::is_function<F>::value, F, Args...> {};

struct functions_data;

} /* detail */

#define DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE( _m_Name, _m_Type ) \
    template <typename... Args> \
    DEEPBASE_LAUNCHERCURL_VISIBILITY_METHODTEMPLATE \
    std::enable_if_t< \
        deep::launcher::curl::detail::c_function_arguments_match<_m_Type, Args&&...>::value, \
        std::function<_m_Type>::result_type \
    > _m_Name(Args &&... a) const noexcept(noexcept(::_m_Name(std::forward<Args>(a)...))) { \
        return reinterpret_cast<std::add_pointer_t<_m_Type>>(this->get_function_pointer(#_m_Name))(std::forward<Args>(a)...); \
    }

#define DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION( _m_Name ) DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE( _m_Name, decltype(::_m_Name) )

class DEEPBASE_LAUNCHERCURL_VISIBILITY_CLASS functions
{
public:
    functions();
    functions(const functions &) = delete;
    ~functions();

#undef curl_easy_getinfo
#undef curl_easy_setopt

    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(curl_easy_cleanup)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(curl_easy_init)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(curl_easy_perform)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(curl_easy_strerror)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(curl_slist_append)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(curl_slist_free_all)

    template <typename... Args>
    DEEPBASE_LAUNCHERCURL_VISIBILITY_METHODTEMPLATE CURLcode curl_easy_getinfo(CURL *curl, CURLINFO info, Args &&... a) const {
        using f_type = decltype(&::curl_easy_getinfo);
        return reinterpret_cast<f_type>(this->get_function_pointer("curl_easy_getinfo"))(curl, info, std::forward<Args>(a)...);
    }

    template <typename... Args>
    DEEPBASE_LAUNCHERCURL_VISIBILITY_METHODTEMPLATE CURLcode curl_easy_setopt(CURL *curl, CURLoption option, Args &&... a) const {
        using f_type = decltype(&::curl_easy_setopt);
        return reinterpret_cast<f_type>(this->get_function_pointer("curl_easy_setopt"))(curl, option, std::forward<Args>(a)...);
    }

    functions &operator=(const functions &) = delete;

private:
    friend deep::launcher::curl::detail::functions_data;

    /* Esse métodos estão declarados aqui mas não são implementados de propósito */
    functions(functions &&) noexcept;
    functions &operator=(functions &&) noexcept;
    /* */

    void *get_function_pointer(const std::string &name) const noexcept;

    deep::core::pimpl::container<deep::launcher::curl::detail::functions_data> impl_;
};

#undef DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION
#undef DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE

} /* curl */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /* DEEP_LAUNCHER_CURL_FUNCTIONS_HPP_INCLUDED */
