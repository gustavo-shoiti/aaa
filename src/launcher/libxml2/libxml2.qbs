import qbs
import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-launcher" }

    name: "lib-deep-launcher-libxml2"

    Probes.PkgConfigProbe {
        id: libxmlProbe
        name: "libxml-2.0"
    }

    condition: !qbs.targetOS.contains("windows") && libxmlProbe.found

    cpp.defines: base.concat(libxmlProbe.defines)
    cpp.includePaths: base.concat(libxmlProbe.includePaths)
    cpp.libraryPaths: base.concat(libxmlProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libxmlProbe.libraries)

    Export {
        Depends { name: "cpp" }
        Depends { name: "lib-deep-core" }
        Depends { name: "lib-deep-launcher" }

        cpp.defines: base.concat(libxmlProbe.defines)
        cpp.includePaths: base.concat(libxmlProbe.includePaths)
        cpp.libraryPaths: base.concat(libxmlProbe.libraryPaths)
        cpp.dynamicLibraries: base.concat(libxmlProbe.libraries)
    }

    Group {
        name: "Headers"
        prefix: "../../../include/deep/launcher/"
        files: [
            "libxml2.hpp",

            // libxml2
            "libxml2/config.hpp",
            "libxml2/functions.hpp",
            "libxml2/library_specification.hpp",

            // libxml2/detail
            "libxml2/detail/functions_impl.hpp"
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
