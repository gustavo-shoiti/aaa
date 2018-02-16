#ifndef __DEEPFW_CORE_STOPWATCH_HPP_INCLUDED
#define __DEEPFW_CORE_STOPWATCH_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include <chrono>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY bad_split_call : public std::exception
{
public:
    bad_split_call();
    ~bad_split_call() noexcept;

    const char *what() const noexcept;
};

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY stopwatch
{
    DEEPFW_DECLARE_PIMPL(stopwatch)

public:
    stopwatch() noexcept;
    stopwatch(stopwatch &&other) noexcept;
    stopwatch(const stopwatch &other);
    ~stopwatch();

    void start();
    void reset();
    std::chrono::milliseconds split();
    void swap(stopwatch &other) noexcept;

    stopwatch &operator=(stopwatch &&other) noexcept;
    stopwatch &operator=(const stopwatch &other);
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

namespace std {

inline void swap(deepfw::core::stopwatch &a, deepfw::core::stopwatch &b) noexcept {
    a.swap(b);
}

}

#endif /* __DEEPFW_CORE_STOPWATCH_HPP_INCLUDED */
