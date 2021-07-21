#ifndef DEEP_CORE_MEMORY_HPP_INCLUDED
#define DEEP_CORE_MEMORY_HPP_INCLUDED

#include "deep/core/config.h"

#include <memory>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

/* FIXME: terminar de implementar */
template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr T *to_address(T *p) noexcept
{
    static_assert(!std::is_function<T>::value, "A pointer-to-function cannot be used");
    return p;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_MEMORY_HPP_INCLUDED */
