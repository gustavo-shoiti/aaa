#include "deep/launcher/abstract_library_dependency.hpp"

static deep::launcher::abstract_library_dependency *s_dependencies{nullptr};

struct DEEPBASE_LAUNCHER_VISIBILITY_HIDDEN deep::launcher::abstract_library_dependency::data
{
    deep::launcher::abstract_library_dependency * ptr_;
};

deep::launcher::abstract_library_dependency::abstract_library_dependency() noexcept
{
    this->impl_->ptr_ = s_dependencies;
    s_dependencies = this;
}

deep::launcher::abstract_library_dependency::~abstract_library_dependency()
{
    deep::launcher::abstract_library_dependency *current_dep = s_dependencies;
    deep::launcher::abstract_library_dependency *previous_dep = nullptr;

    while(current_dep != nullptr) {
        deep::launcher::abstract_library_dependency *next_dep = current_dep->impl_->ptr_;

        if(current_dep == this) {
            if(previous_dep == nullptr) /* assert current_dep == s_dependencies == this */
                s_dependencies = next_dep;
            else
                previous_dep->impl_->ptr_ = next_dep;

            current_dep->impl_->ptr_ = nullptr;
            break;
        }

        current_dep = next_dep;
    }
}

/*** detail ***/
void deep::launcher::detail::iterate_registered_dependencies(const std::function<void (deep::launcher::abstract_library_dependency &)> &f)
{
    deep::launcher::abstract_library_dependency *dependency_ptr = s_dependencies;

    while(dependency_ptr != nullptr) {
        f(*dependency_ptr);
        dependency_ptr = dependency_ptr->impl_->ptr_;
    }
}
