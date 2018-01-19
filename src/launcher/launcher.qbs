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
            "launcher/initialization.hpp",
            "launcher/initialization_guard.hpp",

            // launcher/detail
            "launcher/detail/config.hpp",
            "launcher/detail/library.hpp",
            "launcher/detail/plugin.hpp",
            "launcher/detail/plugin_implementation_base.hpp",
            "launcher/detail/plugin_manager.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "dependency_registry.cpp",
            "initialization.cpp",

            // detail
            "detail/library.cpp",
            "detail/plugin.cpp",
            "detail/plugin_implementation_base.cpp",
            "detail/plugin_manager.cpp"
        ]
    }
}
