#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.network" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/network/proxy.cpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network/config.h"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network/proxy.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network.h"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network.hpp"
                                          "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/network/visibility.h")

add_library("deep::network" ALIAS "library.deep.network")

add_dependencies("module.deep.base" "library.deep.network")

set_target_properties("library.deep.network" PROPERTIES EXPORT_NAME "deep::network")
set_target_properties("library.deep.network" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.network" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.network" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.network" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.network" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.network" PROPERTIES OUTPUT_NAME "deep-network${_major_version}")
    set_target_properties("library.deep.network" PROPERTIES OUTPUT_NAME_DEBUG "deep-network${_major_version}d")
    set_target_properties("library.deep.network" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-network")
    set_target_properties("library.deep.network" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-networkd")
else()
    set_target_properties("library.deep.network" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.network" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.network" PROPERTIES OUTPUT_NAME "deep-network")
endif()

target_compile_definitions("library.deep.network" PRIVATE "DEEPBASE_NETWORK_BEING_BUILD")
target_compile_definitions("library.deep.network" PUBLIC "DEEPBASE_NETWORK_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.network" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.network" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.network" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.network" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.network" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.network" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/network/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/network/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_NETWORK"
                        "-DINCLUDE_GUARD_MACRO=DEEP_NETWORK_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.network"
        EXPORT "deep-network-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network/proxy.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/network/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/network)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/network.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-network")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-network-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-network-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-network-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-network-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-network-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-network-targets" FILE "deep-network-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.network" PUBLIC deep::core)
