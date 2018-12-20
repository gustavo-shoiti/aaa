#include "deep/launcher/initialization.hpp"
#include "deep/launcher/abstract_library_dependency.hpp"

void deep::launcher::global_initialize(deep::core::result::status &rs)
{
    deep::launcher::detail::iterate_registered_dependencies([&](deep::launcher::abstract_library_dependency &dep) {
        if(rs.has_failed())
            return;

        dep.global_initialize(rs);
    });
}

void deep::launcher::global_finalize() noexcept
{
    deep::launcher::detail::iterate_registered_dependencies([](deep::launcher::abstract_library_dependency &dep) {
        dep.global_finalize();
    });
}

void deep::launcher::thread_initialize(deep::core::result::status &rs)
{
    deep::launcher::detail::iterate_registered_dependencies([&](deep::launcher::abstract_library_dependency &dep) {
        if(rs.has_failed())
            return;

        dep.thread_initialize(rs);
    });
}

void deep::launcher::thread_finalize() noexcept
{
    deep::launcher::detail::iterate_registered_dependencies([](deep::launcher::abstract_library_dependency &dep) {
        dep.thread_finalize();
    });
}
