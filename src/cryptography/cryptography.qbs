import qbs
import qbs.Probes

DeepLibrary {
    Probes.PkgConfigProbe {
        id: libcryptoProbe
        name: "libcrypto"
    }

    condition: libcryptoProbe.found

    cpp.defines: base.concat(libcryptoProbe.defines)
    cpp.includePaths: base.concat(libcryptoProbe.includePaths)
    cpp.libraryPaths: base.concat(libcryptoProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libcryptoProbe.libraries)

    deepLibraryName: "cryptography"

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    DeepHeaderGroup {
        files: [
            "cryptography.hpp",

            // cryptography
            "cryptography/cryptographic_hash.hpp",
            "cryptography/encoding.hpp",
            "cryptography/evp_private_key.hpp",
            "cryptography/pkcs12.hpp",
            "cryptography/x509_certificate.hpp",

            // cryptography/detail
            "cryptography/detail/config.hpp",

            // cryptography/detail/openssl
            "cryptography/detail/openssl/evp_pkey.hpp",
            "cryptography/detail/openssl/evp_pkey_type.hpp",
            "cryptography/detail/openssl/x509.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "cryptographic_hash.cpp",
            "evp_private_key.cpp",
            "pkcs12.cpp",
            "x509_certificate.cpp",

            // detail/openssl
            "detail/openssl/evp_pkey.cpp",
            "detail/openssl/evp_pkey_type.cpp",
            "detail/openssl/x509.cpp"
        ]
    }
}
