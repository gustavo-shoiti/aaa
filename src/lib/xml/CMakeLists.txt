include(sgbsys-library)

set(DEEP_XML_HEADERS "attribute.hpp"
                     "attribute_range.hpp"
                     "canonicalization.hpp"
                     "cdata_section.hpp"
                     "config.h"
                     "document.hpp"
                     "element.hpp"
                     "namespace_id.hpp"
                     "namespace_range.hpp"
                     "node.hpp"
                     "node_range.hpp"
                     "node_type.hpp"
                     "result_category.hpp"
                     "text.hpp"
                     "tree_walker.hpp"

                     # detail
                     "detail/attribute_data.hpp"
                     "detail/element_data.hpp"
                     "detail/load_document.hpp"
                     "detail/namespace_data.hpp"
                     "detail/save_document.hpp"
                     "detail/save_element.hpp"

                     # detail/libxml2
                     "detail/libxml2/launcher_support.hpp")

set(DEEP_XML_SOURCES "attribute.cpp"
                     "attribute_range.cpp"
                     "canonicalization.cpp"
                     "cdata_section.cpp"
                     "document.cpp"
                     "element.cpp"
                     "namespace_id.cpp"
                     "namespace_range.cpp"
                     "node.cpp"
                     "node_range.cpp"
                     "result_category.cpp"
                     "text.cpp"
                     "tree_walker.cpp"

                     # detail
                     "detail/load_document.cpp"
                     "detail/save_document.cpp"
                     "detail/save_element.cpp"

                     # detail/libxml2
                     "detail/libxml2/launcher_support.cpp")

sgbsys_library_add("xml" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_XML_HEADERS} SOURCES ${DEEP_XML_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
target_link_libraries("${_target}" PRIVATE deep::launcher::libxml2)
