#include "cryptographic_hash_p.hpp"

const EVP_MD *deep::cryptography::evp_md_from_algorithm(deep::cryptography::cryptographic_hash::algorithm algorithm)
{
    switch (algorithm) {
        case deep::cryptography::cryptographic_hash::algorithm::sha1:
            return deep::cryptography::detail::openssl::get_functions()->EVP_sha1();

        case deep::cryptography::cryptographic_hash::algorithm::sha224:
            return deep::cryptography::detail::openssl::get_functions()->EVP_sha224();

        case deep::cryptography::cryptographic_hash::algorithm::sha256:
            return deep::cryptography::detail::openssl::get_functions()->EVP_sha256();

        case deep::cryptography::cryptographic_hash::algorithm::sha384:
            return deep::cryptography::detail::openssl::get_functions()->EVP_sha384();

        case deep::cryptography::cryptographic_hash::algorithm::sha512:
            return deep::cryptography::detail::openssl::get_functions()->EVP_sha512();
    }

    return nullptr;
}