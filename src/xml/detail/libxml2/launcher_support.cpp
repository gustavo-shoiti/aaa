#include "deepfw/xml/detail/libxml2/launcher_support.hpp"

#include "deep/launcher/libxml2/library_specification.hpp"

static const deep::launcher::libxml2::library_specification &s_library_spec = deep::launcher::libxml2::library_specification::create_static_instance();

const deep::launcher::libxml2::functions *deep::xml::detail::libxml2::get_functions() noexcept
{
    return s_library_spec.get_functions();
}
