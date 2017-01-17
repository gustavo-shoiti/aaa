project(xml)

find_package(LibXml2 REQUIRED)

include_directories(include ../core/include ${LIBXML2_INCLUDE_DIR})

set(DEEP_XMLPROJECT_HEADERS "include/deepframework/xml.hpp"
                            "include/deepframework/xml/node.hpp"
                            "include/deepframework/xml/document.hpp"
                            "include/deepframework/xml/detail/config.hpp")

set(DEEP_XMLPROJECT_SOURCES "src/document.cpp"
                            "src/node.cpp")

add_definitions(-DDEEPFW_BUILDINGMODULE_XML)

add_library(deepframework-xml SHARED ${DEEP_XMLPROJECT_HEADERS} ${DEEP_XMLPROJECT_SOURCES})

set_property(TARGET deepframework-xml PROPERTY CXX_STANDARD 98)
