#include "deepfw/core/optional.hpp"

deepfw::core::nullopt_t deepfw::core::nullopt = deepfw::core::nullopt_t();
deepfw::core::in_place_t deepfw::core::in_place = deepfw::core::in_place_t();

deepfw::core::bad_optional_access::bad_optional_access()
{
}

deepfw::core::bad_optional_access::~bad_optional_access() DEEPFW_NOEXCEPT
{
}

const char *deepfw::core::bad_optional_access::what() const DEEPFW_NOEXCEPT
{
    return "bad_optional_access";
}
