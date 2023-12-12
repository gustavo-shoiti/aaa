include(sgbsys-library)

set(DEEP_CRYPTOGRAPHY_HEADERS "cipher.hpp"
                              "config.h"
                              "cryptographic_hash.hpp"
                              "cryptographic_system.hpp"
                              "encoding.hpp"
                              "evp_private_key.hpp"
                              "hmac.hpp"
                              "oid.hpp"
                              "pkcs12.hpp"
                              "result_category.hpp"
                              "x509_certificate.hpp"

                              # detail/openssl
                              "detail/openssl/errors.hpp"
                              "detail/openssl/evp_cipher_ctx.hpp"
                              "detail/openssl/evp_md_ctx.hpp"
                              "detail/openssl/evp_pkey.hpp"
                              "detail/openssl/evp_pkey_type.hpp"
                              "detail/openssl/get_result_status.hpp"
                              "detail/openssl/launcher_support.hpp"
                              "detail/openssl/x509.hpp")

set(DEEP_CRYPTOGRAPHY_PRIVATE_HEADERS "cryptographic_hash_p.hpp")

set(DEEP_CRYPTOGRAPHY_SOURCES "cipher.cpp"
                              "cryptographic_hash.cpp"
                              "cryptographic_hash_p.cpp"
                              "cryptographic_system.cpp"
                              "evp_private_key.cpp"
                              "hmac.cpp"
                              "oid.cpp"
                              "pkcs12.cpp"
                              "result_category.cpp"
                              "x509_certificate.cpp"

                              # detail/openssl
                              "detail/openssl/errors.cpp"
                              "detail/openssl/evp_cipher_ctx.cpp"
                              "detail/openssl/evp_md_ctx.cpp"
                              "detail/openssl/evp_pkey.cpp"
                              "detail/openssl/evp_pkey_type.cpp"
                              "detail/openssl/get_result_status.cpp"
                              "detail/openssl/launcher_support.cpp"
                              "detail/openssl/x509.cpp")

sgbsys_library_add("cryptography" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_CRYPTOGRAPHY_HEADERS}
                                                            PRIVATE_HEADERS ${DEEP_CRYPTOGRAPHY_PRIVATE_HEADERS}
                                                            SOURCES ${DEEP_CRYPTOGRAPHY_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
target_link_libraries("${_target}" PRIVATE deep::launcher::openssl)

add_subdirectory("xml")
