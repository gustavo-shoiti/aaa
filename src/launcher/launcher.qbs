import qbs

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }

    name: "lib-deep-launcher"
    condition: !qbs.targetOS.contains("windows")

    Export {
        Depends { name: "lib-deep-core" }
    }

    Group {
        name: "Headers"
        prefix: "../../include/deep/launcher/"
        files: [
            "abstract_library_dependency.hpp",
            "config.hpp",
            "initialization.hpp"
        ]
    }

    Group {
        name: "Sources"
        prefix: ""
        files: [
            "abstract_library_dependency.cpp",
            "initialization.cpp"
        ]
    }
}
