#ifndef DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICHASH_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICHASH_HPP_INCLUDED

#include "deep/cryptography/config.hpp"

#include "deep/core/byte_array.hpp"
#include "deep/core/adjust_integral.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/status.hpp"

#include <string>
#include <type_traits>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS cryptographic_hash
{
public:
    enum class algorithm : int {
        sha1,
        sha256,
        sha224,
        sha384,
        sha512
    };

    ~cryptographic_hash();
    cryptographic_hash(cryptographic_hash &&other) noexcept;
    cryptographic_hash(const cryptographic_hash &other);
    cryptographic_hash& operator=(cryptographic_hash &&other) noexcept;
    cryptographic_hash& operator=(const cryptographic_hash &other);

    void reset(algorithm alg, deep::core::result::status &rs);
    void update(const std::string &str);
    void update(const deep::core::byte_array &ba);
    void update(const unsigned char *data, std::size_t size);
    deep::core::byte_array finish(deep::core::result::status &rs) const;

    algorithm get_algorithm() const noexcept;

    static cryptographic_hash from_algorithm(algorithm algorithm, deep::core::result::status &rs);

private:
    cryptographic_hash();

    struct data;
    deep::core::pimpl::container<data, sizeof(void*) * 2> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICHASH_HPP_INCLUDED */
