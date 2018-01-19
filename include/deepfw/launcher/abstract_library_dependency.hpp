#ifndef __DEEPFW_LAUNCHER_ABSTRACT_LIBRARY_DEPENDENCY_HPP_INCLUDED
#define __DEEPFW_LAUNCHER_ABSTRACT_LIBRARY_DEPENDENCY_HPP_INCLUDED

#include "deepfw/launcher/detail/config.hpp"

#include "deepfw/core/pimpl.hpp"
#include "deepfw/core/result_status.hpp"

#include <functional>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace launcher {

class DEEPFW_LAUNCHERLIBRARY_PUBLIC abstract_library_dependency
{
    DEEPFW_DECLARE_PIMPL(abstract_library_dependency)

public:
    abstract_library_dependency() noexcept;
    abstract_library_dependency(abstract_library_dependency &&) = delete;
    abstract_library_dependency(const abstract_library_dependency &) = delete;
    virtual ~abstract_library_dependency();

    virtual void global_initialize(deepfw::core::result_status &rs) = 0;
    virtual void global_finalize() noexcept = 0;
    virtual void thread_initialize(deepfw::core::result_status &rs) = 0;
    virtual void thread_finalize() noexcept = 0;

    abstract_library_dependency &operator=(abstract_library_dependency &&) = delete;
    abstract_library_dependency &operator=(const abstract_library_dependency &) = delete;
};

namespace detail {

DEEPFW_LAUNCHERLIBRARY_PRIVATE void iterate_registered_dependencies(const std::function<void(deepfw::launcher::abstract_library_dependency &)> &f);

} /* detail */
} /* launcher */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_LAUNCHER_ABSTRACT_LIBRARY_DEPENDENCY_HPP_INCLUDED */
