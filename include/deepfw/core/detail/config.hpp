#ifndef __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED

#include "deepfw/core/detail/module_version.hpp"
#include "deepfw/core/detail/compilerdetection.hpp"
#include "deepfw/core/detail/systemdetection.hpp"

/* visibility */
#if defined(DEEPFW_COMPIMPL_EXPORTSYMBOL) && \
    defined(DEEPFW_COMPIMPL_IMPORTSYMBOL) && \
    defined(DEEPFW_COMPIMPL_HIDESYMBOL)

#define DEEPFW_DECL_EXPORT DEEPFW_COMPIMPL_EXPORTSYMBOL
#define DEEPFW_DECL_IMPORT DEEPFW_COMPIMPL_IMPORTSYMBOL
#define DEEPFW_DECL_HIDDEN DEEPFW_COMPIMPL_HIDESYMBOL
#else
#error Este compilador não suporta todos os atributos de visibilidade de símbolos
#endif

#define DEEPFW_ABI_NAMESPACE_NAME_IMPL(_m_Version) v ## _m_Version
#define DEEPFW_ABI_NAMESPACE_TAG_IMPL(_m_Prefix, _m_Version) _m_Prefix # _m_Version

#define DEEPFW_ABI_NAMESPACE_NAME(_m_Version) DEEPFW_ABI_NAMESPACE_NAME_IMPL(_m_Version)
#define DEEPFW_ABI_NAMESPACE_TAG(_m_Prefix, _m_Version) DEEPFW_ABI_NAMESPACE_TAG_IMPL(_m_Prefix, _m_Version)

#define DEEPFW_VERSIONNAMESPACE_BEGIN \
    inline namespace DEEPFW_ABI_NAMESPACE_NAME(DEEP_BASEMODULEVERSION_MAJOR) __attribute__((abi_tag(DEEPFW_ABI_NAMESPACE_TAG("deepfw_", DEEP_BASEMODULEVERSION_MAJOR)))) {

#define DEEPFW_VERSIONNAMESPACE_END \
    }

#if defined(DEEP_STATIC_LIBRARY)
    #define DEEPFW_CORELIBRARY_PUBLIC
    #define DEEPFW_CORELIBRARY_PRIVATE
#else
    #if defined(DEEP_BUILDING_CORE_LIBRARY)
        #define DEEPFW_CORELIBRARY_PUBLIC  DEEPFW_DECL_EXPORT
        #define DEEPFW_CORELIBRARY_PRIVATE DEEPFW_DECL_HIDDEN
    #else
        #define DEEPFW_CORELIBRARY_PUBLIC  DEEPFW_DECL_IMPORT
        #define DEEPFW_CORELIBRARY_PRIVATE DEEPFW_DECL_HIDDEN
    #endif
#endif

#endif /* __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED */
