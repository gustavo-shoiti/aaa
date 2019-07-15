import qbs

import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-launcher" }

    name: "lib-deep-launcher-curl"

    Probes.PkgConfigProbe {
        id: libcurlProbe
        name: "libcurl"
    }

    condition: !qbs.targetOS.contains("windows") && libcurlProbe.found

    cpp.defines: base.concat(libcurlProbe.defines)
    cpp.includePaths: base.concat(libcurlProbe.includePaths)
    cpp.libraryPaths: base.concat(libcurlProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libcurlProbe.libraries)

    Export {
        Depends { name: "cpp" }
        Depends { name: "lib-deep-core" }
        Depends { name: "lib-deep-launcher" }

        cpp.defines: base.concat(libcurlProbe.defines)
        cpp.includePaths: base.concat(libcurlProbe.includePaths)
        cpp.libraryPaths: base.concat(libcurlProbe.libraryPaths)
        cpp.dynamicLibraries: base.concat(libcurlProbe.libraries)
    }

    Group {
        name: "Headers"
        prefix: "../../../include/deep/launcher/"
        files: [
            "curl.hpp",

            // curl
            "curl/config.hpp",
            "curl/functions.hpp",
            "curl/library_specification.hpp",

            // curl/detail
            "curl/detail/functions_impl.hpp"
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
