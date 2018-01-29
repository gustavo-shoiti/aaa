#ifndef __DEEPFW_CORE_PREPROCESSOR_HPP_INCLUDED
#define __DEEPFW_CORE_PREPROCESSOR_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#if defined(DEEP_COMPILER_MSVC)
#define DEEP_PREPROCESSOR_CONCATENATE_IMPL2(_m_Dummy, _m_Result) _m_Result
#define DEEP_PREPROCESSOR_CONCATENATE_IMPL(_m_Arg1, _m_Arg2)     DEEP_PREPROCESSOR_CONCATENATE_IMPL2(r, _m_Arg1 ## _m_Arg2)
#else
#define DEEP_PREPROCESSOR_CONCATENATE_IMPL(_m_Arg1, _m_Arg2) _m_Arg1 ## _m_Arg2
#endif

#define DEEP_PREPROCESSOR_CONCATENATE(_m_Arg1, _m_Arg2) DEEP_PREPROCESSOR_CONCATENATE_IMPL(_m_Arg1, _m_Arg2)

#define DEEP_PREPROCESSOR_STRINGFY_IMPL(_m_Arg1) # _m_Arg1
#define DEEP_PREPROCESSOR_STRINGFY(_m_Arg1) DEEP_PREPROCESSOR_STRINGFY_IMPL(_m_Arg1)

#define DEEP_PREPROCESSOR_ARGUMENTCOUNT_IMPL(_m_Arg0, _m_Arg1, _m_Arg2, _m_Arg3, _m_Arg4, _m_Arg5, _m_Arg6, _m_Arg7, \
                                             _m_Arg8, _m_Arg9, _m_Arg10, _m_Arg11, _m_Arg12, _m_Arg13, _m_Arg14, _m_Arg15, \
                                             _m_Arg16, _m_Arg17, _m_Arg18, _m_Arg19, _m_Arg20, _m_Arg21, _m_Arg22, _m_Arg23, \
                                             _m_Arg24, _m_Arg25, _m_Arg26, _m_Arg27, _m_Arg28, _m_Arg29, _m_Arg30, _m_Arg31, \
                                             _m_Arg32, _m_Arg33, _m_Arg34, _m_Arg35, _m_Arg36, _m_Arg37, _m_Arg38, _m_Arg39, \
                                             _m_Arg40, _m_Arg41, _m_Arg42, _m_Arg43, _m_Arg44, _m_Arg45, _m_Arg46, _m_Arg47, \
                                             _m_Arg48, _m_Arg49, _m_Arg50, _m_Arg51, _m_Arg52, _m_Arg53, _m_Arg54, _m_Arg55, \
                                             _m_Arg56, _m_Arg57, _m_Arg58, _m_Arg59, _m_Arg60, _m_Arg61, _m_Arg62, _m_Arg63, _m_Count, ...) _m_Count

#if defined(DEEP_COMPILER_MSVC)
#define DEEP_PREPROCESSOR_ARGUMENTCOUNT_EXPAND(_m_Arg) _m_Arg
#define DEEP_PREPROCESSOR_ARGUMENTCOUNT(...) DEEP_PREPROCESSOR_ARGUMENTCOUNT_EXPAND(DEEP_PREPROCESSOR_ARGUMENTCOUNT_IMPL(__VA_ARGS__, 64, 63, 62, 61, 60, 59, 58, 57, 56, \
                                                                                                                                      55, 54, 53, 52, 51, 50, 49, 48, 47, \
                                                                                                                                      46, 45, 44, 43, 42, 41, 40, 39, 38, \
                                                                                                                                      37, 36, 35, 34, 33, 32, 31, 30, 29, \
                                                                                                                                      28, 27, 26, 25, 24, 23, 22, 21, 20, \
                                                                                                                                      19, 18, 17, 16, 15, 14, 13, 12, 11, \
                                                                                                                                      10, 9, 8, 7, 6, 5, 4, 3, 2, 1,),)
#else
#define DEEP_PREPROCESSOR_ARGUMENTCOUNT(...) DEEP_PREPROCESSOR_ARGUMENTCOUNT_IMPL(__VA_ARGS__, 64, 63, 62, 61, 60, 59, 58, 57, 56, \
                                                                                               55, 54, 53, 52, 51, 50, 49, 48, 47, \
                                                                                               46, 45, 44, 43, 42, 41, 40, 39, 38, \
                                                                                               37, 36, 35, 34, 33, 32, 31, 30, 29, \
                                                                                               28, 27, 26, 25, 24, 23, 22, 21, 20, \
                                                                                               19, 18, 17, 16, 15, 14, 13, 12, 11, \
                                                                                               10, 9, 8, 7, 6, 5, 4, 3, 2, 1,)
#endif

#endif /* __DEEPFW_CORE_PREPROCESSOR_HPP_INCLUDED */
