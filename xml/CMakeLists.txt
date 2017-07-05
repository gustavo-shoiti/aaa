project(xml)

find_package(LibXml2 REQUIRED)

set(DEEP_XMLPROJECT_HEADERS "include/deepfw/xml.hpp"
                            "include/deepfw/xml/node.hpp"
                            "include/deepfw/xml/document.hpp"
                            "include/deepfw/xml/element.hpp"
                            "include/deepfw/xml/context.hpp"
                            "include/deepfw/xml/node_ref.hpp"
                            "include/deepfw/xml/node_type.hpp"
                            "include/deepfw/xml/text.hpp"
                            "include/deepfw/xml/cdata_section.hpp"
                            "include/deepfw/xml/attribute.hpp"

                            # D:
                            "include/deepfw/xml/gambi/gambi.hpp"

                            # detail
                            "include/deepfw/xml/detail/config.hpp"
                            "include/deepfw/xml/detail/context_impl.hpp"
                            "include/deepfw/xml/detail/backend.hpp"
                            "include/deepfw/xml/detail/backend_storage.hpp"

                            # detail/backend/libxml2
                            "include/deepfw/xml/detail/backend/libxml2/backend_impl.hpp"
                            "include/deepfw/xml/detail/backend/libxml2/backend_data.hpp"
                            "include/deepfw/xml/detail/backend/libxml2/node_handler.hpp"
                            "include/deepfw/xml/detail/backend/libxml2/document_handler.hpp"
                            "include/deepfw/xml/detail/backend/libxml2/element_handler.hpp"
                            "include/deepfw/xml/detail/backend/libxml2/iterator_handler.hpp"
                            "include/deepfw/xml/detail/backend/libxml2/text_handler.hpp"
                            "include/deepfw/xml/detail/backend/libxml2/cdata_section_handler.hpp")

set(DEEP_XMLPROJECT_SOURCES "src/node.cpp"
                            "src/document.cpp"
                            "src/element.cpp"
                            "src/context.cpp"
                            "src/node_ref.cpp"
                            "src/text.cpp"
                            "src/cdata_section.cpp"
                            "src/attribute.cpp"

                            # D:
                            "src/gambi/gambi.cpp"

                            # detail/backend/libxml2
                            "src/detail/backend/libxml2/backend_impl.cpp"
                            "src/detail/backend/libxml2/document_handler.cpp"
                            "src/detail/backend/libxml2/element_handler.cpp"
                            "src/detail/backend/libxml2/text_handler.cpp"
                            "src/detail/backend/libxml2/cdata_section_handler.cpp")

deep_library_add("xml" SOURCES ${DEEP_XMLPROJECT_SOURCES} HEADERS ${DEEP_XMLPROJECT_HEADERS})

deep_library_add_include_dir("xml" "${PROJECT_SOURCE_DIR}/include" PUBLIC)
deep_library_add_include_dir("xml" "${LIBXML2_INCLUDE_DIR}" PRIVATE)

deep_library_add_dependency("xml" "core" PUBLIC)

#
# FIXME: create deep_library_add_external_dependency
#
target_link_libraries("xml_shared" PRIVATE ${LIBXML2_LIBRARIES})

#message("libxml2 include....: ${LIBXML2_INCLUDE_DIR}")
#message("libxml2 libraries..: ${LIBXML2_LIBRARIES}")
#message("libxml2 defines....: ${LIBXML2_DEFINITIONS}")
