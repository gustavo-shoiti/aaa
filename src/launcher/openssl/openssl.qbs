import qbs
import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-launcher" }
    Depends { name: "lib-deep-core" }

    name: "lib-deep-launcher-openssl"

    Probes.PkgConfigProbe {
        id: opensslProbe
        name: "openssl"
    }

    condition: !qbs.targetOS.contains("windows") && opensslProbe.found

    cpp.defines: base.concat(opensslProbe.defines)
    cpp.includePaths: base.concat(opensslProbe.includePaths)
    cpp.libraryPaths: base.concat(opensslProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(opensslProbe.libraries)

    Export {
        Depends { name: "cpp" }
        Depends { name: "lib-deep-launcher" }
        Depends { name: "lib-deep-core" }

        cpp.defines: base.concat(opensslProbe.defines)
        cpp.includePaths: base.concat(opensslProbe.includePaths)
        cpp.libraryPaths: base.concat(opensslProbe.libraryPaths)
        cpp.dynamicLibraries: base.concat(opensslProbe.libraries)
    }

    Group {
        name: "Headers"
        prefix: "../../../include/deep/launcher/"
        files: [
            "openssl.hpp",

            // openssl
            "openssl/config.hpp",
            "openssl/functions.hpp",
            "openssl/library_specification.hpp",

            // openssl/detail
            "openssl/detail/functions_impl.hpp"
        ]
    }

    Group {
        name: "Sources"
        prefix: ""
        files: [
            "functions.cpp",
            "library_specification.cpp"
        ]
    }
}
