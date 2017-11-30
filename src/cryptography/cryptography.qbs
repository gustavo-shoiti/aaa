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

    deepHeaders: [
        "cryptographic_hash.hpp",
        "encoding.hpp",
        "evp_private_key.hpp",
        "pkcs12.hpp",
        "x509_certificate.hpp",

        // detail
        "detail/config.hpp",

        // detail/openssl
        "detail/openssl/evp_pkey.hpp",
        "detail/openssl/evp_pkey_type.hpp",
        "detail/openssl/x509.hpp"
    ]

    deepSources: [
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
