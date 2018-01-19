#ifndef __DEEPFW_LAUNCHER_DETAIL_PLUGIN_HPP_INCLUDED
#define __DEEPFW_LAUNCHER_DETAIL_PLUGIN_HPP_INCLUDED

#include "deepfw/launcher/detail/config.hpp"
#include "deepfw/launcher/detail/library.hpp"
#include "deepfw/launcher/detail/plugin_implementation_base.hpp"

#include "deepfw/core/result_status.hpp"

#include <memory>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace launcher {
namespace detail {

class DEEPFW_LAUNCHERLIBRARY_PRIVATE plugin
{
public:
    explicit plugin(deepfw::launcher::detail::library &&lib, deepfw::launcher::detail::plugin_implementation_base *impl) noexcept;
    plugin(plugin &&) = delete;
    plugin(const plugin &) = delete;
    ~plugin();

    void global_initialize(deepfw::core::result_status &rs);
    /* finalize_3rdparty_global */
    /* initialize_3rdparty_thread */
    /* finalize_3rdparty_thread */

    plugin &operator=(plugin &&) = delete;
    plugin &operator=(const plugin &) = delete;

private:
    deepfw::launcher::detail::library library_;
    deepfw::launcher::detail::plugin_implementation_base *implementation_;
};

DEEPFW_LAUNCHERLIBRARY_PRIVATE std::shared_ptr<deepfw::launcher::detail::plugin> create_plugin(const std::string &file_name, deepfw::core::result_status &rs);

} /* detail */
} /* launcher */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_LAUNCHER_DETAIL_PLUGIN_HPP_INCLUDED */
