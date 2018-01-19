import qbs

DeepLibrary {
    deepLibraryName: "launcher"

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    DeepHeaderGroup {
        files: [
            "launcher.hpp",

            // launcher
            "launcher/abstract_library_dependency.hpp",
            "launcher/initialization.hpp",

            // launcher/detail
            "launcher/detail/config.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "abstract_library_dependency.cpp",
            "initialization.cpp"
        ]
    }
}
