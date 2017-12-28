import qbs
import qbs.Probes

DeepLibrary {
    Probes.PkgConfigProbe {
        id: libxmlProbe
        name: "libxml-2.0"
    }

    Probes.PkgConfigProbe {
        id: libcryptoProbe
        name: "libcrypto"
    }

    condition: libxmlProbe.found && libcryptoProbe.found

    cpp.defines: base.concat(libxmlProbe.defines, libcryptoProbe.defines)
    cpp.includePaths: base.concat(libxmlProbe.includePaths, libcryptoProbe.includePaths)
    cpp.libraryPaths: base.concat(libxmlProbe.libraryPaths, libcryptoProbe.libraryPaths)
    cpp.dynamicLibraries: base.concat(libxmlProbe.libraries, libcryptoProbe.libraries)

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    deepLibraryName: "xml"

    deepHeaders: [
        "attribute.hpp",
        "cdata_section.hpp",
        "context.hpp",
        "document.hpp",
        "element.hpp",
        "node.hpp",
        "node_ref.hpp",
        "node_type.hpp",
        "text.hpp",
        "walker.hpp",

        // detail
        "detail/backend.hpp",
        "detail/backend_storage.hpp",
        "detail/config.hpp",
        "detail/context_impl.hpp",
        "detail/node_storage.hpp",

        // detail/backend/libxml2
        "detail/backend/libxml2/backend_data.hpp",
        "detail/backend/libxml2/backend_impl.hpp",
        "detail/backend/libxml2/cdata_section_handler.hpp",
        "detail/backend/libxml2/document_handler.hpp",
        "detail/backend/libxml2/element_handler.hpp",
        "detail/backend/libxml2/iterator_handler.hpp",
        "detail/backend/libxml2/node_handler.hpp",
        "detail/backend/libxml2/text_handler.hpp",

        // gambi
        "gambi/gambi.hpp"
    ]

    deepSources: [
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
