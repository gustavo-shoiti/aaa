#ifndef __DEEPFRAMEWORK_CORE_COMPILERDETECTION_HPP_INCLUDED
#define __DEEPFRAMEWORK_CORE_COMPILERDETECTION_HPP_INCLUDED

#include "deepframework/core/config.hpp"

#if defined(__GNUC__)
#define DEEPFW_COMPILER_GCC

#define DEEPFW_GCC_MAKEVERSION( _m_Maj, _m_Min, _m_Rel ) ( ( ( _m_Maj ) * 10000 ) + ( ( _m_Min ) * 100 ) + ( _m_Rel ) )
#define DEEPFW_GCC_VERSION DEEPFW_GCC_MAKEVERSION( __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__ )

#define DEEPFW_DECL_EXPORT __attribute__((visibility("default")))
#define DEEPFW_DECL_IMPORT __attribute__((visibility("default")))
#define DEEPFW_DECL_HIDDEN __attribute__((visibility("hidden")))
#else
#error Compiler not supported
#endif

#if defined(DEEPFW_CXXFEATURE_NULLPTR)
    #define DEEPFW_NULLPTR nullptr
#else
    #define DEEPFW_NULLPTR 0
#endif

#if defined(DEEPFW_CXXFEATURE_NOEXCEPT)
    #define DEEPFW_DECL_NOEXCEPT noexcept
    #define DEEPFW_DECL_NOEXCEPTEXPR(_m_Expr) noexcept(_m_Expr)
#else
    #define DEEPFW_DECL_NOEXCEPT
    #define DEEPFW_DECL_NOEXCEPTEXPR(_m_Expr)
#endif

#if defined(DEEPFW_CXXFEATURE_CONSTEXPR)
    #define DEEPFW_DECL_CONSTEXPR constexpr
#else
    #define DEEPFW_DECL_CONSTEXPR
#endif

#endif /* __DEEPFRAMEWORK_CORE_COMPILERDETECTION_HPP_INCLUDED */
