#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.cryptography.xml" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/key_info.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/object.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/reference.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/result_category.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/signature_template.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/signed_info.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/signer.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/method/canonicalization.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/method/digest.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/method/signature.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/xml/method/transform.cpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/config.h"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/key_info.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/object.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/reference.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/result_category.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/signature_template.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/signed_info.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/signer.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/canonicalization.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/digest.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/signature.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/transform.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml.h"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml.hpp"
                                                   "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/xml/visibility.h")

add_library("deep::cryptography::xml" ALIAS "library.deep.cryptography.xml")

add_dependencies("module.deep.base" "library.deep.cryptography.xml")

set_target_properties("library.deep.cryptography.xml" PROPERTIES EXPORT_NAME "deep::cryptography::xml")
set_target_properties("library.deep.cryptography.xml" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.cryptography.xml" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.cryptography.xml" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.cryptography.xml" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.cryptography.xml" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.cryptography.xml" PROPERTIES OUTPUT_NAME "deep-cryptography-xml${_major_version}")
    set_target_properties("library.deep.cryptography.xml" PROPERTIES OUTPUT_NAME_DEBUG "deep-cryptography-xml${_major_version}d")
    set_target_properties("library.deep.cryptography.xml" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-cryptography-xml")
    set_target_properties("library.deep.cryptography.xml" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-cryptography-xmld")
else()
    set_target_properties("library.deep.cryptography.xml" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.cryptography.xml" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.cryptography.xml" PROPERTIES OUTPUT_NAME "deep-cryptography-xml")
endif()

target_compile_definitions("library.deep.cryptography.xml" PRIVATE "DEEPBASE_CRYPTOGRAPHYXML_BEING_BUILD")
target_compile_definitions("library.deep.cryptography.xml" PUBLIC "DEEPBASE_CRYPTOGRAPHYXML_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.cryptography.xml" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.cryptography.xml" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.cryptography.xml" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.cryptography.xml" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.cryptography.xml" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.cryptography.xml" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/xml/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/xml/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_CRYPTOGRAPHYXML"
                        "-DINCLUDE_GUARD_MACRO=DEEP_CRYPTOGRAPHY_XML_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.cryptography.xml"
        EXPORT "deep-cryptography-xml-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/key_info.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/object.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/reference.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/result_category.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/signature_template.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/signed_info.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/signer.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/xml/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/cryptography/xml)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/canonicalization.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/digest.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/signature.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml/method/transform.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/cryptography/xml/method)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/xml.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/cryptography)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-cryptography-xml")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-xml-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-cryptography-xml-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-xml-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-xml-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-xml-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-cryptography-xml-targets" FILE "deep-cryptography-xml-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.cryptography.xml" PUBLIC deep::core deep::xml deep::cryptography)
