#include "deepfw/launcher/detail/plugin_implementation_base.hpp"

#include <iostream>

namespace {

class abcdef final : public deepfw::launcher::detail::plugin_implementation_base
{
public:
    void global_initialize(deepfw::core::result_status &rs) override {
        std::cout << "asdhasdkkdja" << std::endl;
    }
};

}

DEEPFW_LAUNCHER_PLUGIN_FACTORY_FUNCION(curl_plugin_factory)
{
    static abcdef sss;
    return &sss;
}
