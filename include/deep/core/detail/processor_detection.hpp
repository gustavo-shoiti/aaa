#ifndef DEEP_CORE_DETAIL_PROCESSORDETECTION_HPP_INCLUDED
#define DEEP_CORE_DETAIL_PROCESSORDETECTION_HPP_INCLUDED

#include "deep/core/detail/compilerdetection.hpp"

#if defined(DEEP_COMPILER_MSVC)
    #if defined(_M_IX86)
        #define DEEP_PROCESSOR_X86

        #if _M_IX86 == 300
            #define DEEP_PROCESSOR_I386
        #elif _M_IX86 == 400
            #define DEEP_PROCESSOR_I486
        #elif _M_IX86 == 500
            #define DEEP_PROCESSOR_I586
        #elif _M_IX86 == 600
            #define DEEP_PROCESSOR_I686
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
        #define DEEP_PROCESSOR_X86

        #if defined(__i686) || defined(__i686__)
            #define DEEP_PROCESSOR_I686
        #elif defined(__i586) || defined(__i586__)
            #define DEEP_PROCESSOR_I586
        #elif defined(__i486) || defined(__i486__)
            #define DEEP_PROCESSOR_I486
        #else
            #define DEEP_PROCESSOR_I386
        #endif
    #elif defined(__x86_64) || defined(__x86_64__) || defined(__amd64) || defined(__amd64__)
        #define DEEP_PROCESSOR_AMD64
    #else
        #error Unable to detect the target processor
    #endif
#else
    #error The architecture detection is not implemented for this compiler
#endif

#endif /* DEEP_CORE_DETAIL_PROCESSORDETECTION_HPP_INCLUDED */
