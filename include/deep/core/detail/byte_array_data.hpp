#ifndef DEEP_CORE_DETAIL_BYTE_ARRAY_DATA_HPP_INCLUDED
#define DEEP_CORE_DETAIL_BYTE_ARRAY_DATA_HPP_INCLUDED

#include "deep/core/config.h"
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

    explicit byte_array_data(deep::core::byte_array::size_type size,
                             deep::core::byte_array::size_type allocated,
                             deep::core::byte_array::size_type data_offset)
        : size_(size),
          allocated_(allocated),
          data_offset_(data_offset)
    {}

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

DEEPBASE_CORE_VISIBILITY_HIDDEN byte_array_data *allocate_empty() noexcept __attribute__((warn_unused_result));
DEEPBASE_CORE_VISIBILITY_HIDDEN byte_array_data *allocate_copy(const byte_array_data *other) __attribute__((warn_unused_result));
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

} /* byte_array_impl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_BYTE_ARRAY_DATA_HPP_INCLUDED */
