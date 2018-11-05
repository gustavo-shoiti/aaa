#ifndef DEEP_CORE_UTILITY_HPP_INCLUDED
#define DEEP_CORE_UTILITY_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <utility>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

/* [C++17]: std::in_place_t */
struct in_place_t {
    explicit in_place_t() = default;
};

/* [C++17]: std::in_place_type_t */
template <typename T>
struct in_place_type_t {
    explicit in_place_type_t() = default;
};

/* [C++17]: std::in_place_index_t */
template <std::size_t I>
struct in_place_index_t {
    explicit in_place_index_t() = default;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_UTILITY_HPP_INCLUDED */
