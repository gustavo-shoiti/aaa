#include "deep/log/detail/backend.hpp"

#include "deep/log/detail/console.hpp"
#include "deep/log/detail/journal.hpp"
#include "deep/log/detail/syslog.hpp"

namespace {

deep::log::detail::backend_spec available_backends[] = {
    {deep::log::backend::console, {false}, deep::log::detail::console::create_log},
    {deep::log::backend::journald, {false}, deep::log::detail::journal::create_log},
    {deep::log::backend::syslog, {false}, deep::log::detail::syslog::create_log}
};

}

deep::log::detail::backend_spec *deep::log::detail::get_backend_array_pointer()
{
    return available_backends;
}

std::size_t deep::log::detail::get_backend_array_range()
{
    return (sizeof (available_backends) / sizeof (available_backends[0]));
}
