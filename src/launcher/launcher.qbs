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
            "launcher/dependency_registry.hpp",

            // launcher/detail
            "launcher/detail/config.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "dependency_registry.cpp"
        ]
    }
}
