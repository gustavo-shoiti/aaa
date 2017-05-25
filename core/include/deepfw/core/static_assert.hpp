#ifndef __DEEPFW_CORE_STATIC_ASSERT_HPP_INCLUDED
#define __DEEPFW_CORE_STATIC_ASSERT_HPP_INCLUDED

#if __cplusplus >= 201103L
#define DEEPFW_STATIC_ASSERT_FUNC( _m_Cond, _m_Message ) static_assert(_m_Cond, _m_Message)
#else
namespace deepfw {
namespace core {
namespace detail {

template <bool> struct static_assert_helper {};

template <> struct static_assert_helper<true> {
    struct type {};
};

} /* detail */
} /* core */
} /* deepfw */

#define DEEPFW_STATIC_ASSERT_FUNC( _m_Cond, _m_Message ) \
    do { \
        typename deepfw::core::detail::static_assert_helper<_m_Cond>::type __deepfw_static_asserion_failed; \
        (void) __deepfw_static_asserion_failed; \
    } while(false)

#endif

#endif /* __DEEPFW_CORE_STATIC_ASSERT_HPP_INCLUDED */
