#include "deepfw/launcher/detail/plugin_manager.hpp"
#include "deepfw/launcher/detail/plugin.hpp"

deepfw::launcher::detail::plugin_manager::~plugin_manager()
{
}

std::shared_ptr<deepfw::launcher::detail::plugin> deepfw::launcher::detail::plugin_manager::get_plugin(const std::string &name, deepfw::core::result_status &rs)
{
    {
        auto it = this->loaded_plugins_.find(name);

        if(it != this->loaded_plugins_.end())
            return it->second;
    }

    std::shared_ptr<deepfw::launcher::detail::plugin> p = deepfw::launcher::detail::create_plugin("/opt/deep_framework/plugins/launcher/lib" + name + ".so", rs);

    if(rs.has_failed())
        return nullptr;

    this->loaded_plugins_[name] = p;

    return p;
}

deepfw::launcher::detail::plugin_manager &deepfw::launcher::detail::plugin_manager::instance()
{
    static deepfw::launcher::detail::plugin_manager s_pm;
    return s_pm;
}

deepfw::launcher::detail::plugin_manager::plugin_manager()
{
}
