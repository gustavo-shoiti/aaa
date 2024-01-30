#ifndef DEEP_LAUNCHER_LIBXML2_VISIBILITY_H_INCLUDED
#define DEEP_LAUNCHER_LIBXML2_VISIBILITY_H_INCLUDED

#if defined(__clang__)
    #if __clang_major__ >= 3
        #define SGBSYS_HAS_ATTR_TYPEVISIBILITY

        #if __clang_major__ > 3 || __clang_minor__ >= 8
            #define SGBSYS_HAS_ATTR_INTERNALLINKAGE
        #endif
    #endif
#endif

#if defined(DEEPBASE_LAUNCHERLIBXML2_DYNAMIC_LIBRARY)
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(WIN64) || defined(_WIN64) || defined(__WIN64__) || defined(__NT__)
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_HIDDEN
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_ENUM
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASSTEMPLATE

        #if defined(DEEPBASE_LAUNCHERLIBXML2_BEING_BUILD)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTION             __declspec(dllexport)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASS                __declspec(dllexport)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_VARIABLE             __declspec(dllexport)
        #else
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTION             __declspec(dllimport)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASS                __declspec(dllimport)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_VARIABLE             __declspec(dllimport)
        #endif

        #if defined(__clang__) || defined(__GNUC__)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTIONTEMPLATE     __attribute__((always_inline))
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHODTEMPLATE       __attribute__((always_inline))
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHOD_TEMPLATECLASS __attribute__((always_inline))
        #elif defined(_MSC_VER)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTIONTEMPLATE     __forceinline
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHODTEMPLATE       __forceinline
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHOD_TEMPLATECLASS __forceinline
        #endif
    #else
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_HIDDEN               __attribute__((__visibility__("hidden")))
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTION             __attribute__((__visibility__("default")))
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASS                __attribute__((__visibility__("default")))
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_VARIABLE             __attribute__((__visibility__("default")))
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTIONTEMPLATE     __attribute__((__visibility__("hidden"), always_inline))
        #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHOD_TEMPLATECLASS __attribute__((__visibility__("hidden"), always_inline))

        #if defined(SGBSYS_HAS_ATTR_INTERNALLINKAGE)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHODTEMPLATE   __attribute__((__visibility__("hidden"), __internal_linkage__))
        #else
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHODTEMPLATE   __attribute__((__visibility__("hidden"), always_inline))
        #endif

        #if defined(SGBSYS_HAS_ATTR_TYPEVISIBILITY)
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_ENUM             __attribute__((__type_visibility__("default")))
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASSTEMPLATE    __attribute__((__type_visibility__("default")))
        #else
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_ENUM
            #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASSTEMPLATE    __attribute__((__visibility__("hidden")))
        #endif
    #endif
#else
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_HIDDEN
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTION
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASS
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_VARIABLE
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_ENUM
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASSTEMPLATE
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_FUNCTIONTEMPLATE
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHODTEMPLATE
    #define DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_METHOD_TEMPLATECLASS
#endif

#undef SGBSYS_HAS_ATTR_TYPEVISIBILITY
#undef SGBSYS_HAS_ATTR_INTERNALLINKAGE

#endif /* DEEP_LAUNCHER_LIBXML2_VISIBILITY_H_INCLUDED */
