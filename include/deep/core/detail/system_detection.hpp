#ifndef DEEP_CORE_DETAIL_SYSTEMDETECTION_HPP_INCLUDED
#define DEEP_CORE_DETAIL_SYSTEMDETECTION_HPP_INCLUDED

/*
* Macros definidas por este arquivo:
*
*   - DEEP_OS_<system>
*     * O sistema operacional para o qual a compilação está sendo realizada.
*       Os valores de <system> podem ser:
*         + ANDROID - Android
*         + LINUX - Qualquer sistema baseado em Linux (pode ser utilizado juntamente com outras macros DEEP_OS_*)
*         + WINDOWS - Microsoft Windows
*/

#if defined(__linux__) || defined(__linux)
    #define DEEP_OS_LINUX
#endif

#if defined(__ANDROID__) || defined(ANDROID)
    #define DEEP_OS_ANDROID
#elif defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(WIN64) || defined(_WIN64) || defined(__WIN64__) || defined(__NT__)
    #define DEEP_OS_WINDOWS
#else
    #if !defined(DEEP_OS_LINUX)
        #error Não foi possível detectar o sistema operacional
    #endif
#endif

#endif /* DEEP_CORE_DETAIL_SYSTEMDETECTION_HPP_INCLUDED */
