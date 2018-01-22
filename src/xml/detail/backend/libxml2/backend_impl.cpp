#include "deepfw/xml/detail/backend/libxml2/backend_impl.hpp"

#include "deep/launcher/libxml2/library_specification.hpp"

static deep::launcher::libxml2::library_specification &s_launcher_libxml2_spec = deep::launcher::libxml2::library_specification::create_static_instance();

deepfw::xml::detail::backend::libxml2::backend_impl::backend_impl()
{
}

deepfw::xml::detail::backend::libxml2::backend_impl::~backend_impl()
{
}

const deep::launcher::libxml2::functions *deepfw::xml::detail::backend::libxml2::backend_impl::get_functions() const noexcept
{
    return s_launcher_libxml2_spec.get_functions();
}

