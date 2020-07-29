#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.xml" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/attribute.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/attribute_range.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/canonicalization.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/cdata_section.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/document.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/element.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/namespace_id.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/namespace_range.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/node.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/node_range.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/result_category.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/text.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/tree_walker.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/detail/load_document.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/detail/save_document.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/detail/save_element.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/xml/detail/libxml2/launcher_support.cpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/attribute.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/attribute_range.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/canonicalization.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/cdata_section.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/config.h"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/document.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/element.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/namespace_id.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/namespace_range.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/node.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/node_range.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/node_type.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/result_category.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/text.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/tree_walker.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/attribute_data.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/element_data.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/load_document.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/namespace_data.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/save_document.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/save_element.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/libxml2/launcher_support.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml.h"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml.hpp"
                                      "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/xml/visibility.h")

add_library("deep::xml" ALIAS "library.deep.xml")

add_dependencies("module.deep.base" "library.deep.xml")

set_target_properties("library.deep.xml" PROPERTIES EXPORT_NAME "deep::xml")
set_target_properties("library.deep.xml" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.xml" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.xml" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.xml" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.xml" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.xml" PROPERTIES OUTPUT_NAME "deep-xml${_major_version}")
    set_target_properties("library.deep.xml" PROPERTIES OUTPUT_NAME_DEBUG "deep-xml${_major_version}d")
    set_target_properties("library.deep.xml" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-xml")
    set_target_properties("library.deep.xml" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-xmld")
else()
    set_target_properties("library.deep.xml" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.xml" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.xml" PROPERTIES OUTPUT_NAME "deep-xml")
endif()

target_compile_definitions("library.deep.xml" PRIVATE "DEEPBASE_XML_BEING_BUILD")
target_compile_definitions("library.deep.xml" PUBLIC "DEEPBASE_XML_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.xml" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.xml" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.xml" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.xml" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.xml" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.xml" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/xml/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/xml/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_XML"
                        "-DINCLUDE_GUARD_MACRO=DEEP_XML_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.xml"
        EXPORT "deep-xml-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/attribute.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/attribute_range.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/canonicalization.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/cdata_section.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/document.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/element.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/namespace_id.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/namespace_range.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/node.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/node_range.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/node_type.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/result_category.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/text.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/tree_walker.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/xml/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/xml)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/attribute_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/element_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/load_document.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/namespace_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/save_document.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/save_element.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/xml/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml/detail/libxml2/launcher_support.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/xml/detail/libxml2)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/xml.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-xml")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-xml-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-xml-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-xml-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-xml-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-xml-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-xml-targets" FILE "deep-xml-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.xml" PUBLIC deep::core)
target_link_libraries("library.deep.xml" PRIVATE deep::launcher::libxml2)
