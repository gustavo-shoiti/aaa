#ifndef DEEP_CORE_CONFIG_HPP_INCLUDED
#define DEEP_CORE_CONFIG_HPP_INCLUDED

#include "deep/core/version.h"
#include "deep/core/detail/system_detection.hpp"
#include "deep/core/detail/compilerdetection.hpp"
#include "deep/core/detail/processor_detection.hpp"

#if defined(__ELF__)
    #define DEEP_OBJECTFORMAT_ELF
#elif defined(DEEP_OS_WINDOWS)
    #define DEEP_OBJECTFORMAT_COFF
#else
    #error Unknown object format
#endif

#if defined(DEEP_OS_WINDOWS)
    #define DEEP_SYSTEMABI_MICROSOFT
#else
    #define DEEP_SYSTEMABI_ITANIUM
#endif

#if defined(DEEP_SYSTEMABI_MICROSOFT)
    /* Nesta ABI o nome do tipo de retorno também é colocado no nome do símbolo, então, somente o nome do namespace é suficiente. */
    #define DEEP_ABI_NAMESPACE_TAG(_m_Prefix, _m_Version)
#else
    #define DEEP_ABI_NAMESPACE_TAG_IMPL(_m_Prefix, _m_Version) __attribute__((abi_tag(_m_Prefix # _m_Version)))
    #define DEEP_ABI_NAMESPACE_TAG(_m_Prefix, _m_Version)      DEEP_ABI_NAMESPACE_TAG_IMPL(_m_Prefix, _m_Version)
#endif

#define DEEP_ABI_NAMESPACE_NAME_IMPL(_m_Version) v ## _m_Version
#define DEEP_ABI_NAMESPACE_NAME(_m_Version) DEEP_ABI_NAMESPACE_NAME_IMPL(_m_Version)

#define DEEPBASE_VERSIONNAMESPACE_BEGIN \
    inline namespace DEEP_ABI_NAMESPACE_NAME(DEEPBASE_VERSION_MAJOR) DEEP_ABI_NAMESPACE_TAG("deepbase", DEEPBASE_VERSION_MAJOR) {

#define DEEPBASE_VERSIONNAMESPACE_END \
    }

/* ATENÇÃO: Deixar no final! */
#include "deep/core/visibility.h"

#endif /* DEEP_CORE_CONFIG_HPP_INCLUDED */
