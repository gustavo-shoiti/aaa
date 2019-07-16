#ifndef DEEP_CORE_DETAIL_BYTE_ARRAY_DATA_HPP_INCLUDED
#define DEEP_CORE_DETAIL_BYTE_ARRAY_DATA_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/byte_array.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN byte_array_data
{
    byte_array_data() = delete;
    byte_array_data(byte_array_data &&) = delete;
    byte_array_data(const byte_array_data &) = delete;

    byte_array_data &operator=(byte_array_data &&) = delete;
    byte_array_data &operator=(const byte_array_data &) = delete;

    deep::core::byte_array::size_type size_;
    deep::core::byte_array::size_type allocated_;
    deep::core::byte_array::size_type data_offset_;

    unsigned char *get_data() noexcept {
        return reinterpret_cast<unsigned char *>(this) + this->data_offset_;
    }

    const unsigned char *get_data() const noexcept {
        return reinterpret_cast<const unsigned char *>(this) + this->data_offset_;
    }
};

namespace byte_array_impl {

#if defined(DEEP_COMPILER_MSVC)
    #define DEEP_BYTEARRAY_WARNUNUSEDRESULT _Check_return_
#else
    #define DEEP_BYTEARRAY_WARNUNUSEDRESULT __attribute__((warn_unused_result))
#endif

DEEPBASE_CORE_VISIBILITY_HIDDEN byte_array_data *allocate_empty() noexcept DEEP_BYTEARRAY_WARNUNUSEDRESULT;
DEEPBASE_CORE_VISIBILITY_HIDDEN byte_array_data *allocate_copy(const byte_array_data *other) DEEP_BYTEARRAY_WARNUNUSEDRESULT;
DEEPBASE_CORE_VISIBILITY_HIDDEN void deallocate(byte_array_data *ptr) noexcept;
DEEPBASE_CORE_VISIBILITY_HIDDEN void reallocate(byte_array_data *&ptr, deep::core::byte_array::size_type size);
DEEPBASE_CORE_VISIBILITY_HIDDEN void resize(byte_array_data *&ptr, deep::core::byte_array::size_type size);
DEEPBASE_CORE_VISIBILITY_HIDDEN void grow(byte_array_data *&ptr, deep::core::byte_array::size_type increment);
DEEPBASE_CORE_VISIBILITY_HIDDEN void fill(byte_array_data *ptr, unsigned char value);
DEEPBASE_CORE_VISIBILITY_HIDDEN unsigned char *insert(byte_array_data *&ptr, const unsigned char *pos, deep::core::byte_array::size_type count, unsigned char value);
DEEPBASE_CORE_VISIBILITY_HIDDEN unsigned char *insert(byte_array_data *&ptr, const unsigned char *pos, const unsigned char *first, const unsigned char *last);
DEEPBASE_CORE_VISIBILITY_HIDDEN unsigned char *erase(byte_array_data *ptr, const unsigned char *first, const unsigned char *last);
DEEPBASE_CORE_VISIBILITY_HIDDEN unsigned char *copy(byte_array_data *ptr, const unsigned char *first, const unsigned char *last);
DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::byte_array::size_type get_maximum_size(const byte_array_data *ptr) noexcept;
DEEPBASE_CORE_VISIBILITY_HIDDEN void check_range(const byte_array_data *ptr, deep::core::byte_array::size_type index);

#undef DEEP_BYTEARRAY_WARNUNUSEDRESULT

} /* byte_array_impl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_BYTE_ARRAY_DATA_HPP_INCLUDED */
