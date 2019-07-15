import qbs
import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }

    name: "lib-deep-archive"

    Probes.PkgConfigProbe {
        id: libarchiveProbe
        name: "libarchive"
    }

    condition: !qbs.targetOS.contains("windows") && libarchiveProbe.found

    cpp.defines: base.concat(libarchiveProbe.defines)
    cpp.includePaths: base.concat(libarchiveProbe.includePaths)
    cpp.libraryPaths: base.concat(libarchiveProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libarchiveProbe.libraries)

    Export {
        Depends { name: "lib-deep-core" }
    }

    Group {
        name: "Headers"
        prefix: "../../include/deep/"
        files: [
            "archive.hpp",
            "archive/config.hpp",
            "archive/entry.hpp",
            "archive/error.hpp",
            "archive/filter.hpp",
            "archive/format.hpp",
            "archive/io_device.hpp",
            "archive/writer.hpp",

            // detail
            "archive/detail/helper.hpp"
        ]
    }

    Group {
        name: "Sources"
        files: [
            "entry.cpp",
            "error.cpp",
            "io_device.cpp",
            "writer.cpp"
        ]
    }
}
