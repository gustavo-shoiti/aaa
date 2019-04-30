#ifndef DEEP_LAUNCHER_LIBXML2_FUNCTIONS_HPP_INCLUDED
#define DEEP_LAUNCHER_LIBXML2_FUNCTIONS_HPP_INCLUDED

#include "deep/launcher/libxml2/config.hpp"

#include "deep/core/pimpl.hpp"

#include <libxml/tree.h>
#include <libxml/xpathInternals.h>
#include <libxml/c14n.h>

#include <type_traits>
#include <functional>
#include <tuple>
#include <string>

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace libxml2 {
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

} /* data */

#define DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE( _m_Name, _m_Type ) \
    template <typename... Args> \
    DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHODTEMPLATE \
    std::enable_if_t< \
        deep::launcher::libxml2::detail::c_function_arguments_match<_m_Type, Args&&...>::value, \
        std::function<_m_Type>::result_type \
    > _m_Name(Args &&... a) const noexcept(noexcept(::_m_Name(std::forward<Args>(a)...))) { \
        return reinterpret_cast<std::add_pointer_t<_m_Type>>(this->get_function_pointer(#_m_Name))(std::forward<Args>(a)...); \
    }

#define DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION( _m_Name ) DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE( _m_Name, decltype(::_m_Name) )

class DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASS functions
{
public:
    functions();
    functions(const functions &) = delete;
    ~functions();

    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlAddChild)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlCopyDoc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlCopyNode)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlDocDumpMemoryEnc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlDocGetRootElement)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlFreeNode)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlFreeDoc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlHasNsProp)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlNewCDataBlock)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlNewDoc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlNewNode)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlNewTextLen)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlNodeGetContent)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlReadFile)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlReadMemory)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlSaveFileEnc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlSetNsProp)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlStrlen)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlUnlinkNode)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlUnsetProp)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlXPathNodeSetContains)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlOutputBufferCreateIO)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlXPathNodeSetCreate)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlOutputBufferClose)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlXPathFreeNodeSet)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(xmlC14NExecute)

    /*
    * Esta função está separada para evitar um warning (tratado como erro) do
    * GCC >= 6.0 que informa que os atributos da ::xmlGenericErrorFunc() serão ignorados
    * no template.
    */
    inline void initGenericErrorDefaultFunc(::xmlGenericErrorFunc *f) const noexcept {
        this->run_set_init_generic_error_func(f);
    }

    inline void xmlFree(void *mem) const noexcept {
        this->run_xml_free_function(mem);
    }

    functions &operator=(const functions &) = delete;

private:
    friend deep::launcher::libxml2::detail::functions_data;

    /* Esse métodos estão declarados aqui mas não são implementados de propósito */
    functions(functions &&) noexcept;
    functions &operator=(functions &&) noexcept;
    /* */

    void run_xml_free_function(void *mem) const noexcept;
    void run_set_init_generic_error_func(::xmlGenericErrorFunc *f) const noexcept;
    void *get_function_pointer(const std::string &name) const noexcept;

    deep::core::pimpl::container<deep::launcher::libxml2::detail::functions_data> impl_;
};

#undef DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION
#undef DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE

} /* libxml2 */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /*  DEEP_LAUNCHER_LIBXML2_FUNCTIONS_HPP_INCLUDED */
