#include "deepfw/launcher/abstract_library_dependency.hpp"

static deepfw::launcher::abstract_library_dependency *s_dependencies{nullptr};

DEEPFW_DEFINE_PIMPL(deepfw::launcher::abstract_library_dependency, deepfw::launcher::abstract_library_dependency *)

deepfw::launcher::abstract_library_dependency::abstract_library_dependency() noexcept(noexcept(
                                                                                          deepfw::core::pimpl::construct_data(
                                                                                              std::declval<deepfw::launcher::abstract_library_dependency *>(),
                                                                                              s_dependencies
                                                                                          )))
{
    deepfw::core::pimpl::construct_data(this, s_dependencies);

    s_dependencies = this;
}

deepfw::launcher::abstract_library_dependency::~abstract_library_dependency()
{
    deepfw::launcher::abstract_library_dependency *current_dep = s_dependencies;
    deepfw::launcher::abstract_library_dependency *previous_dep = nullptr;

    while(current_dep != nullptr) {
        deepfw::launcher::abstract_library_dependency *next_dep = deepfw::core::pimpl::get_data(current_dep);

        if(current_dep == this) {
            if(previous_dep == nullptr) /* assert current_dep == s_dependencies == this */
                s_dependencies = next_dep;
            else
                deepfw::core::pimpl::get_data(previous_dep) = next_dep;

            deepfw::core::pimpl::get_data(current_dep) = nullptr;
            break;
        }

        current_dep = next_dep;
    }

    deepfw::core::pimpl::destruct_data(this);
}

/*** detail ***/
void deepfw::launcher::detail::iterate_registered_dependencies(const std::function<void (deepfw::launcher::abstract_library_dependency &)> &f)
{
    deepfw::launcher::abstract_library_dependency *dependency_ptr = s_dependencies;

    while(dependency_ptr != nullptr) {
        f(*dependency_ptr);
        dependency_ptr = deepfw::core::pimpl::get_data(dependency_ptr);
    }
}
