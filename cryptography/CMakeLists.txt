include(deep_library)

project(cryptography)

find_package(OpenSSL REQUIRED 1.1)

set(DEEPFW_CRYPTOGRAPHYPROJECT_HEADERS "include/deepfw/cryptography.hpp"
                                       "include/deepfw/cryptography/cryptographic_hash.hpp"
                                       "include/deepfw/cryptography/encoding.hpp"

                                       #detail
                                       "include/deepfw/cryptography/detail/config.hpp"

                                       #detail/openssl
                                       "include/deepfw/cryptography/detail/openssl/x509.hpp")

set(DEEPFW_CRYPTOGRAPHYPROJECT_SOURCES "src/cryptographic_hash.cpp"
                                       "src/x509_certificate.cpp"

                                       #detail/openssl
                                       "src/detail/openssl/x509.cpp")

deep_library_add("cryptography" SOURCES ${DEEPFW_CRYPTOGRAPHYPROJECT_SOURCES} HEADERS ${DEEPFW_CRYPTOGRAPHYPROJECT_HEADERS})

deep_library_add_include_dir("cryptography" "${PROJECT_SOURCE_DIR}/include" PUBLIC)
deep_library_add_include_dir("cryptography" "${OPENSSL_INCLUDE_DIR}" PRIVATE)

deep_library_add_dependency("cryptography" "core" PUBLIC)

#
# FIXME: create deep_library_add_external_dependency
#
target_link_libraries("cryptography_shared" PRIVATE ${OPENSSL_CRYPTO_LIBRARY})
