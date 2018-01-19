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

            // launcher/detail
            "launcher/detail/config.hpp"
        ]
    }
}
