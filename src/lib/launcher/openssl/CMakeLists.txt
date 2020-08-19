#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

find_package(OpenSSL REQUIRED)

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.launcher.openssl" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/openssl/functions.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/openssl/library_specification.cpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/config.h"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/functions.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/library_specification.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/detail/functions_impl.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl.h"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl.hpp"
                                                   "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/openssl/visibility.h")

add_library("deep::launcher::openssl" ALIAS "library.deep.launcher.openssl")

add_dependencies("module.deep.base" "library.deep.launcher.openssl")

set_target_properties("library.deep.launcher.openssl" PROPERTIES EXPORT_NAME "deep::launcher::openssl")
set_target_properties("library.deep.launcher.openssl" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.launcher.openssl" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher.openssl" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher.openssl" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.launcher.openssl" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher.openssl" PROPERTIES OUTPUT_NAME "deep-launcher-openssl${_major_version}")
    set_target_properties("library.deep.launcher.openssl" PROPERTIES OUTPUT_NAME_DEBUG "deep-launcher-openssl${_major_version}d")
    set_target_properties("library.deep.launcher.openssl" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-launcher-openssl")
    set_target_properties("library.deep.launcher.openssl" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-launcher-openssld")
else()
    set_target_properties("library.deep.launcher.openssl" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher.openssl" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.launcher.openssl" PROPERTIES OUTPUT_NAME "deep-launcher-openssl")
endif()

target_compile_definitions("library.deep.launcher.openssl" PRIVATE "DEEPBASE_LAUNCHEROPENSSL_BEING_BUILD")
target_compile_definitions("library.deep.launcher.openssl" PUBLIC "DEEPBASE_LAUNCHEROPENSSL_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.launcher.openssl" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.launcher.openssl" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.launcher.openssl" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.launcher.openssl" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.launcher.openssl" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.launcher.openssl" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/openssl/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/openssl/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_LAUNCHEROPENSSL"
                        "-DINCLUDE_GUARD_MACRO=DEEP_LAUNCHER_OPENSSL_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.launcher.openssl"
        EXPORT "deep-launcher-openssl-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/functions.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/library_specification.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/openssl/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher/openssl)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl/detail/functions_impl.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher/openssl/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/openssl.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-launcher-openssl")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-openssl-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-launcher-openssl-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-openssl-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-openssl-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-openssl-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-launcher-openssl-targets" FILE "deep-launcher-openssl-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.launcher.openssl" PUBLIC deep::core deep::launcher OpenSSL::SSL OpenSSL::Crypto)
