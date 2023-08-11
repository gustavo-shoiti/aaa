#ifndef DEEP_CORE_STOPWATCH_HPP_INCLUDED
#define DEEP_CORE_STOPWATCH_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/pimpl.hpp"

#include <chrono>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS stopwatch
{
public:
    struct pimpl_allocator_type;

    stopwatch();
    stopwatch(stopwatch &&other) noexcept;
    stopwatch(const stopwatch &other);
    ~stopwatch();

    void start();
    void reset();
    std::chrono::milliseconds split();

    stopwatch &operator=(stopwatch &&other) noexcept;
    stopwatch &operator=(const stopwatch &other);

    void swap(stopwatch &other) noexcept;

private:
    deep::core::pimpl::storage<stopwatch> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

inline void swap(deep::core::stopwatch &a, deep::core::stopwatch &b) noexcept {
    a.swap(b);
}

}

#endif /* DEEP_CORE_STOPWATCH_HPP_INCLUDED */
