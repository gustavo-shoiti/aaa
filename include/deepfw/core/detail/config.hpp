#ifndef __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED

#include "deepfw/core/detail/module_version.hpp"
#include "deepfw/core/detail/compilerdetection.hpp"
#include "deepfw/core/detail/systemdetection.hpp"

/*
* Macros possivelmente definidas por esse arquivo:
*
* + DEEP_OBJECTFORMAT_<format>: Indica o formato utilizado nos objetos, executáveis, libs...
*                               Valores possíveis para <format>:
*
*                                   ELF - Executable and Linkable Format, utilizando principalmente no Linux (https://en.wikipedia.org/wiki/Executable_and_Linkable_Format)
*                                   COFF - Utilizado pelo Windows e (antigamente) pelo Unix (https://en.wikipedia.org/wiki/COFF)
*
* + DEEP_SYSTEMABI_<abi>: Indica qual a ABI do sistema para o qual o projeto está sendo compilado
*                         Valores possíveis para <abi>:
*
*                             MICROSOFT - ABI utilizada no Windows. Mais informações podem ser obtidas no links abaixo:
*                                             * https://docs.microsoft.com/en-us/cpp/build/x64-software-conventions
*                                             * https://docs.microsoft.com/en-us/cpp/build/overview-of-arm-abi-conventions
*                                             * https://docs.microsoft.com/en-us/cpp/cpp/exception-handling-in-visual-cpp
*                                             * https://docs.microsoft.com/en-us/cpp/cpp/calling-conventions
*                                             * https://docs.microsoft.com/en-us/cpp/cpp/exception-handling-in-visual-cpp
*                             ITANIUM - ABI utilizada em praticamente todos os outros sistemas. Para mais informações:
*                                           * http://refspecs.linuxbase.org
*                                           * http://refspecs.linuxbase.org/cxxabi-1.86.html
*
* + DEEP_VISIBILITY_<visibility>: Define a visibilidade de um tipo, função, variável
*                                 Valores possíveis para <visibility>:
*
*                                     HIDDEN   - Indica que o símbolo não deve ser visivel fora do DSO/DLL
*                                     EXPORTED - Indica que o símbolo está definido no DSO/DLL atual e deve ser exportado
*                                     IMPORTED - Indica que o símbolo não está definido no DLL/DSO/archive/executable atual e deve ser importado
*                                     INLINE   - Tenta fazer com que a função seja sempre "inlinezada" e, quando for necessário existir
*                                                uma copia não-inline da função, esta cópia esteja presente no binário que precisou dela.
*                                                Um dos casos de uma cópia não-inline ser necessária é quando o endereço de uma
*                                                função inline é obtido.
*/

/* Object format */
#if defined(__ELF__)
#define DEEP_OBJECTFORMAT_ELF
#elif defined(DEEP_OS_WINDOWS)
#define DEEP_OBJECTFORMAT_COFF
#else
#error O formato do objeto não pode ser identificado
#endif

/* System ABI */
#if defined(DEEP_OS_WINDOWS)
#define DEEP_SYSTEMABI_MICROSOFT
#else
#define DEEP_SYSTEMABI_ITANIUM
#endif

/* Visibility */
#if defined(DEEP_OBJECTFORMAT_COFF)
#define DEEP_VISIBILITY_HIDDEN
#define DEEP_VISIBILITY_TEMPLATE
#define DEEP_VISIBILITY_ENUM
#define DEEP_VISIBILITY_FUNCTION_1 __declspec(dllexport)
#define DEEP_VISIBILITY_FUNCTION_2 __declspec(dllimport)
#define DEEP_VISIBILITY_CLASS_1    __declspec(dllexport)
#define DEEP_VISIBILITY_CLASS_2    __declspec(dllimport)
#define DEEP_VISIBILITY_VARIABLE_1 __declspec(dllexport)
#define DEEP_VISIBILITY_VARIABLE_2 __declspec(dllimport)

#if defined(DEEP_COMPILER_MSVC)
#define DEEP_VISIBILITY_INLINE __forceinline
#else
#define DEEP_VISIBILITY_INLINE __attribute__((always_inline))
#endif

//#define DEEP_VISIBILITY_HIDDEN
//#define DEEP_VISIBILITY_EXPORTED __declspec(dllexport)
//#define DEEP_VISIBILITY_IMPORTED __declspec(dllimport)
//
//#if defined(DEEP_COMPILER_MSVC)
//#define DEEP_VISIBILITY_INLINE __forceinline
//#else
//#define DEEP_VISIBILITY_INLINE __attribute__((always_inline))
//#endif
#else
#define DEEP_VISIBILITY_HIDDEN     __attribute__((visibility("hidden")))
#define DEEP_VISIBILITY_FUNCTION_1 __attribute__((visibility("default")))
#define DEEP_VISIBILITY_FUNCTION_2 __attribute__((visibility("default")))
#define DEEP_VISIBILITY_CLASS_1    __attribute__((visibility("default")))
#define DEEP_VISIBILITY_CLASS_2    __attribute__((visibility("default")))
#define DEEP_VISIBILITY_INLINE     __attribute__((visibility("hidden"), always_inline))

#if defined(DEEP_COMPILER_CLANG) && DEEP_COMPILER_VERSION >= DEEP_COMPILER_MAKEVERSION(3, 3, 0)
#define DEEP_VISIBILITY_TEMPLATE __attribute__((type_visibility("default")))
#define DEEP_VISIBILITY_ENUM     __attribute__((type_visibility("default")))
#else
#define DEEP_VISIBILITY_TEMPLATE __attribute__((visibility("default")))
#define DEEP_VISIBILITY_ENUM
#endif

//#define DEEP_VISIBILITY_HIDDEN   __attribute__((visibility("hidden")))
//#define DEEP_VISIBILITY_EXPORTED __attribute__((visibility("default")))
//#define DEEP_VISIBILITY_IMPORTED __attribute__((visibility("default")))
//#define DEEP_VISIBILITY_INLINE   __attribute__((visibility("hidden"), always_inline))
#endif

/* ABI namespace */
#if defined(DEEP_SYSTEMABI_MICROSOFT)
/*
* Nessa ABI o tipo de retorno também faz parte do nome do símbolo, então, somente o
* nome do namespace é suficiente.
*/
#define DEEP_ABI_NAMESPACE_TAG(_m_Prefix, _m_Version)
#else
#define DEEP_ABI_NAMESPACE_TAG_IMPL(_m_Prefix, _m_Version) __attribute__((abi_tag(_m_Prefix # _m_Version)))
#define DEEP_ABI_NAMESPACE_TAG(_m_Prefix, _m_Version)      DEEP_ABI_NAMESPACE_TAG_IMPL(_m_Prefix, _m_Version)
#endif

#define DEEP_ABI_NAMESPACE_NAME_IMPL(_m_Version) v ## _m_Version
#define DEEP_ABI_NAMESPACE_NAME(_m_Version) DEEP_ABI_NAMESPACE_NAME_IMPL(_m_Version)

#define DEEPFW_VERSIONNAMESPACE_BEGIN \
    inline namespace DEEP_ABI_NAMESPACE_NAME(DEEP_BASEMODULEVERSION_MAJOR) DEEP_ABI_NAMESPACE_TAG("deepfw_", DEEP_BASEMODULEVERSION_MAJOR) {

#define DEEPFW_VERSIONNAMESPACE_END \
    }

//#if defined(DEEP_STATIC_LIBRARY)
//    #define DEEPFW_CORELIBRARY_PUBLIC
//    #define DEEPFW_CORELIBRARY_PRIVATE
//#else
//    #if defined(DEEP_BUILDING_CORE_LIBRARY)
//        #define DEEPFW_CORELIBRARY_PUBLIC  DEEP_VISIBILITY_EXPORTED
//        #define DEEPFW_CORELIBRARY_PRIVATE DEEP_VISIBILITY_HIDDEN
//    #else
//        #define DEEPFW_CORELIBRARY_PUBLIC  DEEP_VISIBILITY_IMPORTED
//        #define DEEPFW_CORELIBRARY_PRIVATE DEEP_VISIBILITY_IMPORTED
//    #endif
//#endif

#if defined(DEEP_STATIC_LIBRARY)
    #define DEEPBASE_CORELIBRARY_HIDDEN
    #define DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY
    #define DEEPBASE_CORELIBRARY_ALWAYS_INLINE
    #define DEEPBASE_CORELIBRARY_CLASS_VISIBILITY
    #define DEEPBASE_CORELIBRARY_TEMPLATE_VISIBILITY
    #define DEEPBASE_CORELIBRARY_ENUM_VISIBILITY
    #define DEEPBASE_CORELIBRARY_VARIABLE_VISIBILITY
#else
    #if defined(DEEP_BUILDING_CORE_LIBRARY)
        #define DEEPBASE_CORELIBRARY_HIDDEN              DEEP_VISIBILITY_HIDDEN
        #define DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY DEEP_VISIBILITY_FUNCTION_1
        #define DEEPBASE_CORELIBRARY_ALWAYS_INLINE       DEEP_VISIBILITY_INLINE
        #define DEEPBASE_CORELIBRARY_CLASS_VISIBILITY    DEEP_VISIBILITY_CLASS_1
        #define DEEPBASE_CORELIBRARY_TEMPLATE_VISIBILITY DEEP_VISIBILITY_TEMPLATE
        #define DEEPBASE_CORELIBRARY_ENUM_VISIBILITY     DEEP_VISIBILITY_ENUM
        #define DEEPBASE_CORELIBRARY_VARIABLE_VISIBILITY DEEP_VISIBILITY_VARIABLE_1
    #else
        #define DEEPBASE_CORELIBRARY_HIDDEN              DEEP_VISIBILITY_HIDDEN
        #define DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY DEEP_VISIBILITY_FUNCTION_2
        #define DEEPBASE_CORELIBRARY_ALWAYS_INLINE       DEEP_VISIBILITY_INLINE
        #define DEEPBASE_CORELIBRARY_CLASS_VISIBILITY    DEEP_VISIBILITY_CLASS_2
        #define DEEPBASE_CORELIBRARY_TEMPLATE_VISIBILITY DEEP_VISIBILITY_TEMPLATE
        #define DEEPBASE_CORELIBRARY_ENUM_VISIBILITY     DEEP_VISIBILITY_ENUM
        #define DEEPBASE_CORELIBRARY_VARIABLE_VISIBILITY DEEP_VISIBILITY_VARIABLE_2
    #endif
#endif

#endif /* __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED */
