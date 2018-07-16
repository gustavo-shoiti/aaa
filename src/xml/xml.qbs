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
            "xml.hpp",

            // xml
            "xml/attribute.hpp",
            "xml/cdata_section.hpp",
            "xml/namespace_id.hpp",
            "xml/node.hpp",
            "xml/node_type.hpp",
            "xml/text.hpp",

            // xml/detail
            "xml/detail/config.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "attribute.cpp",
            "cdata_section.cpp",
            "namespace_id.cpp",
            "node.cpp",
            "text.cpp"
        ]
    }
}
