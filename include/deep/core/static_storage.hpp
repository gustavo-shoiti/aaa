#ifndef DEEP_CORE_STATICSTORAGE_HPP_INCLUDED
#define DEEP_CORE_STATICSTORAGE_HPP_INCLUDED

#include "deep/core/show_message_and_exit.hpp"

#include <array>
#include <limits>
#include <climits>
#include <atomic>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename T, std::size_t N> class static_storage
{
public:
    static_storage() noexcept {
        for(decltype(auto) byte : this->index_) {
            byte = 0;
        }
    }

    ~static_storage() noexcept {
        this->destruct_all();
    }

    static_storage(static_storage &&) = delete;
    static_storage(const static_storage &) = delete;
    static_storage &operator=(static_storage &&) = delete;
    static_storage &operator=(const static_storage &) = delete;

    template <typename ...Args>
    T * construct(Args... arguments_to_constructor) noexcept
    {
        static const unsigned char all_bits_one = std::numeric_limits<unsigned char>::max();
        std::size_t counter = 0;

        for(std::atomic_uchar &byte : this->index_) {

            if(byte == all_bits_one) {
                counter++;
                continue;
            }

            for(std::size_t x = 0; x < CHAR_BIT && (counter * CHAR_BIT + x) < N; ++x) {
                unsigned char expected_byte = byte & ~static_cast<unsigned char>(1 << x);

                if(byte.compare_exchange_strong(expected_byte, byte | static_cast<unsigned char>(1 << x))) {
                    T * target = reinterpret_cast<T*>(&this->storage_) + ((counter * CHAR_BIT) + x);
                    new (target) T(std::forward<Args>(arguments_to_constructor)...);
                    return target;
                }
            }

            counter++;
        }

        return nullptr;
    }

    void destruct(T * pointer) noexcept
    {
        for(decltype(N) x = 0; x < N; ++x) {
            if((reinterpret_cast<T*>(&this->storage_) + x) == reinterpret_cast<T*>(pointer)) {
                std::atomic_uchar * byte = nullptr;

                try {
                    byte = &this->index_.at(x / CHAR_BIT);
                } catch(std::out_of_range) {
                    deep::core::show_message_and_exit("destruct: Não foi possível obter o byte corresponde ao indice do endereço a ser liberado pelo static_storage", 1);
                } catch(...) {
                    deep::core::show_message_and_exit("destruct: Foi lançado uma exceção que não está documentada, esperava-se apenas std::out_of_range", 1);
                }

                unsigned char bit_position = x % CHAR_BIT;
                unsigned char mask = static_cast<unsigned char>(~(1 << bit_position));

                pointer->~T();
                *byte &= mask;
                return;
            }
        }
    }

    bool contains(const T * pointer) const noexcept {
        for(decltype(N) x = 0; x < N; ++x) {
            if((reinterpret_cast<const T*>(&this->storage_) + x) == reinterpret_cast<const T*>(pointer)) {
                return true;
            }
        }

        return false;
    }

private:
    static constexpr std::size_t get_number_of_bytes() noexcept {
        return (N / CHAR_BIT) + ((N % CHAR_BIT) != 0 ? 1 : 0);
    }

    void destruct_all() noexcept {
        for(std::size_t x = 0; x < this->index_.size(); ++x) {
            std::atomic_uchar * byte = nullptr;

            try {
                byte = &this->index_.at(x);
            } catch(std::out_of_range) {
                deep::core::show_message_and_exit("destruct_all: Não foi possível obter um byte disponível no static_storage", 1);
            } catch(...) {
                deep::core::show_message_and_exit("destruct_all: Foi lançado uma exceção que não está documentada, esperava-se apenas std::out_of_range", 1);
            }

            for(std::size_t y = 0; y < CHAR_BIT && (x * CHAR_BIT + y) < N; ++y) {
                unsigned char expected_byte = *byte | static_cast<unsigned char>(1 << y);
                if(byte->compare_exchange_strong(expected_byte, *byte & ~static_cast<unsigned char>(1 << y))) {
                    T * pointer = reinterpret_cast<T*>(&this->storage_) + ((x * CHAR_BIT) + y);
                    pointer->~T();
                }
            }
        }
    }

    std::array<std::atomic_uchar, get_number_of_bytes()> index_;
    typename std::aligned_storage<sizeof(T) * N, alignof(T)>::type storage_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_STATICSTORAGE_HPP_INCLUDED */
