import qbs
import qbs.Probes

DeepLibrary {
    Probes.PkgConfigProbe {
        id: libcryptoProbe
        name: "libcrypto"
    }

    condition: libcryptoProbe.found

    cpp.defines: base.concat(libcryptoProbe.defines)
    cpp.includePaths: base.concat(libcryptoProbe.includePaths)
    cpp.libraryPaths: base.concat(libcryptoProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libcryptoProbe.libraries)

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "cryptography"
    }

    DeepLibraryDependency {
        moduleName: "launcher"
        libraryName: "libxml2"
    }

    deepLibraryName: "xml"

    DeepHeaderGroup {
        files: [
            // xml
            "xml/cdata_section.hpp",
            "xml/namespace_id.hpp",
            "xml/namespace_list.hpp",
            "xml/node_type.hpp",
            "xml/text.hpp",

            // xml/detail
            "xml/detail/config.hpp",

            // xml/detail/libxml2
            "xml/detail/libxml2/launcher_support.hpp",

            // xml/result_status_code
            "xml/result_status_code/process.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            // xml
            "cdata_section.cpp",
            "namespace_id.cpp",
            "text.cpp",

            // xml/detail/libxml2
            "detail/libxml2/launcher_support.cpp",

            // xml/result_status_code
            "result_status_code/process.cpp"
        ]
    }
}
