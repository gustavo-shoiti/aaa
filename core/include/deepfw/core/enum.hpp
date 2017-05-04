#ifndef __DEEPFW_CORE_ENUM_HPP_INCLUDED
#define __DEEPFW_CORE_ENUM_HPP_INCLUDED

#if __cplusplus >= 201103L
#define DEEPFW_SCOPEDENUM_BEGIN(_m_Name) enum class _m_Name {
#define DEEPFW_SCOPEDENUM_END(_m_Name) };
#define DEEPFW_SCOPEDENUM_GET(_m_Expr) _m_Expr
#else
#define DEEPFW_SCOPEDENUM_BEGIN(_m_Name) \
    class _m_Name \
    { \
        template <typename> struct __enable_cast_operator {}; \
    \
    public: \
        enum __e {

#define DEEPFW_SCOPEDENUM_END(_m_Name) \
        }; \
    \
        inline _m_Name() {} \
        inline _m_Name(__e __e_arg) : __e_val(__e_arg) {} \
        inline _m_Name(const _m_Name &__o_arg) : __e_val(__o_arg.__e_val) {} \
        inline ~_m_Name() {} \
    \
        inline _m_Name &operator=(const _m_Name &__o_arg) { \
            this->__e_val = __o_arg.__e_val; \
            return *this; \
        } \
    \
        inline _m_Name &operator=(__e __e_arg) { \
            this->__e_val = __e_arg; \
            return *this; \
        } \
    \
        template <typename __T_ARG> inline operator __T_ARG() const { \
            typename __enable_cast_operator<__T_ARG>::type __v_tmp; \
            (void) __v_tmp; \
            return this->__e_val; \
        } \
    \
        inline __e __get_value() const { \
            return this->__e_val; \
        } \
    \
    private: \
        friend inline bool operator==(const _m_Name &__lhs_arg, const _m_Name &__rhs_arg) { \
            return __lhs_arg.__e_val == __rhs_arg.__e_val; \
        } \
    \
        friend inline bool operator==(const _m_Name &__lhs_arg, __e __rhs_arg) { \
            return __lhs_arg.__e_val == __rhs_arg; \
        } \
    \
        friend inline bool operator==(__e __lhs_arg, const _m_Name &__rhs_arg) { \
            return __lhs_arg == __rhs_arg.__e_val; \
        } \
    \
        friend inline bool operator!=(const _m_Name &__lhs_arg, const _m_Name &__rhs_arg) { \
            return !(__lhs_arg == __rhs_arg); \
        } \
    \
        friend inline bool operator!=(const _m_Name &__lhs_arg, __e __rhs_arg) { \
            return !(__lhs_arg == __rhs_arg); \
        } \
    \
        friend inline bool operator!=(__e __lhs_arg, const _m_Name &__rhs_arg) { \
            return !(__lhs_arg == __rhs_arg); \
        } \
    \
        friend inline bool operator<(const _m_Name &__lhs_arg, const _m_Name &__rhs_arg) { \
            return __lhs_arg.__e_val < __rhs_arg.__e_val; \
        } \
    \
        friend inline bool operator<(const _m_Name &__lhs_arg, __e __rhs_arg) { \
            return __lhs_arg.__e_val < __rhs_arg; \
        } \
    \
        friend inline bool operator<(__e __lhs_arg, const _m_Name &__rhs_arg) { \
            return __lhs_arg < __rhs_arg.__e_val; \
        } \
    \
        friend inline bool operator>=(const _m_Name &__lhs_arg, const _m_Name &__rhs_arg) { \
            return !(__lhs_arg < __rhs_arg); \
        } \
    \
        friend inline bool operator>=(const _m_Name &__lhs_arg, __e __rhs_arg) { \
            return !(__lhs_arg < __rhs_arg); \
        } \
    \
        friend inline bool operator>=(__e __lhs_arg, const _m_Name &__rhs_arg) { \
            return !(__lhs_arg < __rhs_arg); \
        } \
    \
        friend inline bool operator>(const _m_Name &__lhs_arg, const _m_Name &__rhs_arg) { \
            return __rhs_arg < __lhs_arg; \
        } \
    \
        friend inline bool operator>(const _m_Name &__lhs_arg, __e __rhs_arg) { \
            return __rhs_arg < __lhs_arg; \
        } \
    \
        friend inline bool operator>(__e __lhs_arg, const _m_Name &__rhs_arg) { \
            return __rhs_arg < __lhs_arg; \
        } \
    \
        friend inline bool operator<=(const _m_Name &__lhs_arg, const _m_Name &__rhs_arg) { \
            return !(__lhs_arg > __rhs_arg); \
        } \
    \
        friend inline bool operator<=(const _m_Name &__lhs_arg, __e __rhs_arg) { \
            return !(__lhs_arg > __rhs_arg); \
        } \
    \
        friend inline bool operator<=(__e __lhs_arg, const _m_Name &__rhs_arg) { \
            return !(__lhs_arg > __rhs_arg); \
        } \
    \
        __e __e_val; \
    }; \
    \
    template <> struct _m_Name::__enable_cast_operator<_m_Name::__e> { typedef _m_Name::__e type; };

#define DEEPFW_SCOPEDENUM_GET(_m_Expr) (_m_Expr).__get_value()
#endif

#endif /* __DEEPFW_CORE_ENUM_HPP_INCLUDED */
