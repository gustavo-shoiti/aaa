#ifndef DEEP_LAUNCHER_ABSTRACTLIBRARYDEPENDENCY_HPP_INCLUDED
#define DEEP_LAUNCHER_ABSTRACTLIBRARYDEPENDENCY_HPP_INCLUDED

#include "deep/launcher/config.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"

#include <functional>

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class abstract_library_dependency;

namespace detail {

DEEPBASE_LAUNCHER_VISIBILITY_HIDDEN void iterate_registered_dependencies(const std::function<void(deep::launcher::abstract_library_dependency &)> &f);

} /* detail */

class DEEPBASE_LAUNCHER_VISIBILITY_CLASS abstract_library_dependency
{
public:
    abstract_library_dependency() noexcept;
    abstract_library_dependency(const abstract_library_dependency &) = delete;
    virtual ~abstract_library_dependency();

    virtual void global_initialize(deep::core::result::stack &rs) = 0;
    virtual void global_finalize() noexcept = 0;
    virtual void thread_initialize(deep::core::result::stack &rs) = 0;
    virtual void thread_finalize() noexcept = 0;

    abstract_library_dependency &operator=(const abstract_library_dependency &) = delete;

private:
    friend void deep::launcher::detail::iterate_registered_dependencies(const std::function<void(deep::launcher::abstract_library_dependency &)> &f);

    struct data;

    /* Esse métodos estão declarados aqui mas não são implementados de propósito */
    abstract_library_dependency(abstract_library_dependency &&) noexcept;
    abstract_library_dependency &operator=(abstract_library_dependency &&) noexcept;
    /*  */

    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /* DEEP_LAUNCHER_ABSTRACTLIBRARYDEPENDENCY_HPP_INCLUDED */
