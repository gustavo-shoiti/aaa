#ifndef DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICHASHP_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICHASHP_HPP_INCLUDED

#include "deep/cryptography/config.h"
#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

const EVP_MD *evp_md_from_algorithm(deep::cryptography::cryptographic_hash::algorithm algorithm);

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICHASHP_HPP_INCLUDED */
