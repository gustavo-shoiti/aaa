import qbs

import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-core" }
    Depends { name: "lib-launcher" }

    name: "lib-launcher-curl"

    Probes.PkgConfigProbe {
        id: libcurlProbe
        name: "libcurl"
    }

    condition: libcurlProbe.found

    cpp.defines: base.concat(libcurlProbe.defines)
    cpp.includePaths: base.concat(libcurlProbe.includePaths)
    cpp.libraryPaths: base.concat(libcurlProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libcurlProbe.libraries)

    Export {
        Depends { name: "cpp" }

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
