#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"

#include "deep/launcher/openssl/library_specification.hpp"

static const deep::launcher::openssl::library_specification &s_library_spec = deep::launcher::openssl::library_specification::create_static_instance();

const deep::launcher::openssl::functions *deepfw::cryptography::detail::openssl::get_functions() noexcept
{
    return s_library_spec.get_functions();
}
