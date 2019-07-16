#include "deep/core/detail/byte_array_data.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/math.hpp"

#include <stdexcept>
#include <string>

namespace {

/* FIXME: implementar a função deep::core::add_overflow para o MSVC */
#if defined(DEEP_COMPILER_MSVC)
bool workaround_msvc_add_overflow(deep::core::byte_array::size_type *result, deep::core::byte_array::size_type a, deep::core::byte_array::size_type b)
{
    const deep::core::byte_array::size_type max_value = std::numeric_limits<deep::core::byte_array::size_type>::max();

    if((max_value - a) < b)
        return true;

    *result = a + b;
    return false;
}
#endif

deep::core::detail::byte_array_data *get_shared_empty() noexcept
{
    static deep::core::detail::byte_array_data static_data{0, 0, sizeof(deep::core::detail::byte_array_data)};
    return &static_data;
}

deep::core::byte_array::size_type get_maximum_size_impl(deep::core::byte_array::size_type header_size) noexcept
{
    return std::numeric_limits<deep::core::byte_array::size_type>::max() - header_size;
}

/*
* Até 1024 bytes, sempre dobra o tamanho até que seja suficiente para armazenar 'required_size' bytes.
* Após 1024 bytes, sempre retorna o proxímo multiplo de 1024.
*/
deep::core::byte_array::size_type calculate_block_size(deep::core::byte_array::size_type required_size, deep::core::byte_array::size_type *header_size) noexcept
{
    constexpr deep::core::byte_array::size_type PAGE_SIZE = 1024;  /* Precisa ser sempre o resultado de uma potencia na base 2! (sério, essa função inteira se baseia nisso) */
    constexpr deep::core::byte_array::size_type PAGE_MASK = PAGE_SIZE - 1;
    constexpr deep::core::byte_array::size_type HEADER_SIZE = sizeof(deep::core::detail::byte_array_data);

    if(required_size > get_maximum_size_impl(HEADER_SIZE))
        return 0;

    deep::core::byte_array::size_type block_size = 0;

#if defined(DEEP_COMPILER_MSVC)
    if(workaround_msvc_add_overflow(&block_size, required_size, HEADER_SIZE))
#else
    if(deep::core::add_overflow(&block_size, required_size, HEADER_SIZE))
#endif
        return 0;

    if(block_size < PAGE_SIZE) {
        block_size = deep::core::next_power_of_2(block_size);
    } else if(block_size & PAGE_MASK) {
        deep::core::byte_array::size_type new_block_size = 0;

#if defined(DEEP_COMPILER_MSVC)
        if(workaround_msvc_add_overflow(&new_block_size, block_size, (PAGE_MASK - (block_size & PAGE_MASK)) + 1))
#else
        if(!deep::core::add_overflow(&new_block_size, block_size, (PAGE_MASK - (block_size & PAGE_MASK)) + 1))
#endif
            block_size = new_block_size;
    }

    *header_size = HEADER_SIZE;

    return block_size;
}

deep::core::detail::byte_array_data *allocate(deep::core::byte_array::size_type size)
{
    if(size < 1)
        return deep::core::detail::byte_array_impl::allocate_empty();

    deep::core::byte_array::size_type header_size = 0;

    const auto block_size = calculate_block_size(size, &header_size);

    if(block_size < 1)
        throw std::length_error{"deep::core::detail::deep::core::detail::byte_array_impl::allocate"};

    deep::core::detail::byte_array_data *ptr = reinterpret_cast<deep::core::detail::byte_array_data *>(std::malloc(block_size));

    if(ptr == nullptr)
        throw std::bad_alloc{};

    ptr->size_ = 0;
    ptr->allocated_ = block_size - header_size;
    ptr->data_offset_ = header_size;

    return ptr;
}

unsigned char *copy_impl(unsigned char *dest, const unsigned char *begin, const unsigned char *end)
{
    while(begin != end) {
        *dest = *begin;

        dest++;
        begin++;
    }

    return dest;
}

void copy_backward_impl(unsigned char *dest, const unsigned char *begin, const unsigned char *end)
{
    while(begin != end)
        *(--dest) = *(--end);
}

void fill_impl(unsigned char *begin, unsigned char *end, unsigned char value)
{
    while(begin != end) {
        *begin = value;
        begin++;
    }
}

}

deep::core::detail::byte_array_data *deep::core::detail::byte_array_impl::allocate_empty() noexcept
{
    return get_shared_empty();
}

deep::core::detail::byte_array_data *deep::core::detail::byte_array_impl::allocate_copy(const deep::core::detail::byte_array_data *other)
{
    if(other == get_shared_empty() || other->size_ < 1)
        return get_shared_empty();

    deep::core::detail::byte_array_data *ptr = allocate(other->size_);

    ptr->size_ = other->size_;

    copy_impl(ptr->get_data(), other->get_data(), other->get_data() + other->size_);

    return ptr;
}

void deep::core::detail::byte_array_impl::deallocate(deep::core::detail::byte_array_data *ptr) noexcept
{
    if(ptr != get_shared_empty())
        std::free(ptr);
}

void deep::core::detail::byte_array_impl::reallocate(deep::core::detail::byte_array_data *&ptr, deep::core::byte_array::size_type size)
{
    if(ptr == get_shared_empty()) {
        ptr = allocate(size);
        return;
    }

    deep::core::byte_array::size_type header_size = 0;

    const auto block_size = calculate_block_size(size, &header_size);

    if(block_size < 1)
        throw std::length_error{"deep::core::detail::byte_array_impl::reallocate"};

    /*
    * Enquanto não estiver considerando alinhamento não faz sentido que o 'header_size'
    * seja diferente durante as chamadas do deep::core::detail::byte_array_impl::calculate_block_size
    */
    if(ptr->data_offset_ != header_size)
        throw std::logic_error{"[deepfw]: internal error: ptr->data_offset_ != header_size"};

    if(ptr->allocated_ >= (block_size - header_size))
        return;

    deep::core::detail::byte_array_data *new_ptr = reinterpret_cast<deep::core::detail::byte_array_data *>(std::realloc(ptr, block_size));

    if(new_ptr == nullptr)
        throw std::bad_alloc{};

    new_ptr->allocated_ = block_size - header_size;

    ptr = new_ptr;
}

void deep::core::detail::byte_array_impl::resize(deep::core::detail::byte_array_data *&ptr, deep::core::byte_array::size_type size)
{
    deep::core::detail::byte_array_impl::reallocate(ptr, size);

    if(ptr != get_shared_empty())
        ptr->size_ = size;
}

void deep::core::detail::byte_array_impl::grow(deep::core::detail::byte_array_data *&ptr, deep::core::byte_array::size_type increment)
{
    deep::core::byte_array::size_type new_size = 0;

#if defined(DEEP_COMPILER_MSVC)
    if(workaround_msvc_add_overflow(&new_size, ptr->size_, increment))
#else
    if(deep::core::add_overflow(&new_size, ptr->size_, increment))
#endif
        throw std::length_error{"deep::core::detail::byte_array_impl::grow"};

    deep::core::detail::byte_array_impl::resize(ptr, new_size);
}

void deep::core::detail::byte_array_impl::fill(deep::core::detail::byte_array_data *ptr, unsigned char value)
{
    if(ptr != get_shared_empty())
        fill_impl(ptr->get_data(), ptr->get_data() + ptr->size_, value);
}

unsigned char * deep::core::detail::byte_array_impl::insert(deep::core::detail::byte_array_data *&ptr, const unsigned char *pos, deep::core::byte_array::size_type count, unsigned char value)
{
    const auto index = pos - ptr->get_data();

    if(count >= 1) {
        const auto old_size = ptr->size_;

        deep::core::detail::byte_array_impl::grow(ptr, count);
        copy_backward_impl(ptr->get_data() + ptr->size_, ptr->get_data() + index, ptr->get_data() + old_size);
        fill_impl(ptr->get_data() + index, ptr->get_data() + index + count, value);
    }

    return ptr->get_data() + index;
}

unsigned char * deep::core::detail::byte_array_impl::insert(deep::core::detail::byte_array_data *&ptr, const unsigned char *pos, const unsigned char *first, const unsigned char *last)
{
    const auto index = pos - ptr->get_data();

    if(first != last) {
        const auto count = deep::core::adjust_integral<deep::core::byte_array::size_type>(last - first);
        const auto old_size = ptr->size_;

        deep::core::detail::byte_array_impl::grow(ptr, count);
        copy_backward_impl(ptr->get_data() + ptr->size_, ptr->get_data() + index, ptr->get_data() + old_size);
        copy_impl(ptr->get_data() + index, first, last);
    }

    return ptr->get_data() + index;
}

unsigned char * deep::core::detail::byte_array_impl::erase(deep::core::detail::byte_array_data *ptr, const unsigned char *first, const unsigned char *last)
{
    const auto first_index = first - ptr->get_data();

    if(first != last) {
        const auto last_index = last - ptr->get_data();

        copy_impl(ptr->get_data() + first_index, ptr->get_data() + last_index, ptr->get_data() + ptr->size_);

        ptr->size_ -= deep::core::adjust_integral<deep::core::byte_array::size_type>(last_index - first_index);
    }

    return ptr->get_data() + first_index;
}

unsigned char * deep::core::detail::byte_array_impl::copy(deep::core::detail::byte_array_data *ptr, const unsigned char *first, const unsigned char *last)
{
    return copy_impl(ptr->get_data(), first, last);
}

deep::core::byte_array::size_type deep::core::detail::byte_array_impl::get_maximum_size(const deep::core::detail::byte_array_data *ptr) noexcept
{
    return get_maximum_size_impl(ptr->data_offset_);
}

void deep::core::detail::byte_array_impl::check_range(const deep::core::detail::byte_array_data *ptr, deep::core::byte_array::size_type index)
{
    if(index >= ptr->size_) {
        std::string str = "The index ";

        str += std::to_string(index);
        str += " is not within the range of byte array (size: ";
        str += std::to_string(ptr->size_);
        str += ")";

        throw std::out_of_range{str};
    }
}
