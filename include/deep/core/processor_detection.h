#ifndef DEEP_CORE_PROCESSORDETECTION_H_INCLUDED
#define DEEP_CORE_PROCESSORDETECTION_H_INCLUDED

#include "deep/core/compiler_detection.h"

/*
* Macros definidas por este arquivo:
*
*   - DEEP_PROCESSOR_<arch>:
*     * Identifica a arquitetura do processador para o qual o projeto está sendo compilado.
*       Os valores de <arch> podem ser:
*         + AMD64 - Processadores de 64-bits da arquitetura x86
*         + IA32 - Processadores de 32-bits da arquitetura x86. Esta macro vai estar
*                  definida com um dos seguintes valores indicando o suporte microarquitetura:
*
*                  +-------+------------------+
*                  | Valor | Microarquitetura |
*                  +-------+------------------+
*                  |  300  |       i386       |
*                  +-------+------------------+
*                  |  400  |       i486       |
*                  +-------+------------------+
*                  |  500  |       i586       |
*                  +-------+------------------+
*                  |  600  |       i686       |
*                  +-------+------------------+
*/

#if defined(DEEP_COMPILER_MSVC)
    #if defined(_M_IX86)
        #if _M_IX86 == 300
            #define DEEP_PROCESSOR_IA32 300
        #elif _M_IX86 == 400
            #define DEEP_PROCESSOR_IA32 400
        #elif _M_IX86 == 500
            #define DEEP_PROCESSOR_IA32 500
        #elif _M_IX86 == 600
            #define DEEP_PROCESSOR_IA32 600
        #else
            #error "Invalid value for macro _M_IX86"
        #endif
    #elif defined(_M_X64)
        #define DEEP_PROCESSOR_AMD64
    #else
        #error Unable to detect the target processor
    #endif
#elif defined(DEEP_COMPILER_GCC) || defined(DEEP_COMPILER_CLANG)
    #if defined(i386) || defined(__i386) || defined(__i386__)
        #if defined(__i686) || defined(__i686__)
            #define DEEP_PROCESSOR_IA32 600
        #elif defined(__i586) || defined(__i586__)
            #define DEEP_PROCESSOR_IA32 500
        #elif defined(__i486) || defined(__i486__)
            #define DEEP_PROCESSOR_IA32 400
        #else
            #define DEEP_PROCESSOR_IA32 300
        #endif
    #elif defined(__x86_64) || defined(__x86_64__) || defined(__amd64) || defined(__amd64__)
        #define DEEP_PROCESSOR_AMD64
    #elif defined(__ARM_ARCH_6__)
        #define DEEP_PROCESSOR_ARM6
    #else
        #error Unable to detect the target processor
    #endif
#else
    #error The architecture detection is not implemented for this compiler
#endif

#endif /* DEEP_CORE_PROCESSORDETECTION_H_INCLUDED */
