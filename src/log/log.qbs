import qbs
import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }

    name: "lib-deep-log"

    Probes.PkgConfigProbe {
        id: libSystemdProbe
        name: "libsystemd"
    }

    condition: !qbs.targetOS.contains("windows") && libSystemdProbe.found

    cpp.defines: base.concat(libSystemdProbe.defines)
    cpp.includePaths: base.concat(libSystemdProbe.includePaths)
    cpp.libraryPaths: base.concat(libSystemdProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libSystemdProbe.libraries)

    Export {
        Depends { name: "lib-deep-core" }
        cpp.libraryPaths: base.concat(libSystemdProbe.libraryPaths)
        cpp.dynamicLibraries: base.concat(libSystemdProbe.libraries)
    }

    Group {
        name: "Headers"
        prefix: "../../include/deep/"
        files: [
            "log.hpp",

            // log
            "log/category.hpp",
            "log/config.hpp",
            "log/initialization.hpp",
            "log/status_code.hpp",
            "log/writer.hpp",

            // log/detail
            "log/detail/configuration.hpp",
            "log/detail/journal.hpp",
            "log/detail/syslog.hpp",
            "log/detail/console.hpp",
            "log/detail/backend.hpp"
        ]
    }

    Group {
        name: "Sources"
        prefix: ""
        files: [
            "category.cpp",
            "initialization.cpp",
            "status_code.cpp",
            "writer.cpp",

            // detail
            "detail/configuration.cpp",
            "detail/journal.cpp",
            "detail/syslog.cpp",
            "detail/console.cpp",
            "detail/backend.cpp"
        ]
    }
}

