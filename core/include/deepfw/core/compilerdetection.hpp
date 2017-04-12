#ifndef __DEEPFW_CORE_COMPILERDETECTION_HPP_INCLUDED
#define __DEEPFW_CORE_COMPILERDETECTION_HPP_INCLUDED

#include "deepfw/core/config.hpp"

#if defined(__GNUC__)
#define DEEPFW_COMPILER_GCC

#define DEEPFW_GCC_MAKEVERSION( _m_Maj, _m_Min, _m_Rel ) ( ( ( _m_Maj ) * 10000 ) + ( ( _m_Min ) * 100 ) + ( _m_Rel ) )
#define DEEPFW_GCC_VERSION DEEPFW_GCC_MAKEVERSION( __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__ )

#define DEEPFW_DECL_EXPORT __attribute__((visibility("default")))
#define DEEPFW_DECL_IMPORT __attribute__((visibility("default")))
#define DEEPFW_DECL_HIDDEN __attribute__((visibility("hidden")))

#define DEEPFW_ALIGNAS(_m_Alignment) __attribute__((aligned(_m_Alignment))) /* [C++11]: use alignas */
#else
#error Compiler not supported
#endif

#endif /* __DEEPFW_CORE_COMPILERDETECTION_HPP_INCLUDED */
