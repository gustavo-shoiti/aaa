#ifndef DEEP_CORE_STATICSTORAGE_HPP_INCLUDED
#define DEEP_CORE_STATICSTORAGE_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/show_message_and_exit.hpp"

#include <climits>
#include <atomic>
#include <utility>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename T, std::size_t N>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE static_storage
{
    using bitmap_element_type = unsigned char;
    static constexpr std::size_t bitmap_valid_bits    = N;
    static constexpr std::size_t bitmap_element_bits  = sizeof(static_storage::bitmap_element_type) * CHAR_BIT;
    static constexpr std::size_t bitmap_element_count = (static_storage::bitmap_valid_bits / static_storage::bitmap_element_bits) + 1; // FIXME: toda a vez que (N % CHAR_BIT) == 0 está alocando um byte a mais

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static_storage() noexcept : index_bitmap_{}
    {
    }

    static_storage(static_storage &&) = delete;
    static_storage(const static_storage &) = delete;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~static_storage() noexcept(std::is_nothrow_destructible<T>::value) {
        for(std::size_t n = 0; n < static_storage::bitmap_element_count; ++n) {
            static_storage::bitmap_element_type value = this->index_bitmap_[n].load(std::memory_order_acquire);

            while(value != 0) {
                auto least_bit_pos_set = __builtin_ffsll(value);

                if(least_bit_pos_set < 1)
                    break;

                const static_storage::bitmap_element_type bit_index = least_bit_pos_set - 1;

                reinterpret_cast<T *>(&this->storage_)[(n * static_storage::bitmap_element_bits) + bit_index].~T();

                value &= ~(static_cast<static_storage::bitmap_element_type>(0x01) << bit_index);
            }
        }
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    std::enable_if_t<std::is_constructible<T, Args...>::value, T *> construct(Args &&... arguments_to_constructor) noexcept(std::is_nothrow_constructible<T, Args...>::value)
    {
        std::size_t unused_index;

        do {
            if(!this->get_unused_index(unused_index))
                return nullptr;
        } while(!this->set_index_used_flag(unused_index, true));

        return this->construct_impl(std::integral_constant<bool, std::is_nothrow_constructible<T, Args...>::value>{}, unused_index, std::forward<Args>(arguments_to_constructor)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void destruct(T *pointer) noexcept(std::is_nothrow_destructible<T>::value)
    {
        const std::size_t idx = this->get_index_from_pointer(pointer);

        pointer->~T();

        this->set_index_used_flag(idx, false);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool contains(const T *pointer) const noexcept {
        const T * const storage_ptr = reinterpret_cast<const T *>(&this->storage_);

        return (pointer >= storage_ptr) && (pointer < (storage_ptr + N));
    }

    static_storage &operator=(static_storage &&) = delete;
    static_storage &operator=(const static_storage &) = delete;

private:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE T *construct_impl(std::true_type, std::size_t idx, Args &&... a) noexcept
    {
        return new (this->get_pointer_from_index(idx)) T(std::forward<Args>(a)...);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE T *construct_impl(std::false_type, std::size_t idx, Args &&... a)
    {
        T *ptr;

        try {
            ptr = new (this->get_pointer_from_index(idx)) T(std::forward<Args>(a)...);
        } catch(...) {
            this->set_index_used_flag(idx, false);
            ptr = nullptr;
            throw;
        }

        return ptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool get_unused_index(std::size_t &idx) const {
        std::size_t total_bits_used = 0;

        for(std::size_t n = 0; n < static_storage::bitmap_element_count; ++n) {
            static_storage::bitmap_element_type value = this->index_bitmap_[n].load(std::memory_order_acquire);

            if(value == 0) {
                idx = total_bits_used;
                return true;
            }

            value = ~value;

            /* FIXME: criar função genérica */
            auto least_bit_pos_set = __builtin_ffsll(value);

            if(least_bit_pos_set < 1) {
                total_bits_used += static_storage::bitmap_element_bits;
                continue;
            }

            if(static_storage::bitmap_valid_bits < (least_bit_pos_set + total_bits_used))
                return false;

            idx = total_bits_used + least_bit_pos_set - 1;
            return true;
        }

        return false;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool set_index_used_flag(std::size_t idx, bool used) {
        const std::size_t bit_index = idx % static_storage::bitmap_element_bits;
        const std::size_t element_index = idx / static_storage::bitmap_element_bits;
        const static_storage::bitmap_element_type bit_mask = static_cast<static_storage::bitmap_element_type>(0x01) << bit_index;

        static_storage::bitmap_element_type new_value;
        static_storage::bitmap_element_type current_value = this->index_bitmap_[element_index].load(std::memory_order_acquire);

        do {
            if(used) {
                /*
                * Se o bit já estiver como 1 significa que outra thread passou
                * a utilizar o índice.
                */
                if(current_value & bit_mask)
                    return false;

                new_value = current_value | bit_mask;
            } else {
                /*
                * Ignora os casos em que o índice já não esteja sendo utilizado. Este comportamento é correto?
                */
                if((current_value & bit_mask) == 0)
                    return true;

                new_value = current_value & ~bit_mask;
            }
        } while(!this->index_bitmap_[element_index].compare_exchange_weak(current_value, new_value, std::memory_order_seq_cst));

        return true;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void *get_pointer_from_index(std::size_t idx) noexcept {
        if(idx >= N)
            deep::core::show_message_and_exit("static_storage::get_pointer_from_index: Index out of range", 1);

        return reinterpret_cast<T *>(&this->storage_) + idx;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS std::size_t get_index_from_pointer(const T *ptr) const noexcept {
        if(!this->contains(ptr))
            deep::core::show_message_and_exit("static_storage::get_index_from_pointer: The pointer is not within the storage range", 1);

        return (ptr - reinterpret_cast<const T *>(&this->storage_)) / sizeof(T);
    }

    std::atomic<static_storage::bitmap_element_type> index_bitmap_[static_storage::bitmap_element_count];
    typename std::aligned_storage<sizeof(T) * N, alignof(T)>::type storage_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_STATICSTORAGE_HPP_INCLUDED */
