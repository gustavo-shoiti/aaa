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
            "xml/attribute.hpp",
            "xml/attribute_list.hpp",
            "xml/canonicalization_method.hpp",
            "xml/canonicalization_parameter.hpp",
            "xml/cdata_section.hpp",
            "xml/document.hpp",
            "xml/element.hpp",
            "xml/namespace_id.hpp",
            "xml/namespace_list.hpp",
            "xml/node.hpp",
            "xml/node_cast.hpp",
            "xml/node_list.hpp",
            "xml/node_type.hpp",
            "xml/range.hpp",
            "xml/text.hpp",

            // xml/detail
            "xml/detail/config.hpp",
            "xml/detail/load_xml.hpp",
            "xml/detail/node_data.hpp",
            "xml/detail/save_xml.hpp",

            // xml/detail/libxml2
            "xml/detail/libxml2/launcher_support.hpp",

            // xml/result_status_code
            "xml/result_status_code/process.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            // xml
            "attribute.cpp",
            "canonicalization_method.cpp",
            "canonicalization_parameter.cpp",
            "cdata_section.cpp",
            "document.cpp",
            "element.cpp",
            "namespace_id.cpp",
            "node.cpp",
            "node_cast.cpp",
            "range.cpp",
            "text.cpp",

            // xml/detail
            "detail/load_xml.cpp",
            "detail/save_xml.cpp",

            // xml/detail/libxml2
            "detail/libxml2/launcher_support.cpp",

            // xml/result_status_code
            "result_status_code/process.cpp"
        ]
    }
}
