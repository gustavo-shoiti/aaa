#include "deepfw/launcher/initialization.hpp"
#include "deepfw/launcher/dependency_registry.hpp"
#include "deepfw/launcher/detail/plugin_manager.hpp"
#include "deepfw/launcher/detail/plugin.hpp"

#include <set>
#include <string>

void deepfw::launcher::global_initialize(deepfw::core::result_status &rs)
{
    std::set<std::string> dependency_names;

    deepfw::launcher::detail::iterate_registered_dependencies([&](const deepfw::launcher::abstract_library_dependency &dep) {
        switch(dep.get_3rdparty_library()) {
        case deepfw::launcher::third_party_library::curl:
            dependency_names.emplace("curl");
            break;

        case deepfw::launcher::third_party_library::libxml2:
            dependency_names.emplace("libxml2");
            break;

        case deepfw::launcher::third_party_library::openssl:
            dependency_names.emplace("openssl");
            break;
        }
    });

    for(auto name : dependency_names) {
        auto p = deepfw::launcher::detail::plugin_manager::instance().get_plugin(name, rs);

        if(rs.has_failed())
            return;

        p->global_initialize(rs);

        if(rs.has_failed()) {
            /* FIXME: finalizar o que já foi inicializado */
            return;
        }
    }
}
