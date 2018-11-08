import qbs
import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-launcher" }
    Depends { name: "lib-deep-launcher-openssl" }

    name: "lib-deep-cryptography"

    Export {
        Depends { name: "lib-deep-core" }
        Depends { name: "lib-deep-launcher" }
        //Depends { name: "lib-deep-launcher-openssl" }
    }

    Group {
        name: "Headers"
        prefix: "../../include/deep/"
        files: [
            "cryptography.hpp",

            // cryptography
            "cryptography/config.hpp",
            "cryptography/cryptographic_hash.hpp",
            "cryptography/cryptographic_system.hpp",
            "cryptography/encoding.hpp",
            "cryptography/evp_private_key.hpp",
            "cryptography/pkcs12.hpp",
            "cryptography/x509_certificate.hpp",

            // cryptography/detail/openssl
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

    Group {
        name: "Sources"
        prefix: ""
        files: [
            "cryptographic_hash.cpp",
            "cryptographic_system.cpp",
            "evp_private_key.cpp",
            "pkcs12.cpp",
            "x509_certificate.cpp",

            // detail/openssl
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
