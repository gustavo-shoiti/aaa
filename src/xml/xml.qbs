import qbs
import qbs.Probes

DeepLibrary {
    //Probes.PkgConfigProbe {
    //    id: libcryptoProbe
    //    name: "libcrypto"
    //}
    //
    //condition: libcryptoProbe.found
    //
    //cpp.defines: base.concat(libcryptoProbe.defines)
    //cpp.includePaths: base.concat(libcryptoProbe.includePaths)
    //cpp.libraryPaths: base.concat(libcryptoProbe.libraryPaths)
    //cpp.dynamicLibraries: base.concat(libcryptoProbe.libraries)
    cpp.includePaths: base.concat("C:\\src\\vcpkg\\installed\\x86-windows\\include")
    cpp.libraryPaths: base.concat("C:\\src\\vcpkg\\installed\\x86-windows\\lib") // release
    cpp.dynamicLibraries: base.concat("libeay32")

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
            "xml/context.hpp",
            "xml/document.hpp",
            "xml/element.hpp",
            "xml/node.hpp",
            "xml/node_ref.hpp",
            "xml/node_type.hpp",
            "xml/text.hpp",
            "xml/walker.hpp",

            // xml/detail
            "xml/detail/backend.hpp",
            "xml/detail/backend_storage.hpp",
            "xml/detail/config.hpp",
            "xml/detail/context_impl.hpp",
            "xml/detail/node_storage.hpp",

            // xml/detail/backend/libxml2
            "xml/detail/backend/libxml2/backend_data.hpp",
            "xml/detail/backend/libxml2/backend_impl.hpp",
            "xml/detail/backend/libxml2/cdata_section_handler.hpp",
            "xml/detail/backend/libxml2/document_handler.hpp",
            "xml/detail/backend/libxml2/element_handler.hpp",
            "xml/detail/backend/libxml2/iterator_handler.hpp",
            "xml/detail/backend/libxml2/node_handler.hpp",
            "xml/detail/backend/libxml2/text_handler.hpp",

            // xml/gambi
            "xml/gambi/gambi.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "attribute.cpp",
            "cdata_section.cpp",
            "context.cpp",
            "document.cpp",
            "element.cpp",
            "node.cpp",
            "node_ref.cpp",
            "text.cpp",
            "walker.cpp",

            // detail
            "detail/node_storage.cpp",

            // detail/backend/libxml2
            "detail/backend/libxml2/backend_impl.cpp",

            // gambi
            "gambi/gambi.cpp",
        ]
    }
}
