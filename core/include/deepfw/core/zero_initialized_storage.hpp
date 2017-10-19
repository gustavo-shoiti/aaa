#ifndef __DEEPFW_CORE_ZERO_INITIALIZED_STORAGE_HPP_INCLUDED
#define __DEEPFW_CORE_ZERO_INITIALIZED_STORAGE_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <utility>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

/* Esta é uma alternativa para o std::aligned_storage que pode ser utilizada em constexpr */
template <std::size_t Length, std::size_t Alignment>
struct zero_initialized_storage {
    struct alignas(Alignment) type {
        template <std::size_t... Idx>
        constexpr type(std::index_sequence<Idx...>) noexcept : data_{(Idx - Idx)...} {}
        constexpr type() noexcept : type(std::make_index_sequence<Length>{}) {}

        unsigned char data_[Length];
    };
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_ZERO_INITIALIZED_STORAGE_HPP_INCLUDED */
