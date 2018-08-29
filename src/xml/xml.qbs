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
            "xml/attribute_range.hpp",
            "xml/canonicalization.hpp",
            "xml/cdata_section.hpp",
            "xml/document.hpp",
            "xml/element.hpp",
            "xml/namespace_id.hpp",
            "xml/namespace_range.hpp",
            "xml/node.hpp",
            "xml/node_range.hpp",
            "xml/node_type.hpp",
            "xml/status_code.hpp",
            "xml/text.hpp",
            "xml/tree_walker.hpp",

            // xml/detail
            "xml/detail/attribute_data.hpp",
            "xml/detail/config.hpp",
            "xml/detail/element_data.hpp",
            "xml/detail/load_document.hpp",
            "xml/detail/namespace_data.hpp",
            "xml/detail/save_document.hpp",
            "xml/detail/save_element.hpp",

            // xml/detail/libxml2
            "xml/detail/libxml2/launcher_support.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "attribute.cpp",
            "attribute_range.cpp",
            "canonicalization.cpp",
            "cdata_section.cpp",
            "document.cpp",
            "element.cpp",
            "namespace_id.cpp",
            "namespace_range.cpp",
            "node.cpp",
            "node_range.cpp",
            "status_code.cpp",
            "text.cpp",
            "tree_walker.cpp",

            // detail
            "detail/load_document.cpp",
            "detail/save_document.cpp",
            "detail/save_element.cpp",

            // detail/libxml2
            "detail/libxml2/launcher_support.cpp"
        ]
    }
}
