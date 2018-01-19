#ifndef __DEEPFW_LAUNCHER_DETAIL_PLUGIN_MANAGER_HPP_INCLUDED
#define __DEEPFW_LAUNCHER_DETAIL_PLUGIN_MANAGER_HPP_INCLUDED

#include "deepfw/launcher/detail/config.hpp"

#include "deepfw/core/result_status.hpp"

#include <unordered_map>
#include <memory>
#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace launcher {
namespace detail {

class plugin;

class DEEPFW_LAUNCHERLIBRARY_PRIVATE plugin_manager
{
public:
    ~plugin_manager();

    std::shared_ptr<deepfw::launcher::detail::plugin> get_plugin(const std::string &name, deepfw::core::result_status &rs);

    static plugin_manager &instance();

private:
    plugin_manager();

    std::unordered_map<std::string, std::shared_ptr<deepfw::launcher::detail::plugin>> loaded_plugins_;
};

} /* detail */
} /* launcher */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_LAUNCHER_DETAIL_PLUGIN_MANAGER_HPP_INCLUDED */
