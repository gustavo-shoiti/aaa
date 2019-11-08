#include "deep/core/version.hpp"

unsigned long int deep::core::get_version_number() noexcept
{
    const unsigned long int major = DEEPBASE_VERSION_MAJOR;
    const unsigned long int minor = DEEPBASE_VERSION_MINOR;
    const unsigned long int patch = DEEPBASE_VERSION_PATCH;

    return ((major << 14) | (minor << 7) | patch);
}

const char *deep::core::get_version_string() noexcept
{
    return DEEPBASE_VERSION_STRING;
}
