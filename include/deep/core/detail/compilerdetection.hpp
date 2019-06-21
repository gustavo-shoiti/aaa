#ifndef DEEP_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED
#define DEEP_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED

/*
* Macros definidas por este arquivo:
*
*     - DEEP_COMPILER_MAKEVERSION(major, minor, patch):
*       * Gera um numero inteiro identificando a versão utilizada nos parâmetros. O número gerado
*         pode ser utilizado em comparações (como >= e <).
*
*     - DEEP_COMPILER_VERSION:
*       * Retorna um número inteiro que identifica a versão do compilador atual.
*
*     - DEEP_COMPILER_<comp>:
*       * Identifica qual compilador será utilizaodo. <comp> pode possuir os seguintes valores:
*           + GCC - GNU C Compiler
*           + CLANG - LLVM C Compiler
*           + MSVC - Microsoft Visual C Compiler
*
*     - DEEP_ALWAYS_INLINE:
*       * Aplica um atributo a função para tentar forçar com que ela seja "inlinezada" pelo compilador.
*/
#define DEEP_COMPILER_MAKEVERSION(_m_Major, _m_Minor, _m_Patch) (((_m_Major) * 10000000) + (((_m_Minor) * 100000)) + (_m_Patch))

#if defined(__clang__) && 0
    #define DEEP_COMPILER_CLANG
    #define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(__clang_major__, __clang_minor__, __clang_patchlevel__)
#elif defined(__GNUC__)
    #define DEEP_COMPILER_GCC

    /* A macro __GNUC_PATCHLEVEL__ passou a existir no GCC 3.0 */
    #if defined(__GNUC_PATCHLEVEL__)
        #define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(__GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__)
    #else
        #define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(__GNUC__, __GNUC_MINOR__, 0)
    #endif
#elif defined(_MSC_VER)
    #define DEEP_COMPILER_MSVC

    #if defined(_MSC_FULL_VER) /* As versões antigas do MSVC não definiam a macro _MSC_FULL_VER */
        #if _MSC_FULL_VER >= 100000000 /* MMmmPPPPP (a macro _MSC_FULL_VER possui um digito a menos em versões anteriores ao Virsual Studio 2005) */
            #define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(_MSC_FULL_VER / 10000000, (_MSC_FULL_VER / 100000) % 100, _MSC_FULL_VER % 100000)
        #else /* MMmmPPPP */
            #define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(_MSC_FULL_VER / 1000000, (_MSC_FULL_VER / 10000) % 100, _MSC_FULL_VER % 10000)
        #endif
    #else
        #define DEEP_COMPILER_VERSION DEEP_COMPILER_MAKEVERSION(_MSC_VER / 100, _MSC_VER % 100, 0)
    #endif
#else
    #define The compiler could not be identified
#endif

/*** DEEP_ALWAYS_INLINE ***/
#if defined(DEEP_COMPILER_GCC) || defined(DEEP_COMPILER_CLANG)
    #define DEEP_ALWAYS_INLINE __attribute__((always_inline))
#elif defined(DEEP_COMPILER_MSVC)
    #define DEEP_ALWAYS_INLINE __forceinline
#else
    #error The macro DEEP_ALWAYS_INLINE is not yet implemented for this compiler
#endif

#endif /* DEEP_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED */
