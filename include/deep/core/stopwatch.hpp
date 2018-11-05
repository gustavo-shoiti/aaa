#ifndef DEEP_CORE_STOPWATCH_HPP_INCLUDED
#define DEEP_CORE_STOPWATCH_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/pimpl.hpp"

#include <chrono>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS stopwatch
{
public:
    stopwatch();
    stopwatch(stopwatch &&other) noexcept;
    stopwatch(const stopwatch &other);
    ~stopwatch();

    void start();
    void reset();
    std::chrono::milliseconds split();
    void swap(stopwatch &other) noexcept;

    stopwatch &operator=(stopwatch &&other) noexcept;
    stopwatch &operator=(const stopwatch &other);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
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
