#ifndef __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED

#include "deepfw/core/detail/compilerdetection.hpp"

namespace deepfw {
namespace core {
namespace detail {

struct nullptr_t
{
    struct __safe_bool { int member_; };

    inline nullptr_t() /* [C++11]: noexcept, constexpr */ : ptr_(0) {}
    inline nullptr_t(int __safe_bool::*) /* [C++11]: noexcept, constexpr */ : ptr_(0) {}

    inline operator int __safe_bool::*() const /* [C++11]: noexcept, constexpr */  {
        return 0;
    }

    template <typename T>
    inline operator T*() const /* [C++11]: noexcept, constexpr */  {
        return 0;
    }

    template <typename R, typename T>
    inline operator R T::*() const /* [C++11]: noexcept, constexpr */ {
        return 0;
    }

    friend inline bool operator==(nullptr_t, nullptr_t) /* [C++11]: noexcept, constexpr */  {
        return true;
    }

    friend inline bool operator!=(nullptr_t, nullptr_t) /* [C++11]: noexcept, constexpr */  {
        return false;
    }

    void *ptr_;
};

inline deepfw::core::detail::nullptr_t get_nullptr() /* [C++11]: noexcept, constexpr */
{
    return deepfw::core::detail::nullptr_t();
}

} /* detail */
} /* core */
} /* deepfw */

/* DEEPFW_ALIGNAS */
#if __cplusplus >= 201103L
#define DEEPFW_ALIGNAS(_m_Alignment) alignas(_m_Alignment)
#elif defined(DEEPFW_COMPIMPL_ALIGNAS)
#define DEEPFW_ALIGNAS(_m_Alignment) DEEPFW_COMPIMPL_ALIGNAS(_m_Alignment)
#else
#error Este compilador não suporta especificação de alinhamento
#endif

/* visibility */
#if defined(DEEPFW_COMPIMPL_EXPORTSYMBOL) && \
    defined(DEEPFW_COMPIMPL_IMPORTSYMBOL) && \
    defined(DEEPFW_COMPIMPL_HIDESYMBOL)

#define DEEPFW_DECL_EXPORT DEEPFW_COMPIMPL_EXPORTSYMBOL
#define DEEPFW_DECL_IMPORT DEEPFW_COMPIMPL_IMPORTSYMBOL
#define DEEPFW_DECL_HIDDEN DEEPFW_COMPIMPL_HIDESYMBOL
#else
#error Este compilador não suporta todos os atributos de visibilidade de símbolos
#endif

#define DEEPFW_NOEXCEPT throw()
#define DEEPFW_NULLPTR deepfw::core::detail::get_nullptr()
#define DEEPFW_NULLPTR_T deepfw::core::detail::nullptr_t

#if defined(DEEPFW_STATIC_LIBRARY)
    #define DEEPFW_CORELIBRARY_PUBLIC
    #define DEEPFW_CORELIBRARY_PRIVATE
#else
    #if defined(DEEPFW_BUILDING_CORE)
        #define DEEPFW_CORELIBRARY_PUBLIC  DEEPFW_DECL_EXPORT
        #define DEEPFW_CORELIBRARY_PRIVATE DEEPFW_DECL_HIDDEN
    #else
        #define DEEPFW_CORELIBRARY_PUBLIC  DEEPFW_DECL_IMPORT
        #define DEEPFW_CORELIBRARY_PRIVATE DEEPFW_DECL_HIDDEN
    #endif
#endif

#endif /* __DEEPFW_CORE_DETAIL_CONFIG_HPP_INCLUDED */
