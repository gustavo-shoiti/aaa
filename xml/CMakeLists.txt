cmake_minimum_required(VERSION 2.8)

project(xml)

find_package(LibXml2 REQUIRED)

include_directories(include ${LIBXML2_INCLUDE_DIR})

set(DEEP_XMLPROJECT_HEADERS "include/deepframework/xml.hpp"
                            "include/deepframework/xml/node.hpp"
                            "include/deepframework/xml/document.hpp")

set(DEEP_XMLPROJECT_SOURCES "src/document.cpp")

add_library(deepframework-xml SHARED ${DEEP_XMLPROJECT_HEADERS} ${DEEP_XMLPROJECT_SOURCES})

set_property(TARGET deepframework-xml PROPERTY CXX_STANDARD 98)
