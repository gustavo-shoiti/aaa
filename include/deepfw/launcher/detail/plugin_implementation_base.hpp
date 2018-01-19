#ifndef __DEEPFW_LAUNCHER_DETAIL_PLUGIN_IMPLEMENTATION_BASE_HPP_INCLUDED
#define __DEEPFW_LAUNCHER_DETAIL_PLUGIN_IMPLEMENTATION_BASE_HPP_INCLUDED

#include "deepfw/launcher/detail/config.hpp"

#include "deepfw/core/result_status.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace launcher {
namespace detail {

class DEEPFW_LAUNCHERLIBRARY_PUBLIC plugin_implementation_base
{
public:
    virtual ~plugin_implementation_base();

    virtual void global_initialize(deepfw::core::result_status &rs) = 0;
};

} /* detail */
} /* launcher */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#define DEEPFW_LAUNCHER_PLUGIN_FACTORY_FUNCION( _m_Name ) \
    static deepfw::launcher::detail::plugin_implementation_base * _m_Name(); \
    \
    extern "C" DEEPFW_DECL_EXPORT void *deep_launcher_plugin_factory_v1() \
    { \
        return _m_Name(); \
    } \
    \
    static deepfw::launcher::detail::plugin_implementation_base * _m_Name()

#endif /* __DEEPFW_LAUNCHER_DETAIL_PLUGIN_IMPLEMENTATION_BASE_HPP_INCLUDED */
