#ifndef __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED

/*
* Neste arquivo deve ficar todo o código de detecção dos compiladores e
* de suas funcionalidades. Abaixo está a lista de macros que podem ser definidas:
*
* + DEEP_COMPILER_<comp>: Identifica qual compilador está sendo utilizado.
*                         Valores possíveis para <comp>:
*
*                             GCC - GNU C Compiler
*                             CLANG - LLVM C Compiler
*                             MSVC - Microsoft Visual C Compiler
*
* + DEEP_COMPILER_MAKEVERSION: Constroi um número inteiro que pode ser utilizado na
*                              comparação da versão do compilador.
*
* + DEEP_COMPILER_VERSION: Número inteiro com a versão atual do compilador
*
* + DEEP_VISIBILITY_CPPSTD_EXPORTED
* + DEEP_VISIBILITY_CPPSTD_IMPORTED
* + DEEP_VISIBILITY_CPPSTD_EXPORTED_EXCEPTION
* + DEEP_VISIBILITY_CPPSTD_IMPORTED_EXCEPTION
*
* + DEEP_VISIBILITY_CPPSTD_EXPORTED_TEMPLATE (ver _LIBCPP_EXTERN_TEMPLATE_TYPE_VIS e _LIBCPP_TYPE_VIS_ONLY (que foi renomeada para _LIBCPP_TEMPLATE_TYPE_VIS))
* + DEEP_VISIBILITY_CPPSTD_IMPORTED_TEMPLATE (ver _LIBCPP_EXTERN_TEMPLATE_TYPE_VIS e _LIBCPP_TYPE_VIS_ONLY (que foi renomeada para _LIBCPP_TEMPLATE_TYPE_VIS))
*/

#define DEEP_COMPILER_MAKEVERSION(_m_Major, _m_Minor, _m_Patch) (((_m_Major) * 10000000) + ((_m_Minor * 100000)) + (_m_Patch))

/* CLANG (deve ficar antes do GCC e MSVC) */
#if defined(__clang__)

#define DEEP_COMPILER_CLANG
#define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(__clang_major__, __clang_minor__, __clang_patchlevel__)

/* GCC */
#elif defined(__GNUC__)

#define DEEP_COMPILER_GCC
#define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(__GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__)

/* MSVC */
#elif defined(_MSC_VER)

#define DEEP_COMPILER_MSVC

#if defined(_MSC_FULL_VER) /* As versões mais antigas do Visual Studio não definiam a macro _MSC_FULL_VER */
#if _MSC_FULL_VER >= 100000000 /* MM.mm.PPPPP (nas primeiras versões em que a macro _MSC_FULL_VER estava definida ela possuia 1 dígito a menos) */
#define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(_MSC_FULL_VER / 10000000, (_MSC_FULL_VER / 100000) % 100, _MSC_FULL_VER % 100000)
#else /* MM.mm.PPPP */
#define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(_MSC_FULL_VER / 1000000, (_MSC_FULL_VER / 10000) % 100, _MSC_FULL_VER % 10000)
#endif
#else
#define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(_MSC_VER / 100, _MSC_VER % 100, 0)
#endif

//
// precisa definir uma macro para saber a lib std c++ utilizada (msvcrt, libc++ ou libstdc++)
// tem que ter uma macro de visibilidade para quando utilizar as classes da std (templates ou herança)
//
// _LIBCPP_NO_VCRUNTIME (libc++)
//

/* Não identificado/suportado */
#else
#error Compiler not supported
#endif

#if !defined(DEEP_COMPILER_VERSION)
#error A macro de versão do compilador não foi definida
#endif

#endif /* __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED */
