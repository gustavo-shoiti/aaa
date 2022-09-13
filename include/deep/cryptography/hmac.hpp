#ifndef DEEP_CRYPTOGRAPHY_HMAC_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_HMAC_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/cryptography/cryptographic_hash.hpp"

#include "deep/core/byte_array.hpp"
#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS hmac
{
public:
    struct pimpl_allocator_type;

    ~hmac();
    hmac(hmac &&other) noexcept;
    hmac(const hmac &other);
    hmac& operator=(hmac &&other) noexcept;
    hmac& operator=(const hmac &other);

    void swap(hmac &other) noexcept;

    void reset(deep::cryptography::cryptographic_hash::algorithm algorithm, const deep::core::byte_array &private_key, deep::core::result::stack &rs);
    void update(const std::string &str, deep::core::result::stack &rs);
    void update(const deep::core::byte_array &ba, deep::core::result::stack &rs);
    void update(const unsigned char *data, std::size_t size, deep::core::result::stack &rs);
    deep::core::byte_array finish(deep::core::result::stack &rs) const;

    deep::cryptography::cryptographic_hash::algorithm get_algorithm() const noexcept;

    static hmac from_algorithm(deep::cryptography::cryptographic_hash::algorithm algorithm, const deep::core::byte_array &private_key, deep::core::result::stack &rs);

private:
    hmac();

    deep::core::pimpl::storage<hmac> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_HMAC_HPP_INCLUDED */
