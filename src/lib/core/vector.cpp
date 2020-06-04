#include "deep/core/vector.hpp"

std::size_t deep::core::vector_impl::get_new_vector_capacity(std::size_t required) noexcept
{
    constexpr std::size_t PAGE_SIZE = 64;
    constexpr std::size_t PAGE_MASK = PAGE_SIZE - 1;

    std::size_t block_size = 0;

    if (required < PAGE_SIZE) {
        block_size = deep::core::next_power_of_2(required);
    } else {
        if (deep::core::add_overflow(&block_size, required, PAGE_SIZE - (required & PAGE_MASK)))
            block_size = 0;
    }

    return block_size;
}
