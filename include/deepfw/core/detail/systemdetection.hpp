#ifndef __DEEPFW_CORE_DETAIL_SYSTEMDETECTION_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_SYSTEMDETECTION_HPP_INCLUDED

/*
* Este arquivo contém o código que realiza a detecção do sistema operacional.
* Abaixo está a lista de macros que podem ser definidas:
*
* + DEEP_OS_<system>: Identifica qual o sistema operacional para o qual o
*                     projeto está sendo compilado.
*                     Valores possíveis para <system>:
*
*                         LINUX - Sistemas que são baseados em Linux. (Ver [1])
*                         ANDROID - Android...
*                         WINDOWS - Microsoft Windows
*
* [1] A macro DEEP_OS_LINUX pode estar definida ao mesmo tempo que outra macro de sistema
*     operacional.
*/

/* Deixar a verificação do Linux separado do restante */
#if defined(__linux__) || defined(__linux)
#define DEEP_OS_LINUX
#endif

#if defined(__ANDROID__) || defined(ANDROID)
#define DEEP_OS_ANDROID
#elif defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(WIN64) || defined(_WIN64) || defined(__WIN64__) || defined(__NT__)
#define DEEP_OS_WINDOWS
#else
#if !defined(DEEP_OS_LINUX)
#error Sistema operacional não suportado
#endif
#endif

#endif /* __DEEPFW_CORE_DETAIL_SYSTEMDETECTION_HPP_INCLUDED */
