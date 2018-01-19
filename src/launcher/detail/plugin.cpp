#include "deepfw/launcher/detail/plugin.hpp"

deepfw::launcher::detail::plugin::plugin(deepfw::launcher::detail::library &&lib, deepfw::launcher::detail::plugin_implementation_base *impl) noexcept
    : library_{std::move(lib)},
      implementation_{impl}
{
}

deepfw::launcher::detail::plugin::~plugin()
{
}

void deepfw::launcher::detail::plugin::global_initialize(deepfw::core::result_status &rs)
{
    this->implementation_->global_initialize(rs);
}

std::shared_ptr<deepfw::launcher::detail::plugin> deepfw::launcher::detail::create_plugin(const std::string &file_name, deepfw::core::result_status &rs)
{
    deepfw::launcher::detail::library lib{file_name};

    lib.load(rs);

    if(rs.has_failed())
        return nullptr;

    auto factory_function = lib.resolve<void *()>("deep_launcher_plugin_factory_v1");

    if(factory_function == nullptr) {
        /* FIXME: set error (o plugin está inválido ou a lib não está carregada) */
        return nullptr;
    }

    auto plugin_implementation = reinterpret_cast<deepfw::launcher::detail::plugin_implementation_base *>(factory_function());

    if(plugin_implementation == nullptr)
        return nullptr;

    return std::make_shared<deepfw::launcher::detail::plugin>(std::move(lib), plugin_implementation);
}
