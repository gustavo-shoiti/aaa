import qbs
import qbs.Probes

DeepLibrary {
    deepLibraryName: "cryptography"

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    DeepLibraryDependency {
        moduleName: "launcher"
        libraryName: "openssl"
    }

    DeepHeaderGroup {
        files: [
            "cryptography.hpp",

            // cryptography
            "cryptography/cryptographic_hash.hpp",
            "cryptography/cryptographic_system.hpp",
            "cryptography/encoding.hpp",
            "cryptography/evp_private_key.hpp",
            "cryptography/pkcs12.hpp",
            "cryptography/x509_certificate.hpp",

            // cryptography/detail
            "cryptography/detail/config.hpp",

            // cryptography/detail/openssl
            "cryptography/detail/openssl/cryptographic_system.hpp",
            "cryptography/detail/openssl/evp_md_ctx.hpp",
            "cryptography/detail/openssl/evp_pkey.hpp",
            "cryptography/detail/openssl/evp_pkey_type.hpp",
            "cryptography/detail/openssl/errors.hpp",
            "cryptography/detail/openssl/get_result_status.hpp",
            "cryptography/detail/openssl/launcher_support.hpp",
            "cryptography/detail/openssl/x509.hpp",

            // cryptography/result_status_code
            "cryptography/result_status_code/certificado.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "cryptographic_hash.cpp",
            "cryptographic_system.cpp",
            "evp_private_key.cpp",
            "pkcs12.cpp",
            "x509_certificate.cpp",

            // detail/openssl
            "detail/openssl/cryptographic_system.cpp",
            "detail/openssl/evp_md_ctx.cpp",
            "detail/openssl/evp_pkey.cpp",
            "detail/openssl/evp_pkey_type.cpp",
            "detail/openssl/errors.cpp",
            "detail/openssl/get_result_status.cpp",
            "detail/openssl/launcher_support.cpp",
            "detail/openssl/x509.cpp",

            // result_status_code
            "result_status_code/certificado.cpp"
        ]
    }
}
