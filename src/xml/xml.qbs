import qbs
import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-launcher" }
    Depends { name: "lib-deep-launcher-libxml2" }

    name: "lib-deep-xml"
    condition: !qbs.targetOS.contains("windows")

    Export {
        Depends { name: "lib-deep-core" }
        Depends { name: "lib-deep-launcher" }
//        Depends { name: "lib-deep-launcher-libxml2" }
    }

    Group {
        name: "Headers"
        prefix: "../../include/deep/"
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
            "xml/result_category.hpp",
            "xml/text.hpp",
            "xml/tree_walker.hpp",
            "xml/config.hpp",

            // xml/detail
            "xml/detail/attribute_data.hpp",
            "xml/detail/element_data.hpp",
            "xml/detail/load_document.hpp",
            "xml/detail/namespace_data.hpp",
            "xml/detail/save_document.hpp",
            "xml/detail/save_element.hpp",

            // xml/detail/libxml2
            "xml/detail/libxml2/launcher_support.hpp"
        ]
    }

    Group {
        name: "Sources"
        prefix: ""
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
            "result_category.cpp",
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
