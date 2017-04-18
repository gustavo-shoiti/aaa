project(xml)

find_package(LibXml2 REQUIRED)

set(DEEP_XMLPROJECT_HEADERS "include/deepframework/xml.hpp"
                            "include/deepframework/xml/node.hpp"
                            "include/deepframework/xml/document.hpp"
                            "include/deepframework/xml/detail/config.hpp")

set(DEEP_XMLPROJECT_SOURCES "src/document.cpp"
                            "src/node.cpp")

deepfw_library_add("xml" SOURCES ${DEEP_XMLPROJECT_SOURCES} HEADERS ${DEEP_XMLPROJECT_HEADERS})

deepfw_library_add_include_dir("xml" "${PROJECT_SOURCE_DIR}/include" PUBLIC)
deepfw_library_add_include_dir("xml" "${LIBXML2_INCLUDE_DIR}" PRIVATE)

deepfw_library_add_dependency("xml" "core" PUBLIC)
