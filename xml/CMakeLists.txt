project(xml)

find_package(LibXml2 REQUIRED)

set(DEEP_XMLPROJECT_HEADERS "include/deepfw/xml.hpp"
                            "include/deepfw/xml/node.hpp"
                            "include/deepfw/xml/document.hpp"
                            "include/deepfw/xml/element.hpp"

                            # detail
                            "include/deepfw/xml/detail/config.hpp"

                            # detail/backend
                            "include/deepfw/xml/detail/backend/backend_base.hpp"
                            "include/deepfw/xml/detail/backend/generic_storage.hpp"

                            # detail/backend/libxml2
                            "include/deepfw/xml/detail/backend/libxml2/backend_impl.hpp")

set(DEEP_XMLPROJECT_SOURCES "src/node.cpp"
                            "src/document.cpp"
                            "src/element.cpp"

                            # detail/backend
                            "src/detail/backend/backend_base.cpp"

                            # detail/backend/libxml2
                            "src/detail/backend/libxml2/backend_impl.cpp")

deepfw_library_add("xml" SOURCES ${DEEP_XMLPROJECT_SOURCES} HEADERS ${DEEP_XMLPROJECT_HEADERS})

deepfw_library_add_include_dir("xml" "${PROJECT_SOURCE_DIR}/include" PUBLIC)
deepfw_library_add_include_dir("xml" "${LIBXML2_INCLUDE_DIR}" PRIVATE)

deepfw_library_add_dependency("xml" "core" PUBLIC)
