#ifndef __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED

/*
* Neste arquivo deve ficar todo o código de detecção dos compiladores e
* de suas funcionalidades. Abaixo está a lista de macros que podem ser definidas:
*
* + DEEPFW_COMPILER_<comp>: Identifica qual compilador está sendo utilizado.
*                           Valores possíveis para <comp>:
*
*                               GCC - GNU C Compiler
*                               CLANG - LLVM C Compiler
*
* + DEEP_COMPILER_MAKEVERSION: Constroi um número inteiro que pode ser utilizado na
*                              comparação da versão do compilador.
*
* + DEEP_COMPILER_VERSION: Número inteiro com a versão atual do compilador
*
* + DEEPFW_COMPIMPL_<feature>: Macro que expande para a implementação de alguma
*                              funcionalidade do compilador. Esta macro não deve expandir
*                              para um padrão da linguagem (como o alignas do C++11, por exemplo)
*                              mas somente para extensões do compilador.
*                              Valores possíveis para <feature>:
*
*                                  EXPORTSYMBOL - Exporta uma função/variável/tipo (usado em DLL/DSO)
*                                  IMPORTSYMBOL - Importa uma função/variável/tipo (usado em DLL/DSO)
*                                  HIDESYMBOL - Marca uma função/variável/tipo como parte da API interna de uma DLL/DSO
*/

#define DEEP_COMPILER_MAKEVERSION(_m_Major, _m_Minor, _m_Patch) (((_m_Major) * 10000000) + ((_m_Minor * 100000)) + (_m_Patch))

/* CLANG (deve ficar antes do GCC e MSVC) */
#if defined(__clang__)

#define DEEPFW_COMPILER_CLANG
#define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(__clang_major__, __clang_minor__, __clang_patchlevel__)

#define DEEPFW_COMPIMPL_EXPORTSYMBOL __attribute__((visibility("default")))
#define DEEPFW_COMPIMPL_IMPORTSYMBOL __attribute__((visibility("default")))
#define DEEPFW_COMPIMPL_HIDESYMBOL __attribute__((visibility("hidden")))

/* GCC */
#elif defined(__GNUC__)

#define DEEPFW_COMPILER_GCC
#define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(__GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__)

#define DEEPFW_COMPIMPL_EXPORTSYMBOL __attribute__((visibility("default")))
#define DEEPFW_COMPIMPL_IMPORTSYMBOL __attribute__((visibility("default")))
#define DEEPFW_COMPIMPL_HIDESYMBOL __attribute__((visibility("hidden")))

/* Não identificado/suportado */
#else
#error Compiler not supported
#endif

#if !defined(DEEP_COMPILER_VERSION)
#error A macro de versão do compilador não foi definida
#endif

#endif /* __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED */
