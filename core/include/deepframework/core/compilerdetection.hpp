#ifndef __DEEPFRAMEWORK_CORE_COMPILERDETECTION_HPP_INCLUDED
#define __DEEPFRAMEWORK_CORE_COMPILERDETECTION_HPP_INCLUDED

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

/*
* +---------------------------------------------+
* |            C++ feature macros               |
* +---------------------------------------------+
* | DEEPFW_CXXFEATURE_RVALUEREF                 |
* +---------------------------------------------+
* | DEEPFW_CXXFEATURE_DEFAULTEDDELETEDFUNCTIONS |
* +---------------------------------------------+
* | DEEPFW_CXXFEATURE_NULLPTR                   |
* +---------------------------------------------+
*/

#if !defined(DEEPFW_CXXFEATURE_RVALUEREF)
    #if ( defined(__cpp_rvalue_references) && __cpp_rvalue_references >= 200610 ) || __cplusplus >= 201103L
        #define DEEPFW_CXXFEATURE_RVALUEREF
    #else
        #if defined(DEEPFW_COMPILER_GCC)
            #if defined(__GXX_EXPERIMENTAL_CXX0X__) && DEEPFW_GCC_VERSION >= DEEPFW_GCC_MAKEVERSION(4, 3, 0)
                #define DEEPFW_CXXFEATURE_RVALUEREF
            #endif
        #endif
    #endif
#endif

#if !defined(DEEPFW_CXXFEATURE_DEFAULTEDDELETEDFUNCTIONS)
    #if __cplusplus >= 201103L
        #define DEEPFW_CXXFEATURE_DEFAULTEDDELETEDFUNCTIONS
    #else
        #if defined(DEEPFW_COMPILER_GCC)
            #if defined(__GXX_EXPERIMENTAL_CXX0X__) && DEEPFW_GCC_VERSION >= DEEPFW_GCC_MAKEVERSION(4, 4, 0)
                #define DEEPFW_CXXFEATURE_DEFAULTEDDELETEDFUNCTIONS
            #endif
        #endif
    #endif
#endif

#if defined(DEEPFW_CXXFEATURE_DEFAULTEDDELETEDFUNCTIONS)
    #define DEEPFW_DECL_EQDELETE  = delete
    #define DEEPFW_DECL_EQDEFAULT = default
#else
    #define DEEPFW_DECL_EQDELETE
    #define DEEPFW_DECL_EQDEFAULT
#endif

#if !defined(DEEPFW_CXXFEATURE_NULLPTR)
    #if __cplusplus >= 201103L
        #define DEEPFW_CXXFEATURE_NULLPTR
    #else
        #if defined(DEEPFW_COMPILER_GCC)
            #if defined(__GXX_EXPERIMENTAL_CXX0X__) && DEEPFW_GCC_VERSION >= DEEPFW_GCC_MAKEVERSION(4, 6, 0)
                #define DEEPFW_CXXFEATURE_NULLPTR
            #endif
        #endif
    #endif
#endif

#if defined(DEEPFW_CXXFEATURE_NULLPTR)
    #define DEEPFW_NULLPTR nullptr
#else
    #define DEEPFW_NULLPTR 0
#endif

#endif /* __DEEPFRAMEWORK_CORE_COMPILERDETECTION_HPP_INCLUDED */
