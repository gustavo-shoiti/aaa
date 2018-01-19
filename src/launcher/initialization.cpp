#include "deepfw/launcher/initialization.hpp"
#include "deepfw/launcher/abstract_library_dependency.hpp"

void deepfw::launcher::global_initialize(deepfw::core::result_status &rs)
{
    deepfw::launcher::detail::iterate_registered_dependencies([&](deepfw::launcher::abstract_library_dependency &dep) {
        if(rs.has_failed())
            return;

        dep.global_initialize(rs);
    });
}

void deepfw::launcher::global_finalize() noexcept
{
    deepfw::launcher::detail::iterate_registered_dependencies([](deepfw::launcher::abstract_library_dependency &dep) {
        dep.global_finalize();
    });
}

void deepfw::launcher::thread_initialize(deepfw::core::result_status &rs)
{
    deepfw::launcher::detail::iterate_registered_dependencies([&](deepfw::launcher::abstract_library_dependency &dep) {
        if(rs.has_failed())
            return;

        dep.thread_initialize(rs);
    });
}

void deepfw::launcher::thread_finalize() noexcept
{
    deepfw::launcher::detail::iterate_registered_dependencies([](deepfw::launcher::abstract_library_dependency &dep) {
        dep.thread_finalize();
    });
}
